/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_pipeline_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  executor_pipeline.c — MULTI-STAGE PIPELINE EXECUTION
** ============================================================================
**
**  Handles command lines like:
**     cat file | grep error | wc -l
**
**  Each stage is its own forked process. Adjacent stages are connected
**  by a pipe — stage N's stdout flows into stage N+1's stdin.
**
**  THE PIPE PLUMBING IN DETAIL
**
**  pipe(fds) creates two new file descriptors:
**     fds[0]  the READ end
**     fds[1]  the WRITE end
**  Anything written to fds[1] becomes readable from fds[0]. Until
**  ALL processes holding fds[1] close it, fds[0]'s read will block
**  (waiting for more data) instead of returning EOF.
**
**  THE FD DISCIPLINE FOR EACH STAGE
**  For each stage N:
**     - dup2 prev_read onto stdin (if there's a previous stage).
**     - dup2 pipe_fds[1] onto stdout (if there's a next stage).
**     - close ALL of: prev_read, pipe_fds[0], pipe_fds[1] in the child.
**     - in the parent, also close prev_read and pipe_fds[1] AFTER
**       fork (the child copied them; the parent doesn't need them
**       anymore). KEEP pipe_fds[0] — that becomes the NEXT stage's
**       prev_read.
**
**  WHY EVERY UNUSED FD MUST BE CLOSED
**  If any process keeps fds[1] open (even a process that doesn't
**  intend to write), the reader on fds[0] will block forever
**  waiting for more data — even after the legitimate writer is done.
**  This is one of the classic "pipeline hangs" bugs. We avoid it by
**  closing aggressively in both child and parent at every step.
**
**  THE prev_read VARIABLE
**  prev_read holds the read end of the PREVIOUS stage's pipe (the
**  one whose write end the previous stage wrote into). The current
**  stage will dup2 prev_read onto its stdin. After fork, we close
**  prev_read in the parent (the child has its own copy now), then
**  set prev_read = pipe_fds[0] so the next iteration sees the new
**  read end.
**
**  WHY $? IS THE LAST STAGE'S STATUS
**  bash convention: a pipeline's exit status is the EXIT STATUS OF
**  ITS LAST STAGE. We reap all children but only the last one's
**  wstatus drives our return value.
**
**  PARTIAL-FORK FAILURE HANDLING
**  If one of the forks midway fails, we still have forked children
**  alive earlier. Returning straight away would leave them as
**  zombies. start_pipeline returns how many it managed to fork (i);
**  the caller passes that to wait_all so we reap exactly those many.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  wait_all — reap `count` children, return the LAST one's status.
**
**    pids   Array of pids in pipeline order.
**    count  Number of valid pids in the array (may be less than total
**           if some forks failed).
**
**  Returns the bash-style $? for the pipeline (= last stage's status).
**  If count is 0, returns 0.
**
**  Per pid:
**    1. waitpid in a loop, retrying on EINTR.
**    2. If we successfully waited AND this is the LAST stage
**       (i == count - 1), extract_status to get $?.
**    3. Otherwise just drain the child (don't use its status).
**
**  Why we reap ALL children even though we only care about the last
**  one's status: leaving children unreaped creates zombies — kernel
**  process table entries with no parent waitpid to claim them. Bash
**  is careful about this; we are too.
** ----------------------------------------------------------------------------
*/
static int	wait_all(pid_t *pids, int count)
{
	int	i;
	int	wstatus;
	int	last_status;

	last_status = 0;
	i = 0;
	while (i < count)
	{
		while (waitpid(pids[i], &wstatus, 0) < 0)
		{
			if (errno != EINTR)
				break ;
		}
		if (i == count - 1)
			last_status = extract_status(wstatus);
		i++;
	}
	return (last_status);
}

/*
** ----------------------------------------------------------------------------
**  pipe_child — child-side body for one stage of a pipeline.
**
**    shell      For env.
**    cmd        This stage's t_cmd.
**    prev_read  Read end of the previous stage's pipe (or -1 for stage 0).
**    pipe_fds   This stage's pipe (or [-1, -1] for the last stage).
**
**  Doesn't return — either exec replaces the image or we exit.
**
**  Step by step:
**    1. setup_child_signals — reset SIGINT/SIGQUIT to SIG_DFL.
**
**    2. Wire stdin:
**       if prev_read is valid (>= 0):
**         - dup2 prev_read onto STDIN_FILENO (now stdin == prev_read)
**         - close prev_read (we're using the duplicate now)
**
**    3. Wire stdout:
**       if pipe_fds has been opened (pipe_fds[0] >= 0 means yes):
**         - dup2 pipe_fds[1] onto STDOUT_FILENO
**         - close pipe_fds[0] (we don't read from our own pipe)
**         - close pipe_fds[1] (we're using the duplicate)
**
**    4. apply_redirs — explicit `> file` redirs OVERRIDE pipe wiring.
**       Bash semantics: `cmd1 | cmd2 > file` — cmd2's stdout goes to
**       file, not to a (non-existent) cmd3. Pipe-stdout-to-pipe was
**       installed in step 3; apply_redirs overwrites with the file.
**       Failure exits with 1.
**
**    5. Branch on cmd type:
**       - subshell stage ( ... ): run the inner tree with execute_node
**         (already inside this forked child, so no extra fork), exit with
**         its status. This is what lets `(a && b) | c` and `c | (a && b)`
**         work — a parenthesised group as one stage of a pipeline.
**       - empty cmd (just redirs): exit 0 — files have been touched
**         by apply_redirs already.
**       - builtin: dispatch and exit with the builtin's return code.
**         (This is the IN-CHILD builtin case — different from the
**         single-cmd parent-side builtin invocation in executor.c. In
**         a pipeline, even builtins fork because their stdin/stdout
**         are pipe ends.)
**       - external: exec_external_or_die handles it; doesn't return.
** ----------------------------------------------------------------------------
*/
static void	pipe_child(t_shell *shell, t_cmd *cmd, int prev_read, int *pipe_fds)
{
	setup_child_signals();
	if (prev_read >= 0)
	{
		dup2(prev_read, STDIN_FILENO);
		close(prev_read);
	}
	if (pipe_fds[0] >= 0)
	{
		dup2(pipe_fds[1], STDOUT_FILENO);
		close(pipe_fds[0]);
		close(pipe_fds[1]);
	}
	if (apply_redirs(cmd->redirs) < 0)
		child_exit(shell, 1);
	if (cmd->subshell)
		child_exit(shell, execute_node(shell, cmd->subshell));
	if (!cmd->argv || !cmd->argv[0])
		child_exit(shell, 0);
	if (is_builtin(cmd->argv[0]))
		child_exit(shell, dispatch_builtin(shell, cmd->argv));
	exec_external_or_die(shell, cmd);
}

/*
** ----------------------------------------------------------------------------
**  close_three — close a, b and c if they're valid fds (-1 is skipped).
**
**  Used by start_pipeline in two ways:
**    - After each successful fork: close the fds the parent no longer
**      needs (prev_read from BEFORE this iteration, and pipe_fds[1]
**      which the child inherited and the parent must not keep open or
**      the next stage blocks on read forever). The 3rd arg is -1 there.
**    - On a pipe()/fork() ERROR mid-pipeline: close prev_read AND both
**      ends of the pipe we may have just opened, so a failed launch
**      doesn't leak fds in the parent. On a pipe() failure pipe_fds is
**      still [-1, -1], so those are simply skipped.
**
**  The fd >= 0 guards let us pass -1 placeholders freely.
** ----------------------------------------------------------------------------
*/
static void	close_three(int a, int b, int c)
{
	if (a >= 0)
		close(a);
	if (b >= 0)
		close(b);
	if (c >= 0)
		close(c);
}

/*
** ----------------------------------------------------------------------------
**  start_pipeline — fork every stage, wire pipes, fill pids[].
**
**    shell  Full state.
**    cmds   Head of the t_cmd pipeline.
**    pids   Pre-allocated array (caller sized it to the total stage
**           count). Filled with pids in pipeline order.
**
**  Returns the number of stages SUCCESSFULLY forked. May be less than
**  total if a pipe()/fork() failed midway.
**
**  Per stage (iteration of the while loop):
**    1. Initialise pipe_fds to [-1, -1].
**    2. If this isn't the LAST stage (cmds->next is non-NULL),
**       create the pipe for THIS stage to write to. If pipe() fails:
**       return early (i = forked-so-far count).
**    3. fork(). On error: return i. On 0 (child): hand off to pipe_child
**       (doesn't return) — but FIRST free the inherited copy of the pids
**       array. Only the PARENT waits on it, so a child that later exits
**       without execve (a builtin or subshell stage) must not keep it, or
**       valgrind reports it as still-reachable. We free it inside the `if`
**       test via the comma operator `(free(pids), 1)` — free runs, the
**       expression is truthy, and pipe_child then runs — so the function
**       stays one statement shorter (and under the 25-line norm cap).
**    4. PARENT path: close fds we don't need:
**         - prev_read (we copied it into the child; parent's done with it).
**         - pipe_fds[1] (write end — the CHILD wrote to it; parent
**           shouldn't keep it open or the NEXT stage will block on
**           read forever waiting for the parent to close).
**       Then set prev_read = pipe_fds[0] for the next iteration.
**    5. Advance cmds and i.
**
**  After the loop, all pipe ends in the parent are closed except
**  the LAST prev_read — which is pipe_fds[0] of the last stage's
**  predecessor's pipe. Wait — that's already closed by close_three
**  on the iteration AFTER it was set. Let me re-check...
**
**  Actually: on the iteration where we PROCESS the last stage,
**  pipe_fds is [-1, -1] (we didn't open one because cmds->next is
**  NULL). So close_three(prev_read, -1) closes the last "real"
**  prev_read. After that, prev_read = -1, and the loop terminates.
**  All fds correctly closed.
** ----------------------------------------------------------------------------
*/
static int	start_pipeline(t_shell *shell, t_cmd *cmds, pid_t *pids)
{
	int	pipe_fds[2];
	int	prev_read;
	int	i;

	prev_read = -1;
	i = 0;
	while (cmds)
	{
		pipe_fds[0] = -1;
		pipe_fds[1] = -1;
		if (cmds->next && pipe(pipe_fds) < 0)
			return (close_three(prev_read, pipe_fds[0], pipe_fds[1]), i);
		pids[i] = fork();
		if (pids[i] < 0)
			return (close_three(prev_read, pipe_fds[0], pipe_fds[1]), i);
		if (pids[i] == 0 && (free(pids), 1))
			pipe_child(shell, cmds, prev_read, pipe_fds);
		close_three(prev_read, pipe_fds[1], -1);
		prev_read = pipe_fds[0];
		cmds = cmds->next;
		i++;
	}
	return (i);
}

/*
** ----------------------------------------------------------------------------
**  run_pipeline — public entry. Set up pids array, fork all stages,
**                 wait for all.
**
**    shell  Full state.
**    cmds   Head of the t_cmd pipeline. Caller guarantees cmds->next
**           is non-NULL (otherwise execute_pipeline would handle it
**           as a single command).
**
**  Returns the bash-style $? for the pipeline (last stage's status).
**
**  Flow:
**    1. Count stages by walking cmds. We need this to size pids[].
**    2. ft_calloc the pids array. NULL → return 1 (couldn't even start).
**    3. signals_set_waiting — parent goes silent for SIGINT/SIGQUIT.
**    4. start_pipeline forks every stage and fills pids[]. Returns
**       how many it forked (could be less than total if any failed).
**    5. If forked is 0: nothing was launched; free pids, return 1.
**    6. wait_all reaps the forked children. Returns last stage's $?.
**    7. Free pids, return the status.
**
**  Note we DON'T deallocate the heredoc fds here — that's the caller's
**  (shell_loop's) responsibility via cmd_free_list. Each child has
**  its own dup'd copy of any heredoc fd it needed; the originals in
**  cmd->redirs->fd persist until cmd_free_list.
** ----------------------------------------------------------------------------
*/
int	run_pipeline(t_shell *shell, t_cmd *cmds)
{
	pid_t	*pids;
	int		total;
	int		forked;
	t_cmd	*cur;

	total = 0;
	cur = cmds;
	while (cur)
	{
		total++;
		cur = cur->next;
	}
	pids = ft_calloc(total, sizeof(pid_t));
	if (!pids)
		return (1);
	signals_set_waiting();
	forked = start_pipeline(shell, cmds, pids);
	if (forked == 0)
	{
		free(pids);
		return (1);
	}
	total = wait_all(pids, forked);
	free(pids);
	return (total);
}
