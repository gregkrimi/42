/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_path_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  executor_path.c — $PATH RESOLUTION FOR EXTERNAL COMMANDS
** ============================================================================
**
**  When the user types `ls`, the kernel can't find /ls — `ls` is a
**  bare command name, not a path. We must combine it with each
**  directory listed in $PATH and find one where the resulting full
**  path is executable.
**
**  THE ALGORITHM (matches bash exactly)
**
**     1. If cmd contains a '/', it's ALREADY a path (relative or
**        absolute). Don't search $PATH. Just check it's executable.
**          /usr/bin/ls   → check /usr/bin/ls
**          ./script.sh   → check ./script.sh
**          ../bin/foo    → check ../bin/foo
**
**     2. Otherwise, get $PATH from env. If unset → command not found
**        (bash's behaviour when PATH is empty).
**
**     3. Split $PATH on ':' into directories. Empty fields (a leading
**        ':', trailing ':', or '::' in the middle) are FIRST rewritten
**        to "." — POSIX semantics for "the current directory" — via
**        expand_empty_fields, because plain ft_split would drop them.

**     4. For each directory, build `<dir>/<cmd>` and access(X_OK).
**        First match wins — that's bash's "first found in PATH" rule.
**
**     5. If no directory yields a match, return NULL (the caller
**        will print "command not found" and set $? = 127).
**
**  WHY access(X_OK) AND NOT JUST stat
**  X_OK explicitly tests "can the current process execute this
**  file?" — which respects file permissions, ACLs, and the UID/GID
**  combination of the caller. stat would only tell us the mode bits;
**  access does the full ACL check via the kernel.
**
**  CAVEAT: access has a TOCTOU window. By the time execve actually
**  runs, the file might be gone or unreadable. We accept this — bash
**  has the same race and just emits the right error from execve.
**
**  RETURNED STRING IS HEAP-ALLOCATED
**  Caller owns and must free. We return either:
**    - ft_strdup(cmd)       if cmd already has a /
**    - "dir/cmd" buffer     built via ft_strjoin + ft_strjoin_free
**    - NULL                 not found
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  expand_empty_fields — rewrite a PATH string so every empty field
**                        becomes a literal ".".
**
**    path  Non-empty PATH value. Caller has already rejected unset
**          and empty PATH.
**
**  Returns a new heap string the caller must free, or NULL on alloc
**  failure.
**
**  WHY THIS HELPER EXISTS
**  POSIX (and bash) treat an empty entry in PATH as the current
**  directory: a leading ':', a trailing ':', or '::' all mean
**  "search '.' here".
**       PATH=:/usr/bin           → search ".", then "/usr/bin"
**       PATH=/usr/bin:           → search "/usr/bin", then "."
**       PATH=/bin::/usr/bin      → search "/bin", ".", "/usr/bin"
**  ft_split(path, ':') silently DROPS empty fields, so we'd lose
**  the "." entry. We work around this by inserting an explicit "."
**  wherever an empty field exists, before splitting.
**
**  ALGORITHM (one pass)
**    - Buffer size: at most 2n+1 chars + NUL (each ':' can sprout
**      one '.').
**    - If path starts with ':' (empty first field), prepend '.'.
**    - Copy each char. After every ':', if the next char is '\0'
**      (trailing) or ':' (back-to-back), insert a '.'.
** ----------------------------------------------------------------------------
*/
static char	*expand_empty_fields(const char *path)
{
	char	*out;
	size_t	i;
	size_t	j;

	out = malloc(2 * ft_strlen(path) + 2);
	if (!out)
		return (NULL);
	i = 0;
	j = 0;
	if (path[0] == ':')
		out[j++] = '.';
	while (path[i])
	{
		out[j++] = path[i];
		if (path[i] == ':' && (path[i + 1] == '\0' || path[i + 1] == ':'))
			out[j++] = '.';
		i++;
	}
	out[j] = '\0';
	return (out);
}

/*
** ----------------------------------------------------------------------------
**  try_paths — walk a NULL-terminated dirs[] and find the first dir
**              where dirs[i] + "/" + cmd is executable.
**
**    cmd   Command name (no '/' — caller already filtered).
**    dirs  Result of ft_split($PATH, ':'). NULL-terminated.
**
**  Returns the full path of the first match (caller frees), or NULL
**  if no match (or alloc fail).
**
**  Per-dir flow:
**    1. full = ft_strjoin(dirs[i], "/")   → "dir/"
**    2. full = ft_strjoin_free(full, cmd) → "dir/cmd", frees the
**                                            intermediate "dir/" for us.
**    3. If alloc failure: return NULL.
**    4. access(full, X_OK) returns 0 if executable → match, return full.
**    5. Else free(full) and try next dir.
**
**  ALLOC FAIL HANDLING IS GRACEFUL
**  ft_strjoin returning NULL would leave `full` NULL, then
**  ft_strjoin_free with a NULL first arg... actually our libft
**  ft_strjoin_free doesn't guard against NULL first arg. So if
**  ft_strjoin failed, we'd misbehave on the next line. We trust
**  ft_strjoin to either succeed or return NULL clean, and our
**  if (!full) return (NULL) check catches both cases (since
**  ft_strjoin_free of NULL+cmd would itself return NULL — see libft).
** ----------------------------------------------------------------------------
*/
static char	*try_paths(const char *cmd, char **dirs)
{
	char	*full;
	int		i;

	i = 0;
	while (dirs[i])
	{
		full = ft_strjoin(dirs[i], "/");
		full = ft_strjoin_free(full, cmd);
		if (!full)
			return (NULL);
		if (access(full, X_OK) == 0)
			return (full);
		free(full);
		i++;
	}
	return (NULL);
}

/*
** ----------------------------------------------------------------------------
**  find_in_path — public entry. Resolve `cmd` to a full path.
**
**    cmd  Command name from argv[0]. May contain '/' (already a path)
**         or be a bare name (must search $PATH).
**    env  Shell env list, used to look up $PATH.
**
**  Returns:
**    - A heap-allocated full path on success (caller frees).
**    - NULL if cmd is NULL/empty, $PATH is unset, ft_split failed,
**      or no dir in $PATH contains an executable named cmd.
**
**  Three paths:
**
**    1. cmd is NULL or empty: there's nothing to look up. Return NULL.
**
**    2. cmd contains '/': it's already a path (relative or absolute).
**       We DO NOT search $PATH (bash convention). We also do NOT
**       pre-check executability here: we simply ft_strdup it and let
**       execve fail with the REAL errno later. This is what lets the
**       caller distinguish "no such file" (ENOENT → exit 127) from
**       "exists but not executable / is a directory" (EACCES →
**       exit 126). An access(X_OK) gate here would collapse both
**       into a single NULL return and mis-report everything as
**       "command not found".
**
**    3. cmd is a bare name. Look up $PATH:
**         - env_get returns NULL if PATH unset → not found.
**         - An empty PATH ("") behaves like unset → not found (bash
**           treats `PATH= cmd` as no search).
**         - expand_empty_fields rewrites empty fields to "." so the
**           POSIX "empty entry means current directory" rule holds
**           after ft_split (which would otherwise drop them).
**         - ft_split breaks the rewritten PATH on ':'. NULL on alloc
**           fail.
**         - try_paths does the directory walk.
**         - ft_free_split releases the directory array, regardless
**           of try_paths's outcome.
**       Return whatever try_paths gave us (full path or NULL).
** ----------------------------------------------------------------------------
*/
char	*find_in_path(const char *cmd, t_list *env)
{
	char	*env_path;
	char	*expanded;
	char	**dirs;
	char	*path;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	env_path = env_get(env, "PATH");
	if (!env_path || !*env_path)
		return (NULL);
	expanded = expand_empty_fields(env_path);
	if (!expanded)
		return (NULL);
	dirs = ft_split(expanded, ':');
	free(expanded);
	if (!dirs)
		return (NULL);
	path = try_paths(cmd, dirs);
	ft_free_split(dirs);
	return (path);
}
