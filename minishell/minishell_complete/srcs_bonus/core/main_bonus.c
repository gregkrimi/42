/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  main.c — program entry point
** ============================================================================
**
**  main()'s job is intentionally tiny: build a t_shell, hand it to the REPL
**  (shell_loop in shell_loop.c), then clean up and return the last command's
**  exit status. Everything interesting happens inside shell_loop.
**
**  WHY t_shell IS A STACK LOCAL
**  The shell state has exactly one instance and exists for the entire
**  lifetime of the program. Putting it on the stack of main() means:
**    - No malloc/free dance for the shell struct itself.
**    - The struct is automatically gone when main returns — no leak path.
**    - shell_loop receives a `t_shell *` so it can mutate `last_status`
**      and `should_exit` in place; every other layer that needs to read
**      or modify shell state gets that same pointer threaded through it.
**
**  THE THIRD argv: envp
**  POSIX gives main() an optional third parameter: a NULL-terminated array
**  of "KEY=VALUE" strings representing the process's environment. We use
**  it for env_init rather than the `extern char **environ` global because
**  it's the cleanly-passed form and avoids depending on a glibc-specific
**  global.
**
**  THE EXIT STATUS HAND-OFF
**  When the loop ends (Ctrl-D or `exit` builtin), shell.last_status holds
**  the bash-compatible exit code (0..255, or 128 + signal). Returning it
**  from main makes the shell's exit visible to whoever invoked us.
**
**  WHY rl_clear_history AT SHUTDOWN
**  Readline maintains its own internal history list, allocated via its
**  own malloc calls. Without rl_clear_history, valgrind reports those as
**  "still reachable" — they're not strictly leaks (the OS reclaims them),
**  but clearing keeps valgrind output tidy and the subject expects no
**  reachable bytes that WE could have freed.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  main — initialise the shell, run the REPL, clean up, return $?.
**
**    argc, argv  Unused (the shell takes no command-line arguments in the
**                mandatory part). Cast to void to silence -Wunused-parameter
**                without removing them from the signature, which 42 expects
**                to look bash-like.
**    envp        The third argv — passed to env_init to populate our
**                internal t_list environment. Can be NULL on some kernels
**                if the parent exec'd us oddly; env_init handles that.
**
**  Order of operations:
**    1. Build the env table from envp. If allocation fails AND envp had
**       any content, return 1 (we can't safely continue). An empty envp
**       producing a NULL list is OK — we run with no env.
**    2. Initialise the two int fields: last_status = 0 (matches bash's
**       starting $?), should_exit = 0 (loop continues).
**    3. Install the interactive signal handlers. shell_loop reinstalls
**       them at the top of every iteration but we do an initial install
**       so the FIRST readline call already has them in effect.
**    4. Hand off to shell_loop. Returns when Ctrl-D or `exit` is hit.
**    5. Free env, clear readline history, return last_status.
** ----------------------------------------------------------------------------
*/
int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argc;
	(void)argv;
	shell.env = env_init(envp);
	if (!shell.env && envp && envp[0])
		return (1);
	shell.last_status = 0;
	shell.should_exit = 0;
	shell.line = NULL;
	shell.tree = NULL;
	shell.cmds = NULL;
	signals_setup_interactive();
	shell_loop(&shell);
	env_free(&shell.env);
	rl_clear_history();
	return (shell.last_status);
}
