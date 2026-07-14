/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_wildcard_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_wildcard_bonus.c — WILDCARD DETECTION + PATTERN MATCH + CWD GLOB
** ============================================================================
**
**  Wildcards in this minishell:
**     *   matches zero or more of any character
**     ?   NOT supported (would require character matching)
**     []  NOT supported (would require character classes)
**     **  NOT supported (no recursive globbing)
**
**  Only the cwd is searched. We do not support `dir/<pattern>.c` or
**  absolute patterns. Subject explicitly limits wildcards to "the
**  current working directory".
**
**  HIDDEN FILES (dotfiles)
**  Bash default: `*` does NOT match files starting with `.` (unless
**  `dotglob` is set). We match this: the pattern must explicitly start
**  with `.` to match a hidden file. So `.*` matches dotfiles, `*` does
**  not.
**
**  HOW MATCHING WORKS — RECURSIVE BACKTRACK
**  wildcard_match is a 4-case recursive matcher. For each call:
**     1. Collapse adjacent `**` to a single `*` (harmless, prevents
**        pathological branching).
**     2. If the pattern is empty, match iff the name is also empty.
**     3. If the pattern starts with `*`, match if EITHER (a) the rest
**        of the pattern matches the whole name (`*` matched zero
**        chars) OR (b) the pattern still matches name + 1 (`*` matched
**        one more char). The `*name &&` guard in (b) prevents
**        infinite recursion when name is empty.
**     4. Otherwise: match if the first chars are equal AND the rest
**        recursively matches.
**     5. Otherwise: no match.
**
**  Recursive depth is at most O(N + M) where N is the name length and
**  M is the number of literal segments between `*`s — both tiny for
**  shell file patterns.
**
**  NO-MATCH POLICY (bash default)
**  If the cwd contains no file matching the pattern, the pattern is
**  left literal in argv. So `echo *` in an empty cwd prints "*". This
**  matches bash without `failglob` or `nullglob` options.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  wildcard_match — does `name` match `pat` (with `*` wildcards)?
**
**    pat   Glob pattern. Contains literal chars and `*`.
**    name  Filename to test.
**
**  Returns 1 on match, 0 otherwise.
**
**  See file header for the recursive algorithm.
** ----------------------------------------------------------------------------
*/
int	wildcard_match(const char *pat, const char *name)
{
	while (*pat == '*' && *(pat + 1) == '*')
		pat++;
	if (!*pat)
		return (!*name);
	if (*pat == '*')
		return (wildcard_match(pat + 1, name)
			|| (*name && wildcard_match(pat, name + 1)));
	if (*pat == *name && *name)
		return (wildcard_match(pat + 1, name + 1));
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  sort_strings — in-place ascending sort of a char *[] by strcmp order.
**
**    arr  Pointer array. Sorted in-place.
**    n    Length of arr (NOT counting the trailing NULL).
**
**  Bubble sort: O(N²), but file lists are small (typically <100 entries).
**  Required because bash sorts glob results alphabetically.
**
**  ft_strncmp with (len_a + len_b + 1) compares enough bytes to walk
**  both strings to their NULs — equivalent to ft_strcmp.
** ----------------------------------------------------------------------------
*/
static void	sort_strings(char **arr, int n)
{
	int		i;
	int		j;
	char	*tmp;
	size_t	la;
	size_t	lb;

	i = 0;
	while (i < n - 1)
	{
		j = 0;
		while (j < n - 1 - i)
		{
			la = ft_strlen(arr[j]);
			lb = ft_strlen(arr[j + 1]);
			if (ft_strncmp(arr[j], arr[j + 1], la + lb + 1) > 0)
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

/*
** ----------------------------------------------------------------------------
**  is_dotdir — is the directory entry name exactly "." or ".."?
**
**    name  A readdir d_name.
**
**  Returns 1 for "." and "..", 0 for anything else.
**
**  Pathname expansion in bash NEVER yields "." or ".." — not even for
**  a pattern like `.*` that explicitly starts with a dot. They are the
**  current- and parent-directory links, not real files to glob. So
**  `echo .*` must print `.hidden`, not `. .. .hidden`. glob_walk_dir
**  uses this to drop them before pattern matching.
** ----------------------------------------------------------------------------
*/
static int	is_dotdir(const char *name)
{
	if (name[0] != '.')
		return (0);
	if (name[1] == '\0')
		return (1);
	if (name[1] == '.' && name[2] == '\0')
		return (1);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  glob_walk_dir — readdir loop. For each entry that's not skipped,
**                  dup its name into matches[].
**
**    dir       Open DIR* (caller owns; closedir is the caller's job).
**    pattern   Pattern to match each entry against.
**    matches   Pre-allocated 1024-element char *[] (NULL-terminated by
**              ft_calloc's zero-fill).
**
**  Returns the number of matches added (0..1023) or -1 on alloc fail.
**
**  Skip rules (inlined for norm-compliance):
**    - Entry is "." or ".." — skip ALWAYS (is_dotdir); pathname
**      expansion never produces these.
**    - Entry starts with '.' AND pattern doesn't — skip (hidden file
**      filter, bash default).
**    - wildcard_match returns 0 — skip (no pattern match).
**    - We've already collected 1023 matches — skip (overflow guard).
** ----------------------------------------------------------------------------
*/
static int	glob_walk_dir(DIR *dir, const char *pattern, char **matches)
{
	struct dirent	*entry;
	int				count;

	count = 0;
	entry = readdir(dir);
	while (entry)
	{
		if (!is_dotdir(entry->d_name)
			&& (entry->d_name[0] != '.' || pattern[0] == '.')
			&& wildcard_match(pattern, entry->d_name) && count < 1023)
		{
			matches[count] = ft_strdup(entry->d_name);
			if (!matches[count])
				return (-1);
			count++;
		}
		entry = readdir(dir);
	}
	return (count);
}

/*
** ----------------------------------------------------------------------------
**  glob_cwd — open ".", call glob_walk_dir, sort and return.
**
**    pattern  Pattern to glob (after expand_vars + strip_quotes).
**
**  Returns a fresh NULL-terminated char ** of matches sorted
**  alphabetically, OR NULL on any of:
**    - opendir(".") failure (e.g. cwd unreadable)
**    - allocation failure
**    - no matches found
**
**  A NULL return means "leave the pattern literal" (bash's default
**  no-match policy). Callers should NOT treat NULL as an error.
**
**  The `count <= 0` branch handles both "walk reported error" (-1)
**  and "no matches" (0) with the same NULL+cleanup path.
** ----------------------------------------------------------------------------
*/
char	**glob_cwd(const char *pattern)
{
	DIR		*dir;
	char	**matches;
	int		count;

	dir = opendir(".");
	if (!dir)
		return (NULL);
	matches = ft_calloc(1024, sizeof(char *));
	if (!matches)
		return (closedir(dir), NULL);
	count = glob_walk_dir(dir, pattern, matches);
	closedir(dir);
	if (count <= 0)
		return (ft_free_split(matches), NULL);
	sort_strings(matches, count);
	return (matches);
}
