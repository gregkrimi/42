/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_loop.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  shell_loop.c — the REPL (read-evaluate-print loop)
** ============================================================================
**
**  The heart of the shell. Each iteration:
**
**     ┌───────────────────────────────────────────────────────────────┐
**     │ 1. install interactive signal handlers (fresh each iter, so   │
**     │    earlier dispatch_line calls that set SIG_IGN get undone)   │
**     │ 2. readline(PROMPT)  ← user types a line, terminal echoes     │
**     │ 3. if SIGINT was raised during readline: $? = 130, clear flag │
**     │ 4. NULL line means EOF (Ctrl-D)  → break, exit shell          │
**     │ 5. empty line means just Enter   → loop without dispatching   │
**     │ 6. non-empty line  → add_history, dispatch_line, free line    │
**     └───────────────────────────────────────────────────────────────┘
**
**  dispatch_line itself runs the full pipeline:
**
**       line  ─lex→  tokens  ─parse→  cmds  ─expand→  cmds  ─exec→  $?
**
**  with proper resource cleanup at every stage. A failure at any pre-
**  execution stage maps to $? = 2 (bash's syntax-error convention).
**  Execution-stage status is whatever the commands themselves returned.
**
**  WHY signals_setup_interactive AT THE TOP OF EACH ITERATION
**  Deep layers like run_external or preprocess_heredocs need to swap
**  the SIGINT handler to a mode-appropriate variant (SIG_IGN for waiting,
**  the heredoc-cancel handler for heredoc input). Reinstalling at the
**  top of the loop means those layers can leave their handler in place
**  on return — the next readline will get a fresh interactive handler
**  automatically. Cleaner than restore-on-every-exit-path.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  lex_parse_expand_run — the four-stage pipeline for one input line.
**
**    line   The raw text from readline. The caller (dispatch_line) owns
**           it; this function only reads it.
**
**  Returns:
**     0  Success (or no-op, e.g. line was just whitespace).
**    -1  An error somewhere in lex / parse / expand. Caller maps to $?=2.
**     1  Syntax error reported by parse (also maps to $?=2).
**
**  Local state:
**    tokens  Output of the lexer. Becomes NULL if line had no tokens
**            (just whitespace). Always freed before we return — even on
**            parse error, because the parser consumes the list logically
**            but doesn't free it.
**    cmds    Output of the parser. NULL if no valid commands. Freed at
**            the end (or on the expand error path).
**    err     Reused as a status check between stages.
**
**  Step-by-step:
**    1. lex(line, &tokens)
**       Walks the raw line and builds a t_token list. Returns non-zero
**       on lex error (unclosed quote, etc.). On error we return -1 so
**       the caller sets $?=2.
**    2. tokens == NULL guard
**       Empty/whitespace line ⇒ lex returned 0 with no tokens. Nothing
**       to do, return 0 (don't disturb $?).
**    3. parse(tokens, &cmds)
**       Validates token sequence and builds the t_cmd pipeline list.
**       Returns 1 on syntax error (already printed), -1 on alloc fail.
**       Either way we still need to free tokens, which happens
**       UNCONDITIONALLY right after the call.
**    4. expand_pipeline(shell, cmds)
**       Substitute $VAR/$? and strip quotes in every argv slot and every
**       redir target. Returns -1 on alloc fail; we free cmds and return.
**    5. execute_pipeline(shell, cmds)
**       Run the pipeline. Returns the bash-style $? value (which we
**       store into shell->last_status directly).
**    6. cmd_free_list(cmds)
**       Final cleanup — frees argv strings, redirs (including any open
**       heredoc fds), and the t_cmd nodes themselves.
** ----------------------------------------------------------------------------
*/
static int	lex_parse_expand_run(t_shell *shell, char *line)
{
	t_token	*tokens;
	t_cmd	*cmds;
	int		err;

	err = lex(line, &tokens);
	if (err)
		return (-1);
	if (!tokens)
		return (0);
	err = parse(tokens, &cmds);
	token_free_list(tokens);
	if (err != 0 || !cmds)
		return (err);
	if (expand_pipeline(shell, cmds) < 0)
	{
		cmd_free_list(cmds);
		return (-1);
	}
	shell->cmds = cmds;
	shell->last_status = execute_pipeline(shell, cmds);
	cmd_free_list(cmds);
	shell->cmds = NULL;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  dispatch_line — translate "something went wrong before exec" into $?=2.
**
**  Bash uses 2 as the standard exit code for syntax errors (and for any
**  failure in the parsing/expansion pipeline). lex_parse_expand_run
**  returns -1 to signal "we hit such a failure"; this thin wrapper
**  turns that into the $? update.
**
**  On success (0) it leaves shell->last_status untouched — execute_pipeline
**  has already updated it. On positive return (parse syntax error) we
**  also set 2 since the diagnostic was already printed.
** ----------------------------------------------------------------------------
*/
static void	dispatch_line(t_shell *shell, char *line)
{
	if (lex_parse_expand_run(shell, line) != 0)
		shell->last_status = 2;
}

/*
** ----------------------------------------------------------------------------
**  shell_loop — the main REPL.
**
**    shell  All shell state, including the env table and last_status.
**           Modified in place across iterations.
**
**  Loop condition: shell->should_exit. The `exit` builtin sets it to 1
**  so we exit AFTER the current iteration completes (including its
**  cleanup), rather than calling exit() directly from inside the builtin.
**  This makes the shutdown path traceable and reaches the env_free /
**  rl_clear_history in main.
**
**  Per-iteration steps in detail:
**
**    1. signals_setup_interactive
**       Re-establish interactive handlers. SIGINT writes "\n" + redisplay
**       and sets g_signal; SIGQUIT becomes SIG_IGN. Any deeper layer that
**       swapped handlers (waiting, heredoc) gets undone here.
**
**    2. readline(PROMPT)
**       Blocks until the user hits Enter or Ctrl-D. While blocked, our
**       SIGINT handler may fire — but readline still returns (typically
**       an empty string) because rl_catch_signals is on by default.
**       Returns NULL on Ctrl-D (EOF on stdin).
**
**    3. g_signal == SIGINT check
**       If SIGINT was raised during readline, set $? to 130 (= 128 +
**       SIGINT) per bash convention, then clear the flag. We do this
**       BEFORE the NULL check so even Ctrl-C immediately followed by
**       Ctrl-D produces the right $? (bash matches).
**
**    4. !line  → break
**       EOF (Ctrl-D at empty prompt) exits the shell cleanly. The bash
**       prompt prints "exit" before exiting in this case; we omit that
**       to keep test scripts simpler.
**
**    5. *line guard
**       Empty line (user just hit Enter): don't add to history, don't
**       dispatch. Skip straight to free(line) and loop again. This
**       prevents `history` from filling with blank entries.
**
**    6. add_history(line)
**       Make the line up-arrow accessible in subsequent prompts.
**       Readline owns the copy after this call; we still free OUR
**       pointer below — the duplicate inside readline is what stays.
**
**    7. dispatch_line(shell, line)
**       The actual work: lex/parse/expand/execute. May update
**       shell->last_status; may set shell->should_exit (via builtin
**       exit) — the WHILE condition picks that up next iteration.
**
**    8. free(line)
**       readline mallocs the returned string; we own it from then on.
** ----------------------------------------------------------------------------
*/
void	shell_loop(t_shell *shell)
{
	char	*line;

	while (!shell->should_exit)
	{
		signals_setup_interactive();
		line = readline(PROMPT);
		shell->line = line;
		if (g_signal == SIGINT)
		{
			g_signal = 0;
			shell->last_status = 130;
		}
		if (!line)
			break ;
		if (*line)
		{
			add_history(line);
			dispatch_line(shell, line);
		}
		free(line);
		shell->line = NULL;
	}
}
