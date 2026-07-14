/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  builtin_cd.c — change working directory + maintain PWD / OLDPWD
** ============================================================================
**
**  bash semantics we implement:
**
**    cd           Equivalent to cd $HOME. If HOME unset → error.
**    cd <dir>     chdir(dir). On success, update PWD and OLDPWD.
**    cd -         chdir($OLDPWD), then PRINT the new dir (bash does this).
**                 If OLDPWD unset → error.
**    cd a b ...   Error: too many arguments.
**
**  THE PWD / OLDPWD DANCE
**  After a successful chdir, we MUST update two env variables so the
**  shell stays consistent with bash:
**     OLDPWD ← the cwd we were in BEFORE the chdir
**     PWD    ← the cwd we are in AFTER the chdir
**
**  We capture old_pwd BEFORE chdir (via getcwd), then call chdir,
**  then capture new_pwd via getcwd again. This is the only sequence
**  that produces correct values for both, regardless of symlinks.
**
**  WHY WE DON'T USE $PWD AS THE STARTING POINT FOR OLDPWD
**  $PWD can be stale (someone unset it; someone ran chdir via an
**  external program in a child — wait, that wouldn't affect us... but
**  user-modifiable, so untrusted). getcwd reads from the kernel; it's
**  authoritative.
**
**  ERROR RETURN VALUES
**    0 on success.
**    1 on any error (HOME unset, too many args, chdir failed).
**  We don't propagate errno to $? — bash's `cd` also returns 1 for all
**  failures, not the errno value.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  cd_resolve_oldpwd — resolve the `cd -` target from $OLDPWD.
**
**    shell  Provides shell->env for the OLDPWD lookup.
**
**  Returns the OLDPWD value as a borrowed pointer, or NULL if OLDPWD is
**  unset (bash prints "cd: OLDPWD not set" and returns 1 in that case;
**  we mirror it via error_print). The returned pointer is borrowed from
**  the env table — the caller must NOT free it, and must use it BEFORE
**  cd_update_env runs, since that overwrites OLDPWD (which may free the
**  old string). builtin_cd respects this: it chdir's to the target
**  first, then updates the env.
** ----------------------------------------------------------------------------
*/
static const char	*cd_resolve_oldpwd(t_shell *shell)
{
	const char	*oldpwd;

	oldpwd = env_get(shell->env, "OLDPWD");
	if (!oldpwd)
		error_print("cd", NULL, "OLDPWD not set");
	return (oldpwd);
}

/*
** ----------------------------------------------------------------------------
**  cd_resolve_target — figure out which directory to chdir to.
**
**    shell  Provides shell->env for the HOME lookup.
**    args   argv. args[0] = "cd". args[1] = target or NULL.
**
**  Returns the target path as a borrowed pointer (caller must NOT free
**  — it's either a pointer into args[1] or a pointer into the env
**  table). NULL on error (already printed via error_print).
**
**  Three cases:
**    1. args[1] is NULL → no argument → use $HOME.
**         - env_get returns the value of HOME or NULL if unset.
**         - If NULL, print "HOME not set" and return NULL.
**    2. args[2] is non-NULL → too many arguments. Error, return NULL.
**    3. Single argument case → return args[1] directly.
**
**  Note: we don't validate that args[1] exists as a directory here.
**  chdir will do that for us and report the right errno (ENOENT,
**  ENOTDIR, EACCES) which becomes the message string.
** ----------------------------------------------------------------------------
*/
static const char	*cd_resolve_target(t_shell *shell, char **args)
{
	const char	*home;

	if (!args[1])
	{
		home = env_get(shell->env, "HOME");
		if (!home)
			error_print("cd", NULL, "HOME not set");
		return (home);
	}
	if (args[2])
	{
		error_print("cd", NULL, "too many arguments");
		return (NULL);
	}
	if (!ft_strncmp(args[1], "-", 2))
		return (cd_resolve_oldpwd(shell));
	return (args[1]);
}

/*
** ----------------------------------------------------------------------------
**  cd_update_env — write OLDPWD and PWD after a successful chdir.
**
**    shell    Provides shell->env (we env_set into it).
**    old_pwd  The cwd captured BEFORE chdir. May be NULL if getcwd
**             failed back then (rare — typically means the original
**             directory was deleted while we were in it). In that
**             case we skip the OLDPWD update.
**
**  We re-call getcwd to get the NEW cwd (post-chdir), env_set PWD,
**  then free the returned buffer. If this second getcwd fails we
**  silently skip the PWD update — bash also tolerates this (the env
**  just doesn't get updated; the actual cwd is still correct).
**
**  env_set's return value is ignored: a failure here means out-of-
**  memory, which is rare enough that we don't try to recover. The
**  chdir already succeeded so the user's filesystem position is
**  correct; the env staleness is a secondary problem.
** ----------------------------------------------------------------------------
*/
static void	cd_update_env(t_shell *shell, char *old_pwd)
{
	char	*new_pwd;

	if (old_pwd)
		env_set(&shell->env, "OLDPWD", old_pwd);
	new_pwd = getcwd(NULL, 0);
	if (new_pwd)
	{
		env_set(&shell->env, "PWD", new_pwd);
		free(new_pwd);
	}
}

/*
** ----------------------------------------------------------------------------
**  builtin_cd — public entry point.
**
**    shell  Used for env lookup and update.
**    args   argv.
**
**  Returns 0 on success, 1 on any failure.
**
**  Step by step:
**    1. cd_resolve_target picks the destination string (HOME / args[1])
**       or NULL on error. Error message already printed inside.
**    2. Capture old_pwd via getcwd. Stored before chdir so it reflects
**       the pre-cd state.
**    3. chdir to the target. On failure: print "cd: <target>: <reason>"
**       (the reason is strerror(errno) — e.g. "No such file or directory"),
**       free old_pwd (in case getcwd succeeded), return 1.
**    4. On success: update OLDPWD and PWD via cd_update_env, free
**       old_pwd, return 0.
** ----------------------------------------------------------------------------
*/
int	builtin_cd(t_shell *shell, char **args)
{
	const char	*target;
	char		*old_pwd;

	target = cd_resolve_target(shell, args);
	if (!target)
		return (1);
	old_pwd = getcwd(NULL, 0);
	if (chdir(target) < 0)
	{
		error_print("cd", target, strerror(errno));
		free(old_pwd);
		return (1);
	}
	cd_update_env(shell, old_pwd);
	free(old_pwd);
	if (args[1] && !ft_strncmp(args[1], "-", 2))
		builtin_pwd(shell, args);
	return (0);
}
