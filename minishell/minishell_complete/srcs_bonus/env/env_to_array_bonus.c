/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_to_array_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  env_to_array.c — serialize our t_list env back into char **
** ============================================================================
**
**  When the shell forks a child to run an external command, the child
**  calls execve(path, argv, envp) — and execve's envp is the standard
**  POSIX shape: a NULL-terminated array of "KEY=VALUE" strings.
**
**  Our env is a t_list of t_env_entry, so right before each execve we
**  flatten the list into a fresh char ** that execve can consume.
**
**  THREE OUTPUT FORMS PER ENTRY (matches bash)
**    entry->value == NULL          -> "KEY"            (exported, unset)
**    entry->value == ""            -> "KEY="           (exported, empty)
**    entry->value == "/usr/bin"    -> "KEY=/usr/bin"   (normal case)
**
**  MEMORY CONTRACT
**  Caller owns the returned char **. It must be freed with libft's
**  ft_free_split, which frees every string and then the outer pointer
**  in one call.
**
**  Returns NULL on any allocation failure. We clean up partial state
**  before returning NULL so the caller doesn't have to handle the
**  half-built array.
**
**  WHY ft_strjoin_free FOR THE FINAL CONCAT
**  We need "KEY" + "=" + "VALUE" but we can only call ft_strjoin twice.
**  The first call produces a temporary "KEY=" buffer. ft_strjoin_free
**  is the libft helper that joins its first arg with its second AND
**  frees the first — so the temporary doesn't leak across the call.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  env_entry_to_str — produce one execve-style "KEY=VALUE" (or "KEY")
**                     string from a t_env_entry.
**
**    entry  The entry to serialize. NULL or NULL-key returns NULL.
**
**  Returns a freshly allocated string the caller owns, or NULL on
**  alloc failure.
**
**  Step by step:
**    1. Guard: a NULL entry or NULL key has no representation. Return
**       NULL — env_to_array's loop treats that as an error and cleans
**       up the partial array.
**    2. If entry->value is NULL: this is the "exported but unset"
**       case (plain `export FOO`). bash represents it as just "FOO"
**       in the env listing. Return ft_strdup(entry->key).
**    3. Otherwise: build "KEY=VALUE".
**       a. tmp = ft_strjoin(key, "=")            ← allocates "KEY="
**       b. if tmp NULL: alloc failure, return NULL.
**       c. ft_strjoin_free(tmp, value) does:
**             result = ft_strjoin(tmp, value);
**             free(tmp);
**             return result;
**          So we don't have to manually free tmp on either path —
**          that helper takes ownership.
** ----------------------------------------------------------------------------
*/
static char	*env_entry_to_str(t_env_entry *entry)
{
	char	*tmp;

	if (!entry || !entry->key)
		return (NULL);
	if (!entry->value)
		return (ft_strdup(entry->key));
	tmp = ft_strjoin(entry->key, "=");
	if (!tmp)
		return (NULL);
	return (ft_strjoin_free(tmp, entry->value));
}

/*
** ----------------------------------------------------------------------------
**  env_to_array — flatten the env list into an execve-ready char **.
**
**    env  Head of the env list. NULL means "no env" — produces a
**         single-element array { NULL }.
**
**  Returns a NULL-terminated char ** the caller owns, or NULL on
**  alloc failure (in which case any partial array we built has
**  already been freed).
**
**  Algorithm:
**    1. Count entries with ft_lstsize. O(N) walk — acceptable since
**         (a) the env is small (typically <100 entries) and
**         (b) we need the count for the allocation size anyway.
**
**    2. Allocate (count + 1) char * slots via ft_calloc.
**         - ft_calloc zero-fills, so any slot we don't reach by the
**           end of the loop is already NULL — implicit NULL termination.
**         - The +1 is room for that terminator. execve relies on it
**           to know where envp ends.
**         - Return NULL on alloc fail; no cleanup needed (we own no
**           strings yet).
**
**    3. Walk the env list. For each node:
**         - SKIP if value is NULL. This is the "exported but unset"
**           case (`export FOO` with no =). bash keeps it in the shell's
**           export listing but does NOT pass it to external programs
**           via execve. We mirror that: the entry stays in our env
**           list (export prints it), but env_to_array filters it out.
**           Entries with value="" (e.g. `export FOO=`) are NOT skipped
**           — they're exported with an empty value, which bash also
**           does.
**         - Serialize via env_entry_to_str.
**         - If serialization fails (NULL): ft_free_split the partial
**           array (freeing every string we already built plus arr
**           itself), then return NULL.
**         - Otherwise: increment i, advance env.
**
**    4. Return arr. The final slot (arr[count]) was zero-filled by
**       ft_calloc, so it's a NULL terminator without us writing it.
**
**  WHY ft_free_split ON THE FAILURE PATH
**  ft_calloc gave us a zero-filled outer array. Slots 0..i-1 hold
**  valid strings; slots i..count are still NULL. ft_free_split walks
**  the array calling free() on each non-NULL pointer, then frees the
**  outer pointer. NULL slots are skipped — so the half-built state
**  cleans up correctly.
** ----------------------------------------------------------------------------
*/
char	**env_to_array(t_list *env)
{
	char		**arr;
	int			count;
	int			i;
	t_env_entry	*entry;

	count = ft_lstsize(env);
	arr = ft_calloc(count + 1, sizeof(char *));
	if (!arr)
		return (NULL);
	i = 0;
	while (env)
	{
		entry = (t_env_entry *)env->content;
		if (entry && entry->key && entry->value)
		{
			arr[i] = env_entry_to_str(entry);
			if (!arr[i])
				return (ft_free_split(arr), NULL);
			i++;
		}
		env = env->next;
	}
	return (arr);
}
