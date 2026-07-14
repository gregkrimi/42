/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_node_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  executor_node_bonus.c — TREE-WALKING EXECUTOR WITH AND/OR SEMANTICS
** ============================================================================
**
**  Bonus-only file. Walks the t_node AST, evaluates each node according
**  to its type, returns the final $?.
**
**  THE THREE NODE TYPES
**
**     NODE_PIPELINE   Leaf. Delegate to execute_pipeline (the pipeline
**                     executor). Its return is the leaf's $?.
**
**     NODE_AND        Run left. If left SUCCEEDED ($? == 0), run right
**                     and the AND's status is right's. If left failed,
**                     SKIP right and the AND's status is left's.
**
**     NODE_OR         Run left. If left FAILED ($? != 0), run right
**                     and the OR's status is right's. If left
**                     succeeded, SKIP right and the OR's status is
**                     left's.
**
**  EXPANSION TIMING — WHY IT IS NOT DONE HERE
**  Variable / quote / wildcard expansion of each leaf pipeline happens
**  inside execute_pipeline, at the moment that leaf runs — NOT in an
**  upfront pass over the whole tree. This is mandatory for correctness:
**
**     export X=1 && echo $X      → echo must see X=1
**     cd /tmp && echo $PWD       → echo must see the new $PWD
**     false || echo $?           → echo must see 1 (false's status)
**
**  If the tree were expanded eagerly before any command ran, every
**  right-hand side would capture stale env / cwd / $?. Because we walk
**  left-then-right and update shell->last_status after the left side,
**  the right leaf's expand_pipeline (run from execute_pipeline) sees
**  exactly the state the left side left behind. A short-circuited
**  branch is never expanded at all — also matching bash.
**
**  SHORT-CIRCUIT MATTERS
**  Skipping the right side when AND's left fails (or OR's left
**  succeeds) is not optional — it's the whole point of the
**  operators. It also avoids unintended side effects (`make all &&
**  ./run` shouldn't run `./run` if `make` failed).
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  execute_node — public. Run the (sub)tree rooted at `node`, return $?.
**
**    shell  Full shell state (env, last_status, should_exit).
**    node   Root of the tree. NULL is a no-op success.
**
**  Returns the bash-style exit code (0..255 or 128+sig).
**
**  Leaf: hand off to execute_pipeline; its return is our return.
**
**  AND: run left. If status == 0 (left succeeded), recurse into right
**       and that becomes our status. Otherwise return left's status.
**
**  OR:  run left. If status != 0 (left failed), recurse into right
**       and that becomes our status. Otherwise return left's status.
**
**  shell->last_status is updated by each execute_pipeline call, so
**  it's always in sync with whatever leaf last ran.
** ----------------------------------------------------------------------------
*/
int	execute_node(t_shell *shell, t_node *node);

/*
** ----------------------------------------------------------------------------
**  free_child — release everything THIS process owns, before a forked
**               child exits. Prevents the inherited heap from showing as
**               leaked under `valgrind --trace-children`.
**
**    shell  Carries env, the parsed tree, and the readline line — all
**           inherited by the child via fork.
**
**  Frees: readline history (rl_clear_history), the AST (node_free,
**  which also closes any heredoc fds via redir_free_list), the env
**  list, and the current input line. Readline's other internal
**  allocations (keymaps, terminal caps) have no public free API and
**  are the leaks the subject explicitly tolerates.
**
**  Safe because after fork the child has its OWN copy of all this
**  memory — freeing here never touches the parent's structures.
** ----------------------------------------------------------------------------
*/
void	free_child(t_shell *shell)
{
	rl_clear_history();
	node_free(shell->tree);
	env_free(&shell->env);
	free(shell->line);
}

/*
** ----------------------------------------------------------------------------
**  child_exit — free_child then exit. The single exit point for any
**               forked child that is NOT replaced by execve (exec
**               failure, redir failure, builtin in a pipeline stage,
**               subshell body).
**
**    shell  For free_child.
**    code   The exit status handed to the parent's waitpid.
** ----------------------------------------------------------------------------
*/
void	child_exit(t_shell *shell, int code)
{
	free_child(shell);
	exit(code);
}

/*
** ----------------------------------------------------------------------------
**  run_subshell_stage — execute a `( ... )` pipeline stage in a forked
**                       child so its side effects stay contained.
**
**    shell  Full state.
**    cmd    The subshell stage: cmd->subshell is the inner expression
**           tree, cmd->redirs holds any redirs that followed the `)`.
**
**  Returns the bash-style $? of the subshell.
**
**  A subshell is its own world: `cd`, `export`, `unset`, `exit`, and
**  redirections inside `( ... )` must NOT affect the parent shell. bash
**  achieves that by forking, so we do too:
**    - Parent goes quiet on SIGINT/SIGQUIT (signals_set_waiting) while it
**      waits, then waitpid + extract_status give us $?.
**    - Child resets signals, applies the group's own redirs, runs the
**      whole subtree with execute_node (which itself may fork for
**      pipelines / externals), then free_child + exit with the subtree's
**      status. Being a separate process, any cd/export/exit it does dies
**      with it.
**
**  Called for a SINGLE-stage subshell pipeline (e.g. `(a && b)` or
**  `(a && b) > out`). When a subshell is one stage among several piped
**  stages, pipe_child runs execute_node directly in the already-forked
**  pipeline child instead.
** ----------------------------------------------------------------------------
*/
int	run_subshell_stage(t_shell *shell, t_cmd *cmd)
{
	pid_t	pid;
	int		wstatus;
	int		status;

	signals_set_waiting();
	pid = fork();
	if (pid < 0)
		return (error_print("fork", NULL, strerror(errno)), 1);
	if (pid == 0)
	{
		setup_child_signals();
		if (apply_redirs(cmd->redirs) < 0)
			child_exit(shell, 1);
		status = execute_node(shell, cmd->subshell);
		free_child(shell);
		exit(status);
	}
	while (waitpid(pid, &wstatus, 0) < 0)
		if (errno != EINTR)
			return (1);
	return (extract_status(wstatus));
}

int	execute_node(t_shell *shell, t_node *node)
{
	int	status;

	if (!node)
		return (0);
	if (node->type == NODE_PIPELINE)
		return (execute_pipeline(shell, node->pipeline));
	status = execute_node(shell, node->left);
	shell->last_status = status;
	if (node->type == NODE_AND && status == 0)
		return (execute_node(shell, node->right));
	if (node->type == NODE_OR && status != 0)
		return (execute_node(shell, node->right));
	return (status);
}
