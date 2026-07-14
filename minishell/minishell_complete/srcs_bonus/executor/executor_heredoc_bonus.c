/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_heredoc_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  executor_heredoc.c — COLLECT HEREDOC BODIES BEFORE EXECUTION
** ============================================================================
**
**  When the user writes:
**       cat << EOF
**       hello $USER
**       EOF
**
**  the lexer makes a HEREDOC token + WORD("EOF"). The parser turns
**  that into a t_redir with type=TOK_HEREDOC and target="EOF". The
**  executor then needs to:
**
**     1. Read body lines from stdin using readline("> ").
**     2. Stop when a line matches the delimiter exactly.
**     3. Optionally expand $-references in each body line (unless the
**        delimiter was quoted in the source).
**     4. Stash the body in a pipe whose read-end fd will become the
**        cmd's stdin when the cmd actually runs.
**
**  preprocess_heredocs does ALL heredocs for the WHOLE pipeline in
**  one go, BEFORE any cmd runs. This way:
**     - If the user Ctrl-C's during body collection, no cmd executes.
**     - All pipe fds are ready before we start forking, so each child
**       inherits them.
**     - The order of heredocs matches source order (left-to-right
**       across the pipeline), matching bash exactly.
**
**  THE STDIN-DUP DANCE
**  signals_set_heredoc installs a SIGINT handler that close()s stdin
**  to force readline to return NULL. After heredoc collection, we
**  need to restore the shell's stdin so the next REPL prompt works.
**
**  The dance:
**     1. saved_stdin = dup(STDIN_FILENO)   ← backup BEFORE installing
**                                              the destructive handler
**     2. signals_set_heredoc                ← handler is now armed
**     3. ... collect bodies ...             ← Ctrl-C may close stdin
**     4. signals_setup_interactive          ← restore normal handlers
**     5. dup2(saved_stdin, STDIN_FILENO)    ← reopens stdin from backup
**     6. close(saved_stdin)
**
**  Without step 1, a Ctrl-C during the first of two consecutive
**  heredocs would leave stdin closed forever — the next readline call
**  would EOF immediately and the shell would exit.
**
**  PIPE AS BODY BUFFER (not a memory string)
**  We collect body lines into a kernel pipe rather than a string.
**  When apply_redirs later dup2's the read-end onto STDIN, the cmd
**  sees the body as ordinary stdin input. No need to figure out how
**  to "feed" a string to a command's stdin.
**
**  Pipes have limited capacity (typically 64 KB on Linux). For very
**  large heredocs we'd block on write() — but heredocs are usually
**  tiny (a few lines), so this is fine.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  process_one_heredoc_line — write one body line to the pipe (with
**                             optional $-expansion).
**
**    fd       The write end of the body pipe.
**    line_in  One body line from readline (no trailing newline; readline
**             strips it).
**    quoted   1 if the heredoc delimiter was QUOTED in the source
**             (e.g. `<<"EOF"`), 0 otherwise. Quoted delimiter means
**             body lines are LITERAL — no expansion.
**    shell    For env / last_status when we do expand.
**
**  Returns 0 on success, -1 on alloc failure during expansion.
**
**  Two paths:
**    quoted:
**      Write line_in directly. Add a "\n" because readline stripped
**      the original newline.
**    unquoted:
**      Run expand_vars to produce the substituted string. Write it,
**      add "\n", free the expansion buffer.
**
**  Why we add "\n" manually: readline gives us the line WITHOUT the
**  trailing newline. The cmd that reads stdin expects each line to
**  end in \n, so we put it back. Without this, multi-line heredocs
**  would collapse into one big line.
** ----------------------------------------------------------------------------
*/
static int	process_one_heredoc_line(int fd, const char *line_in,
		int quoted, t_shell *shell)
{
	char	*line;

	if (quoted)
	{
		write(fd, line_in, ft_strlen(line_in));
		write(fd, "\n", 1);
		return (0);
	}
	line = expand_vars(line_in, shell);
	if (!line)
		return (-1);
	unmark_splits(line);
	write(fd, line, ft_strlen(line));
	write(fd, "\n", 1);
	free(line);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  heredoc_loop — read body lines until delimiter or cancel.
**
**    wfd     Write end of the body pipe.
**    delim   The terminator string (e.g. "EOF").
**    quoted  Whether to expand body lines (1=no, 0=yes).
**    shell   For expansion.
**
**  Returns 0 on normal completion (delimiter seen OR EOF), -1 if
**  Ctrl-C cancelled or an alloc failed.
**
**  Loop:
**    1. readline("> ") — interactive prompt for body input.
**       readline returns NULL on EOF (Ctrl-D) OR when our heredoc
**       SIGINT handler close()s stdin (Ctrl-C).
**    2. Check g_signal == SIGINT immediately. If set, the handler
**       was triggered — free line (which may be NULL or partial) and
**       return -1.
**    3. NULL line that wasn't from SIGINT means EOF. Bash prints
**       "warning: here-document delimited by EOF" but the subject
**       doesn't require it. Just break out cleanly (status 0).
**    4. ft_strncmp(line, delim, ft_strlen(delim) + 1):
**       The +1 forces comparison including the NUL terminator, so
**       partial matches like "EO" or "EOFX" don't match "EOF".
**       Match → free line, break (success).
**    5. Otherwise: process_one_heredoc_line writes the body line to
**       the pipe. Free our copy. Continue.
**
**  Note: we don't echo the body line to stdout (readline does that
**  automatically since it's interactive). The line gets WRITTEN to
**  the body pipe but the USER's terminal also displays it as they
**  type, which matches bash's heredoc behaviour.
** ----------------------------------------------------------------------------
*/
static int	heredoc_loop(int wfd, const char *delim, int quoted, t_shell *shell)
{
	char	*line;
	int		rc;

	rc = 0;
	while (rc == 0)
	{
		line = read_heredoc_line();
		if (g_signal == SIGINT)
		{
			free(line);
			return (-1);
		}
		if (!line)
			break ;
		if (ft_strncmp(line, delim, ft_strlen(delim) + 1) == 0)
		{
			free(line);
			break ;
		}
		rc = process_one_heredoc_line(wfd, line, quoted, shell);
		free(line);
	}
	return (rc);
}

/*
** ----------------------------------------------------------------------------
**  read_heredoc_body — set up a pipe and run the heredoc loop.
**
**    delim   Terminator delimiter (e.g. "EOF").
**    quoted  Whether to expand body lines.
**    shell   For expansion.
**
**  Returns the read-end fd on success (the body is buffered in the
**  kernel pipe), -1 on failure or cancel.
**
**  Step by step:
**    1. pipe() creates pipe_fds[0..1]. Failure → return -1.
**    2. heredoc_loop reads body lines into pipe_fds[1].
**    3. close(pipe_fds[1]) — we're done writing. Without closing
**       this, the future reader on pipe_fds[0] would block waiting
**       for more data (the "writer might still write" assumption).
**    4. If loop succeeded (rc == 0): return pipe_fds[0] — the read end,
**       which becomes the cmd's stdin via apply_redirs later.
**    5. If loop failed: also close pipe_fds[0], return -1.
** ----------------------------------------------------------------------------
*/
static int	read_heredoc_body(const char *delim, int quoted, t_shell *shell)
{
	int	pipe_fds[2];
	int	rc;

	if (pipe(pipe_fds) < 0)
		return (-1);
	rc = heredoc_loop(pipe_fds[1], delim, quoted, shell);
	close(pipe_fds[1]);
	if (rc == 0)
		return (pipe_fds[0]);
	close(pipe_fds[0]);
	return (-1);
}

/*
** ----------------------------------------------------------------------------
**  process_cmd_heredocs — collect bodies for every heredoc on ONE cmd.
**
**    shell  For expansion.
**    cmd    The cmd whose redirs we walk.
**
**  Returns 0 on success, -1 on first failure.
**
**  Per redir, if type is TOK_HEREDOC: read the body and store the
**  pipe read-end fd in r->fd. Other redir types are ignored — files
**  open later in apply_redirs.
**
**  If one heredoc on a cmd fails partway, the EARLIER heredocs on the
**  SAME cmd already have valid fds stored in their r->fd. cmd_free_list
**  closes those on cleanup (it walks redirs and closes any fd >= 0).
** ----------------------------------------------------------------------------
*/
static int	process_cmd_heredocs(t_shell *shell, t_cmd *cmd)
{
	t_redir	*r;

	r = cmd->redirs;
	while (r)
	{
		if (r->type == TOK_HEREDOC)
		{
			r->fd = read_heredoc_body(r->target, r->quoted, shell);
			if (r->fd < 0)
				return (-1);
		}
		r = r->next;
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  preprocess_heredocs — collect ALL heredoc bodies for the whole
**                        pipeline BEFORE any cmd runs.
**
**    shell  For expansion.
**    cmds   Head of the t_cmd pipeline.
**
**  Returns 0 on success, -1 on Ctrl-C cancel or any failure. The
**  caller (execute_pipeline) inspects g_signal to distinguish cancel
**  (130) from failure (1).
**
**  WHY WE DO NOT BACK UP / RESTORE STDIN ANYMORE
**  An earlier version dup()'d STDIN_FILENO here and dup2()'d it back at
**  the end, to repair a stdin that the heredoc SIGINT handler used to
**  close() as its cancel trick. Both the handler (signals_heredoc_bonus.c)
**  and the body reader (read_heredoc_line) were since changed: the reader
**  is a plain read() loop and the handler only sets g_signal + writes
**  "\n"; with no SA_RESTART, read() returns -1/EINTR on Ctrl-C and the
**  loop bails on g_signal. Nothing closes or replaces fd 0, so the old
**  dup/dup2/close was a no-op — and dup2(saved, 0) re-stamped fd 0 as a
**  program-created descriptor, making `valgrind --track-fds` report fd 0
**  "open at exit" (1 error) on every line. Removing it leaves fd 0 as the
**  inherited terminal and the report is clean.
**
**  Step by step:
**    1. signals_set_heredoc — arm the Ctrl-C handler.
**    2. Walk every cmd, calling process_cmd_heredocs. Stop on first
**       failure (rc becomes -1; the while condition breaks).
**    3. signals_setup_interactive — back to the normal prompt SIGINT
**       handler.
**    4. Return rc.
** ----------------------------------------------------------------------------
*/
int	preprocess_heredocs(t_shell *shell, t_cmd *cmds)
{
	int	rc;

	signals_set_heredoc();
	rc = 0;
	while (cmds && rc >= 0)
	{
		if (process_cmd_heredocs(shell, cmds) < 0)
			rc = -1;
		cmds = cmds->next;
	}
	signals_setup_interactive();
	return (rc);
}
