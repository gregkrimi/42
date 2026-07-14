/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_dispatch.c                                :+:      :+:    :+:   */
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

#include "minishell.h"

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
**  free_child — release everything THIS process owns before a forked
**               child exits, so the inherited heap doesn't show as
**               leaked under `valgrind --trace-children`.
**
**    shell  Carries env, the parsed cmd list, and the readline line —
**           all inherited by the child via fork.
**
**  Frees: readline history (rl_clear_history), the cmd list (cmd_free_list,
**  which also closes any heredoc fds via redir_free_list), the env list,
**  and the current input line. Readline's other internals (keymaps,
**  terminal caps) have no public free API — those are the leaks the
**  subject explicitly tolerates.
**
**  Safe because after fork the child has its OWN copy of all this
**  memory — freeing here never touches the parent's structures.
** ----------------------------------------------------------------------------
*/
void	free_child(t_shell *shell)
{
	rl_clear_history();
	cmd_free_list(shell->cmds);
	env_free(&shell->env);
	free(shell->line);
}

/*
** ----------------------------------------------------------------------------
**  child_exit — free_child then exit. The single exit point for any
**               forked child that is NOT replaced by execve.
**
**    shell  For free_child.
**    code   The exit status to hand the parent's waitpid.
**
**  Every exit() in a child path (exec failure, redir failure, builtin
**  run inside a pipeline stage) goes through here so memory is always
**  released first.
** ----------------------------------------------------------------------------
*/
void	child_exit(t_shell *shell, int code)
{
	free_child(shell);
	exit(code);
}

/*
** ----------------------------------------------------------------------------
**  close_all_heredoc_fds — close every still-open heredoc fd in a whole
**                          command list.
**
**    cmds  Head of the pipeline's t_cmd list.
**
**  preprocess_heredocs opens ALL heredoc read-ends (one per heredoc,
**  across every stage) BEFORE any fork. So each forked child inherits
**  copies of EVERY stage's heredoc fd — not just its own. A child that
**  runs a builtin goes through child_exit -> free_child -> cmd_free_list,
**  which closes them; but a child that execve()s is REPLACED by the new
**  program and never reaches that cleanup, so the other stages' heredoc
**  fds would leak into the executed binary (valgrind --trace-children
**  --track-fds flags them as "inherited from parent").
**
**  Called right before execve in exec_external_or_die. The child's OWN
**  heredoc was already dup2'd onto stdin and closed (r->fd == -1) by
**  apply_redirs, so it's skipped here; this loop closes the leftovers
**  belonging to the other stages. Each child has its own copies, so
**  closing them never disturbs the parent or siblings.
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
		cmds = cmds->next;
	}
}
