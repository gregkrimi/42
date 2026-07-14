/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  executor.c — TOP-LEVEL DISPATCH (PIPELINE STAGE 4 of 4)
** ============================================================================
**
**  Receives the fully-parsed, fully-expanded t_cmd list and decides HOW
**  to run it. Returns the $? value for the whole pipeline.
**
**  DECISION TREE (in execute_pipeline)
**
**     1. No cmds at all (NULL list)
**        → return 0 (nothing to run, don't disturb $?)
**
**     2. preprocess_heredocs FIRST
**        Walk every cmd's redirs and read each heredoc body before
**        anything else runs. Reasons:
**          - If reading is cancelled by Ctrl-C, we want $?=130 and
**            NO commands actually executed.
**          - The body fds need to be ready before forks, so each
**            child inherits them.
**        If Ctrl-C cancels: return 130 (and clear g_signal).
**        On other failure: return 1.
**
**     3. Multi-stage pipeline (cmds->next != NULL)
**        → delegate to run_pipeline (forks every stage, wires up pipes,
**          waits for all). Final $? is the LAST stage's status.
**
**     4. Single command, no argv (e.g. `> outfile` alone)
**        → run_empty_cmd_redirs: just apply redirs (which creates/touches
**          files) and report success. No fork, no exec.
**
**     5. Single builtin
**        → run_builtin_with_redirs: save std fds, apply redirs in the
**          PARENT process, call the builtin, restore std fds. No fork
**          (so things like `cd`, `export`, `exit` actually mutate the
**          parent shell's state).
**
**     6. Single external
**        → run_external: fork once, child apply_redirs + exec; parent
**          waits.
**
**  WHY BUILTINS WITH REDIRS NEED THE SAVE/RESTORE DANCE
**     pwd > file
**  The pwd builtin runs in the parent (so any state changes stick).
**  apply_redirs dup2's a file onto stdout — but the SHELL's stdout
**  is now permanently overwritten if we don't fix it. save_stdfds
**  takes a dup() backup beforehand; restore_stdfds dup2's the
**  backups back into place when the builtin returns.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  run_empty_cmd_redirs — handle a cmd that has redirs but no actual
**                         command (e.g. `> log`).
**
**    cmd  The cmd. argv is NULL/empty; redirs may have any number of
**         entries.
**
**  Returns 0 on success (the file was created/opened cleanly), 1 on
**  failure (open() failed for whatever reason).
**
**  Why we still save/restore fds:
**    apply_redirs dup2's onto STDIN/STDOUT. Without the save/restore
**    backup, the shell would have its own stdin/stdout permanently
**    redirected after the empty-cmd ran. With the dance, the redirs
**    take effect briefly, the file gets created, then we undo the
**    redirect so the shell's I/O is intact.
**
**  Bash semantics: `> log` with no command IS a thing — it creates
**  or truncates `log` and returns 0. We mirror that.
** ----------------------------------------------------------------------------
*/
static int	run_empty_cmd_redirs(t_cmd *cmd)
{
	t_saved_fds	saved;
	int			rc;

	if (save_stdfds(&saved) < 0)
		return (1);
	rc = apply_redirs(cmd->redirs);
	restore_stdfds(&saved);
	if (rc < 0)
		return (1);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  run_builtin_with_redirs — run one builtin in the parent shell, with
**                            its redirs temporarily in effect.
**
**    shell  Full shell state — passed to the builtin so it can mutate
**           env / last_status / should_exit.
**    cmd    The cmd. argv[0] is a builtin name.
**
**  Returns the builtin's exit status (or 1 if we couldn't even apply
**  the redirs).
**
**  Sequence:
**    1. save_stdfds takes dup() backups of stdin and stdout. Fail → 1.
**    2. apply_redirs walks the redir list, opens files, dup2's them
**       onto the standard fds. If this fails: restore stdfds, return 1.
**    3. dispatch_builtin runs the actual builtin. Its output (or
**       input) goes through the redirected fds.
**    4. restore_stdfds copies our backups back over the redirected
**       fds, undoing the redirection. Without this, e.g. `pwd > out`
**       would leave the shell with its stdout pointing at `out`
**       forever.
**    5. Return whatever the builtin returned.
** ----------------------------------------------------------------------------
*/
static int	run_builtin_with_redirs(t_shell *shell, t_cmd *cmd)
{
	t_saved_fds	saved;
	int			rc;

	if (!cmd->redirs)
		return (dispatch_builtin(shell, cmd->argv));
	if (save_stdfds(&saved) < 0)
		return (1);
	if (apply_redirs(cmd->redirs) < 0)
	{
		restore_stdfds(&saved);
		return (1);
	}
	rc = dispatch_builtin(shell, cmd->argv);
	restore_stdfds(&saved);
	return (rc);
}

/*
** ----------------------------------------------------------------------------
**  execute_pipeline — public entry. Decide which strategy to use and
**                     return the $? to use for this command line.
**
**    shell  Full state. Used everywhere downstream.
**    cmds   The pipeline (one or more cmds). May be NULL.
**
**  Returns the bash-style exit status (0..255, or 128+sig for signal
**  deaths).
**
**  Decision logic (in order):
**    - cmds == NULL: nothing to do, return 0.
**    - expand_pipeline runs FIRST. Variable / quote / wildcard
**      expansion happens HERE, at execution time — not upfront —
**      so a pipeline on the right of `&&` / `||` sees the env and
**      cwd as left by the pipeline that ran before it. On alloc
**      failure return 1.
**    - Heredoc collection runs next. It reads body lines for every
**      `<< delim` redir on every cmd, stashing body fds on the redirs.
**      If Ctrl-C cancels: return 130 (matches bash), clear g_signal.
**      Other failure: return 1.
**    - cmds->next non-NULL: multi-stage pipeline. Delegate to
**      run_pipeline. Its return is the last stage's status.
**    - Single stage that is a subshell ( ... ): run_subshell_stage forks
**      and runs the inner tree (so cd/export/exit stay contained).
**    - Single cmd, no argv: empty-cmd-with-redirs. Just touch files.
**    - Single cmd, builtin: run in parent (state changes stick).
**    - Single cmd, external: fork + exec.
**
**  Empty argv[0] is a real command attempt, NOT no-command-at-all.
**  After expansion the first slot may end up empty — e.g. running
**  `""` directly, or `$UNDEF arg` where the var is unset. bash treats
**  this as a normal lookup of the command named "": find_in_path
**  fails (empty name doesn't match any file in PATH and isn't a
**  builtin), the child prints `minishell: : command not found` and
**  exits 127. We get that for free by letting empty-argv[0] flow to
**  is_builtin (returns 0) → run_external → find_in_path → 127. The
**  ONLY collapse to run_empty_cmd_redirs is when there is literally
**  no argv (cmds->argv NULL, or argv[0] NULL), i.e. a redirection-
**  only line like `> file`.
** ----------------------------------------------------------------------------
*/
int	execute_pipeline(t_shell *shell, t_cmd *cmds)
{
	if (!cmds)
		return (0);
	shell->cmds = cmds;
	if (expand_pipeline(shell, cmds) < 0)
		return (1);
	if (preprocess_heredocs(shell, cmds) < 0)
	{
		if (g_signal == SIGINT)
		{
			g_signal = 0;
			return (130);
		}
		return (1);
	}
	if (cmds->next)
		return (run_pipeline(shell, cmds));
	if (cmds->subshell)
		return (run_subshell_stage(shell, cmds));
	if (!cmds->argv || !cmds->argv[0])
		return (run_empty_cmd_redirs(cmds));
	if (is_builtin(cmds->argv[0]))
		return (run_builtin_with_redirs(shell, cmds));
	return (run_external(shell, cmds));
}
