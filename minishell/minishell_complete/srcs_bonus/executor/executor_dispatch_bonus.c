/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_dispatch_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  executor_dispatch.c — BUILTIN NAME LOOKUP AND CALL DISPATCH
** ============================================================================
**
**  Two functions:
**    is_builtin(name)         — "is `name` one of our 7 builtins?"
**    dispatch_builtin(s, a)   — actually call the right builtin function
**
**  The seven builtins required by the 42 subject: pwd, env, echo, cd,
**  export, unset, exit. We hard-code them here.
**
**  THE +1 LENGTH IN EVERY ft_strncmp
**  Look at: ft_strncmp(name, "pwd", 4)
**  The literal "pwd" is 3 chars. We compare 4 BYTES — meaning we
**  also compare the NUL terminator. This makes ft_strncmp behave like
**  a full-string equality check:
**      "pwd" matches "pwd"           ← 4-byte compare succeeds
**      "pwd_thing" doesn't match     ← byte 4 of "pwd_thing" is '_', not '\0'
**      "pw" doesn't match            ← "pw"'s byte 3 is '\0', "pwd"'s is 'd'
**  Without the +1 we'd have false positives like "pwd_alternative"
**  matching "pwd".
**
**  WHY NOT ft_strcmp DIRECTLY
**  libft doesn't provide ft_strcmp. ft_strncmp + (longer arg len + 1)
**  is the idiomatic libft way.
**
**  DISPATCH USES if/else CHAIN, NOT FUNCTION POINTERS
**  We could store a (name, function-pointer) table and look up. But:
**    - 7 entries; the if-chain is tiny.
**    - Function pointer tables would need a static const array, which
**      norminette can flag depending on its configuration.
**    - The if-chain reads naturally and lets us put the most-common
**      builtins first (echo, cd) if we ever wanted to micro-optimise.
**  Note the FALL-THROUGH at the bottom: after testing 6 names, the
**  last possibility MUST be exit (caller already filtered via
**  is_builtin), so we don't even test for "exit" — we just call
**  builtin_exit directly.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  is_builtin — return 1 if `name` matches one of the 7 builtins.
**
**    name  String to test. NULL returns 0 (no builtin called NULL).
**
**  Returns 1 if it's a builtin, 0 otherwise. The caller
**  (execute_pipeline in executor.c) uses this to choose between
**  run_builtin_with_redirs and run_external.
**
**  Each ft_strncmp passes the length of the literal + 1 to force a
**  full equality check including the NUL terminator.
** ----------------------------------------------------------------------------
*/
int	is_builtin(const char *name)
{
	if (!name)
		return (0);
	if (ft_strncmp(name, "pwd", 4) == 0
		|| ft_strncmp(name, "env", 4) == 0
		|| ft_strncmp(name, "echo", 5) == 0
		|| ft_strncmp(name, "cd", 3) == 0
		|| ft_strncmp(name, "export", 7) == 0
		|| ft_strncmp(name, "unset", 6) == 0
		|| ft_strncmp(name, "exit", 5) == 0)
		return (1);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  dispatch_builtin — look up args[0] and call the matching builtin.
**
**    shell  Full shell state.
**    args   argv. args[0] MUST be a builtin name (caller already
**           filtered via is_builtin).
**
**  Returns whatever the builtin returns — that becomes $?.
**
**  Six explicit if/return tests, then a fall-through that assumes
**  "exit" is the only remaining possibility. If a future builtin gets
**  added, this fall-through must be updated to maintain the
**  is_builtin / dispatch_builtin contract.
** ----------------------------------------------------------------------------
*/
int	dispatch_builtin(t_shell *shell, char **args)
{
	if (ft_strncmp(args[0], "pwd", 4) == 0)
		return (builtin_pwd(shell, args));
	if (ft_strncmp(args[0], "env", 4) == 0)
		return (builtin_env(shell, args));
	if (ft_strncmp(args[0], "echo", 5) == 0)
		return (builtin_echo(shell, args));
	if (ft_strncmp(args[0], "cd", 3) == 0)
		return (builtin_cd(shell, args));
	if (ft_strncmp(args[0], "export", 7) == 0)
		return (builtin_export(shell, args));
	if (ft_strncmp(args[0], "unset", 6) == 0)
		return (builtin_unset(shell, args));
	return (builtin_exit(shell, args));
}

/*
** ----------------------------------------------------------------------------
**  close_all_heredoc_fds — close every still-open heredoc fd in ONE
**                          pipeline's command list (and any subshell a
**                          stage holds, recursively via close_tree_heredoc_fds).
**
**    cmds  Head of the pipeline's t_cmd list.
**
**  preprocess_heredocs opens ALL heredoc read-ends (one per heredoc,
**  across every stage) BEFORE any fork. So each forked child inherits
**  copies of EVERY stage's heredoc fd — not just its own. A child that
**  runs a builtin goes through child_exit -> free_child -> cmd_free_list,
**  which closes them; but a child that execve()s is REPLACED by the new
**  program and never reaches that cleanup, so the leftover heredoc fds
**  would leak into the executed binary (valgrind --trace-children
**  --track-fds flags them as "inherited from parent").
**
**  Per stage we also descend into cmd->subshell: a heredoc that lives
**  inside a `( ... )` group has its fd opened by that group's own
**  preprocess_heredocs, and an exec deeper still must close it too.
**
**  The child's OWN heredoc was already dup2'd onto stdin and closed
**  (r->fd == -1) by apply_redirs, so it's skipped here. Each child has
**  its own copies, so closing them never disturbs the parent or siblings.
** ----------------------------------------------------------------------------
*/
void	close_all_heredoc_fds(t_cmd *cmds)
{
	t_redir	*r;

	while (cmds)
	{
		r = cmds->redirs;
		while (r)
		{
			if (r->type == TOK_HEREDOC && r->fd >= 0)
			{
				close(r->fd);
				r->fd = -1;
			}
			r = r->next;
		}
		close_tree_heredoc_fds(cmds->subshell);
		cmds = cmds->next;
	}
}

/*
** ----------------------------------------------------------------------------
**  close_tree_heredoc_fds — close every still-open heredoc fd in a WHOLE
**                           AST, descending AND/OR nodes and subshells.
**
**    node  Root of the (sub)tree to sweep. NULL is a no-op.
**
**  WHY THE WHOLE TREE, NOT JUST shell->cmds
**  shell->cmds tracks only the INNERMOST pipeline currently executing —
**  each nested execute_pipeline overwrites it. So closing only
**  shell->cmds before an execve misses heredoc fds opened by an
**  ENCLOSING pipeline (`cat << A | (cmd)`) or by an EARLIER leaf of an
**  `&&` / `||` chain (`cat << A && cmd`): the main shell keeps those
**  read-ends open until end-of-line node_free, and every later forked
**  child inherits them. An exec'd grandchild never reaches that cleanup,
**  so the fd leaked into the executed binary ("inherited from parent").
**
**  Sweeping shell->tree — stable across all nesting — closes every
**  heredoc fd this process inherited, regardless of which pipeline or
**  branch opened it. Mirrors node_free's recursion. Mutually recursive
**  with close_all_heredoc_fds (which handles a pipeline leaf and dips
**  back into any subshell a stage carries).
** ----------------------------------------------------------------------------
*/
void	close_tree_heredoc_fds(t_node *node)
{
	if (!node)
		return ;
	if (node->type == NODE_PIPELINE)
		close_all_heredoc_fds(node->pipeline);
	else
	{
		close_tree_heredoc_fds(node->left);
		close_tree_heredoc_fds(node->right);
	}
}
