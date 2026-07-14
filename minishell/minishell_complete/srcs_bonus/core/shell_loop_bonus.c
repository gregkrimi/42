/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_loop_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  shell_loop_bonus.c — REPL (BONUS, TREE-AWARE)
** ============================================================================
**
**  Same shape as mandatory shell_loop. The only differences:
**
**    1. parse() now produces a t_node tree, not a t_cmd list.
**    2. The execution phase walks the tree (execute_node); expansion
**       is done lazily inside execute_pipeline, per leaf.
**    3. Cleanup uses node_free instead of cmd_free_list — node_free
**       recursively frees the whole tree including every leaf's
**       pipeline.
**
**  The end-of-iteration dispatch is otherwise identical:
**    - readline blocks for user input
**    - Ctrl-C during readline sets $? = 130
**    - Ctrl-D (NULL line) breaks
**    - Empty line is skipped (no history, no dispatch)
**    - Non-empty line is added to history and dispatched
**
**  Same signal-mode discipline: interactive handlers reinstalled at the
**  top of every iteration so deeper layers don't have to restore them.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  lex_parse_expand_run — pipeline for one input line (bonus).
**
**  Differences from mandatory:
**     - cmds → tree (t_node *)
**     - parse(..., &tree)
**     - execute_node(shell, tree)
**     - cleanup via node_free
**
**  IMPORTANT — expansion is NOT done here. Unlike a flat pipeline,
**  an AST of `&&` / `||` must expand each leaf pipeline JUST BEFORE
**  that leaf runs: a command on the right of `&&` has to see the env
**  and cwd as left by the command on the left (`export X=1 && echo
**  $X`, `cd /tmp && echo $PWD`). So execute_pipeline now calls
**  expand_pipeline itself, at execution time, per leaf. A short-
**  circuited branch is therefore never expanded either — matching
**  bash.
**
**  Returns 0 on success, -1 on lex/alloc failure, 1 on syntax error.
** ----------------------------------------------------------------------------
*/
static int	lex_parse_expand_run(t_shell *shell, char *line)
{
	t_token	*tokens;
	t_node	*tree;
	int		err;

	err = lex(line, &tokens);
	if (err)
		return (-1);
	if (!tokens)
		return (0);
	err = parse(tokens, &tree);
	token_free_list(tokens);
	if (err != 0 || !tree)
		return (err);
	shell->tree = tree;
	shell->last_status = execute_node(shell, tree);
	node_free(tree);
	shell->tree = NULL;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  dispatch_line — wrap lex_parse_expand_run, set $? = 2 on pre-exec
**                  failure.
**  Identical to mandatory.
** ----------------------------------------------------------------------------
*/
static void	dispatch_line(t_shell *shell, char *line)
{
	if (lex_parse_expand_run(shell, line) != 0)
		shell->last_status = 2;
}

/*
** ----------------------------------------------------------------------------
**  shell_loop — main REPL. Same control flow as mandatory.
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
