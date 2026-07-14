/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  builtin_pwd.c — print working directory
** ============================================================================
**
**  The simplest builtin: print the kernel's current working directory and
**  return 0. We deliberately do NOT use $PWD here — bash's pwd builtin
**  shows the REAL cwd from the kernel, which can drift from $PWD when:
**    - Someone did `cd` through a symlink (PWD has the symlink path; the
**      kernel cwd is the resolved real path).
**    - The cwd was externally modified (e.g. a child renamed the dir).
**
**  Using getcwd() guarantees correctness; the trade-off is one syscall
**  per call, which is negligible for an interactive shell.
**
**  WHY getcwd(NULL, 0)
**  Calling getcwd with NULL and 0 is the glibc extension that asks
**  getcwd to malloc the buffer itself, sized to fit the path. Without
**  it we'd have to pre-allocate a PATH_MAX (4096) buffer for every
**  call. The malloc'd buffer is ours to free.
**
**  WHY shell AND args ARE UNUSED
**  builtin_pwd matches the uniform builtin signature (t_shell *, char **)
**  even though it needs neither, so dispatch_builtin can use a single
**  function-pointer table. (void) casts silence -Wunused-parameter.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  builtin_pwd — print current working directory to stdout.
**
**    shell  Unused. Cast to void.
**    args   Unused. The 42 subject doesn't require -L / -P flag parsing,
**           and bash's `pwd` with arguments is also a no-op for us.
**
**  Returns:
**    0  Success (path printed).
**    1  getcwd failed (rare — usually means the cwd was deleted or we
**       lost permissions on it). Errno is reported via strerror.
**
**  Flow:
**    1. getcwd(NULL, 0) — let libc malloc the right-sized buffer.
**    2. If NULL: errno tells us why (typically ENOENT or EACCES).
**       error_print formats the message; return 1.
**    3. ft_printf the path with a trailing newline (matches bash exactly).
**    4. free the buffer libc allocated for us.
** ----------------------------------------------------------------------------
*/
int	builtin_pwd(t_shell *shell, char **args)
{
	char		*cwd;
	const char	*pwd_env;

	(void)args;
	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		pwd_env = env_get(shell->env, "PWD");
		if (pwd_env)
		{
			ft_printf("%s\n", pwd_env);
			return (0);
		}
		error_print("pwd", NULL, strerror(errno));
		return (1);
	}
	ft_printf("%s\n", cwd);
	free(cwd);
	return (0);
}
