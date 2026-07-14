/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_external_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  executor_external.c — RUN ONE EXTERNAL COMMAND (single-stage)
** ============================================================================
**
**  This file handles the case where a single non-builtin command is
**  invoked: `ls`, `cat file`, `/bin/echo hi`, etc.
**
**  Multi-stage pipelines have similar but more complex logic — see
**  executor_pipeline.c.
**
**  THE FORK/EXEC PATTERN
**     fork()  creates a child process that's an exact copy of the
**             parent. fork returns:
**               - 0       in the CHILD process
**               - >0      in the PARENT, the child's pid
**               - -1      on error
**     execve() in the child replaces the process image with the new
**             program. If execve returns, it failed (otherwise the
**             new program is now running, not us).
**     waitpid() in the parent blocks until the specified child
**             terminates and reports its wstatus.
**
**  WHY THE CHILD CALLS exit(N) ON ANY ERROR
**  A failed redir or a failed execve leaves the child in an
**  unhelpful state. We exit() with a specific code that the parent's
**  waitpid will see and map to $?:
**     127  — command not found (find_in_path returned NULL)
**     126  — found but execve failed (e.g. not executable, ENOENT)
**     1    — generic error (redir open failed, env build failed)
**  Bash uses 127 / 126 for the same things; we match it.
**
**  WHY THE PARENT INSTALLS signals_set_waiting BEFORE FORK
**  After fork, child and parent both have the interactive SIGINT
**  handler. We DON'T want the parent reacting to Ctrl-C (it would
**  redraw the prompt while waitpid is running). signals_set_waiting
**  swaps to SIG_IGN for both SIGINT and SIGQUIT — the parent stays
**  quiet while waitpid handles the wait. The child resets the
**  handlers to SIG_DFL via setup_child_signals so Ctrl-C kills it
**  normally (waitpid then sees WIFSIGNALED).
**
**  WHY waitpid IS IN A LOOP
**  A signal delivered to the parent while waitpid is blocked can
**  cause it to return -1 with errno=EINTR (interrupted system call).
**  We're not USING SA_RESTART, so this can happen. The fix: if
**  errno is EINTR, retry; otherwise treat as a real error.
**
**  THE SIGINT NEWLINE TRICK
**  When a child dies from SIGINT (Ctrl-C), the terminal already
**  echoed "^C" but the cursor is still on that line. We write "\n"
**  in extract_status to push the next prompt onto its own line.
**  Matches bash visually.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  setup_child_signals — reset SIGINT and SIGQUIT to default in a child.
**
**  Called RIGHT AFTER fork in every child process. The child inherits
**  the parent's signal-handler installation (whatever was active just
**  before fork — typically signals_set_waiting for non-interactive
**  spans). Resetting to SIG_DFL means:
**     - Ctrl-C kills the child normally (kernel default for SIGINT).
**     - Ctrl-\ kills with core dump (kernel default for SIGQUIT).
**
**  We use the simple signal() interface here, not sigaction. signal()
**  is async-signal-safe for setting SIG_DFL / SIG_IGN and the more
**  expressive sigaction features aren't needed for "just reset".
** ----------------------------------------------------------------------------
*/
void	setup_child_signals(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

/*
** ----------------------------------------------------------------------------
**  exec_external_or_die — find the command, build envp, exec. Never returns
**                         on success; exits with the right code on failure.
**
**    shell  For env (passed to env_to_array).
**    cmd    The cmd to exec. argv must have argv[0] = program name.
**
**  Called from a CHILD process only. We don't return — either execve
**  succeeds (process image replaced), or we exit().
**
**  Sequence:
**    1. find_in_path resolves argv[0] to a full path. NULL means a
**       bare name not found in $PATH (or $PATH unset, or alloc fail):
**       print "command not found", exit(127).
**    2. env_to_array serializes our env list into char ** for execve.
**       NULL means alloc failed: free path, exit(1).
**    3. execve(path, argv, envp). If we get past this line, execve
**       failed.
**    4. SAVE errno IMMEDIATELY (free / ft_free_split below could
**       perturb errno on some libcs). Print the errno-based error
**       ("No such file or directory", "Permission denied", "Is a
**       directory", ...), free resources.
**    5. Choose the exit code from the saved errno:
**         ENOENT  → exit 127  (the path simply does not exist —
**                              bash treats a missing `./foo` as
**                              "command not found"-class, code 127)
**         other   → exit 126  (the file EXISTS but cannot be
**                              executed: no +x bit, is a directory,
**                              ENOEXEC, ... — bash code 126)
**
**  WHY THIS MATTERS (test: `./some_file_without_+x`)
**  Previously find_in_path ran access(X_OK) for '/'-commands and
**  returned NULL on failure, so a non-executable-but-existing file
**  was misreported as "command not found" (127). Bash says
**  "Permission denied" (126). By deferring to execve and reading
**  errno, we report exactly what bash does.
**
**  WHY 127 vs 126: bash conventions.
**     127 — command not found / path does not exist.
**     126 — found but couldn't execute (perms, type, etc.).
** ----------------------------------------------------------------------------
*/
void	exec_external_or_die(t_shell *shell, t_cmd *cmd)
{
	char	*path;
	char	**envp;
	int		err;

	close_tree_heredoc_fds(shell->tree);
	path = find_in_path(cmd->argv[0], shell->env);
	if (!path)
	{
		error_print(cmd->argv[0], NULL, "command not found");
		child_exit(shell, 127);
	}
	envp = env_to_array(shell->env);
	if (!envp)
	{
		free(path);
		child_exit(shell, 1);
	}
	execve(path, cmd->argv, envp);
	err = errno;
	error_print(cmd->argv[0], NULL, strerror(err));
	free(path);
	ft_free_split(envp);
	if (err == ENOENT)
		child_exit(shell, 127);
	child_exit(shell, 126);
}

/*
** ----------------------------------------------------------------------------
**  child_run_single — child-side body of run_external. Reset signals,
**                     apply redirs, exec or die.
**
**    shell  For env.
**    cmd    The cmd.
**
**  Called only in the CHILD process after fork. Doesn't return.
**
**  Sequence:
**    1. setup_child_signals — reset to SIG_DFL.
**    2. apply_redirs — open files / dup heredoc fds onto STDIN/STDOUT.
**       Failure exits with 1 (the parent's waitpid sees this as $?=1).
**    3. exec_external_or_die — find path, build envp, execve. Doesn't
**       return on success; exits 127/126 on failure.
** ----------------------------------------------------------------------------
*/
static void	child_run_single(t_shell *shell, t_cmd *cmd)
{
	setup_child_signals();
	if (apply_redirs(cmd->redirs) < 0)
		child_exit(shell, 1);
	exec_external_or_die(shell, cmd);
}

/*
** ----------------------------------------------------------------------------
**  extract_status — convert a wstatus value into bash's $? convention.
**
**    wstatus  The status int filled in by waitpid.
**
**  Returns the integer to use as $?.
**
**  Why this exists:
**    wstatus is a packed bitfield. The W* macros decode it:
**      WIFEXITED(s)    — true if child terminated normally (via exit)
**      WEXITSTATUS(s)  — the integer arg to exit (when WIFEXITED true)
**      WIFSIGNALED(s)  — true if killed by a signal
**      WTERMSIG(s)     — which signal (when WIFSIGNALED true)
**
**  Bash conventions:
**    Normal exit     →  the exit code (0..255).
**    Killed by sig N →  128 + N. So SIGINT (2) → 130, SIGQUIT (3) → 131,
**                                    SIGTERM (15) → 143, etc.
**    Anything else   →  1 (defensive fallback; rare on Linux).
**
**  THE SIDE-EFFECT NEWLINE
**  If the child was SIGINT-killed, we write a "\n" to stdout BEFORE
**  decoding. This pushes the cursor onto a new line so the next
**  prompt doesn't sit glued to the terminal's "^C" echo. We do this
**  here (in the parent, after waitpid) because the child's process
**  image is gone — we can't have it print on its way out.
** ----------------------------------------------------------------------------
*/
int	extract_status(int wstatus)
{
	if (WIFSIGNALED(wstatus) && WTERMSIG(wstatus) == SIGINT)
		write(STDOUT_FILENO, "\n", 1);
	if (WIFEXITED(wstatus))
		return (WEXITSTATUS(wstatus));
	if (WIFSIGNALED(wstatus))
		return (128 + WTERMSIG(wstatus));
	return (1);
}

/*
** ----------------------------------------------------------------------------
**  run_external — public entry. Fork, exec in child, wait in parent.
**
**    shell  Full state.
**    cmd    Single non-builtin command. argv[0] is the program name.
**
**  Returns the bash-style $? value for this command.
**
**  Flow:
**    1. signals_set_waiting — parent goes silent on SIGINT/SIGQUIT
**       so it doesn't redraw the prompt while waitpid blocks.
**    2. fork().
**       - On -1 (fork failed): print error, return 1. (The interactive
**         signal handlers will be reinstalled at the top of the next
**         shell_loop iteration.)
**    3. In the CHILD (pid == 0): hand off to child_run_single which
**       resets signals, applies redirs, execs. Doesn't return.
**    4. In the PARENT: waitpid in a loop, retrying on EINTR. On
**       non-EINTR error: return 1. On success: extract_status converts
**       wstatus to $? and returns it.
**
**  Note: we DON'T close any fds in the parent. The cmd has no pipe
**  fds (it's single-stage) and any heredoc fds were dup2'd in the
**  child's apply_redirs. The original heredoc fds in cmd->redirs are
**  still held; cmd_free_list will close them eventually.
** ----------------------------------------------------------------------------
*/
int	run_external(t_shell *shell, t_cmd *cmd)
{
	pid_t	pid;
	int		wstatus;

	signals_set_waiting();
	pid = fork();
	if (pid < 0)
	{
		error_print("fork", NULL, strerror(errno));
		return (1);
	}
	if (pid == 0)
		child_run_single(shell, cmd);
	while (waitpid(pid, &wstatus, 0) < 0)
		if (errno != EINTR)
			return (1);
	return (extract_status(wstatus));
}
