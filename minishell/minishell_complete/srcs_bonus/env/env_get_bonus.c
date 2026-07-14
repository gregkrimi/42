/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_get_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  env_get.c — look up env entries by key
** ============================================================================
**
**  Two functions:
**    env_entry_find  Walk the list, return the t_list node whose entry
**                    matches a given key (or NULL). Exposed because
**                    env_set and env_unset both need to find before
**                    mutating.
**    env_get         Convenience wrapper: same lookup but returns just
**                    the string value (or NULL if no such key).
**
**  WHY ft_strncmp WITH klen+1
**  We compare klen+1 bytes so the terminating '\0' is included in the
**  comparison. Without that, "PATH" would match "PATH_BACKUP". With
**  klen+1, we require the byte after entry->key to be '\0' AND match
**  the corresponding byte of `key` — which is also '\0' if `key` is
**  exactly as long as entry->key. Effectively this is a full-string
**  equality check, but using strncmp keeps us in libft's allowed set.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  env_entry_find — return the t_list node whose entry has the given key.
**
**    env  Head of the env list. NULL-safe.
**    key  String to match against entry->key. NULL is rejected upfront.
**
**  Returns the t_list node containing the matching entry, or NULL if
**  no match. The CALLER must cast node->content to t_env_entry * to
**  access the value.
**
**  Why return the node and not the entry: env_unset needs the t_list
**  node so it can unlink from the list. env_get and env_set just need
**  the entry, but they get there with a single pointer dereference.
**  Returning the node satisfies both call sites with one function.
**
**  Walk strategy: simple iteration. For each node, ft_strlen the entry's
**  key, then ft_strncmp the entry's key against `key` for klen+1 bytes
**  (so the comparison includes the null terminator and is therefore a
**  true equality check). If equal, return the node.
** ----------------------------------------------------------------------------
*/
t_list	*env_entry_find(t_list *env, const char *key)
{
	t_env_entry	*entry;
	size_t		klen;

	if (!key)
		return (NULL);
	while (env)
	{
		entry = (t_env_entry *)env->content;
		klen = ft_strlen(entry->key);
		if (ft_strncmp(entry->key, key, klen + 1) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

/*
** ----------------------------------------------------------------------------
**  env_get — return the value string for a key, or NULL.
**
**    env  Head of the env list.
**    key  String to look up.
**
**  Returns:
**    - The entry's value pointer (NOT a copy — caller must not free it).
**      May be "" (empty string) if the variable was exported as "FOO=".
**    - NULL if the variable doesn't exist at all.
**    - NULL also if the variable exists but has NO value (was exported
**      via plain `export FOO` with no `=`). Internally that's
**      entry->value == NULL.
**
**  Callers like expand_var treat the "no value" case as the empty string
**  — bash expands $UNSET to "" rather than to a placeholder.
** ----------------------------------------------------------------------------
*/
char	*env_get(t_list *env, const char *key)
{
	t_list		*node;
	t_env_entry	*entry;

	node = env_entry_find(env, key);
	if (!node)
		return (NULL);
	entry = (t_env_entry *)node->content;
	return (entry->value);
}
