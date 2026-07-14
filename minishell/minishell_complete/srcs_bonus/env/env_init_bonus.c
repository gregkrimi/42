/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_init_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  env_init.c — build / tear down the environment table
** ============================================================================
**
**  The shell stores the environment as a `t_list *` (libft singly-linked
**  list). Each node's content is a t_env_entry { char *key; char *value; }.
**
**  Why a list and not an array:
**    - bash semantics let `export FOO` and `unset FOO` add/remove entries
**      on the fly. Lists handle that in O(N) without realloc.
**    - The subject's allowed functions include malloc/free but NOT
**      realloc. Growing an array would require copy-into-larger-array,
**      which is ugly.
**    - libft already gives us ft_lstnew / ft_lstadd_back / ft_lstclear,
**      so reuse is free.
**
**  WHEN A KEY HAS NO VALUE
**  Bash distinguishes "FOO is exported but unset" (no = in `export FOO`)
**  from "FOO is exported with empty value" (export FOO=""). We mirror
**  that with entry->value == NULL for the former. env_to_array skips
**  NULL-value entries when building the envp for execve, matching bash.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  env_entry_new — parse one "KEY=VALUE" string into a t_env_entry.
**
**    str  A pointer into envp[], like "PATH=/usr/bin:/bin" or "FOO=".
**         Not modified. The function copies what it needs.
**
**  Returns a freshly allocated, ft_calloc'd t_env_entry, or NULL on
**  alloc failure (in which case any partially-set fields are freed).
**
**  Cases:
**    1. str contains '=':
**         key = substring before '='   (ft_substr length = eq - str)
**         value = ft_strdup of bytes after '='
**       Even "FOO=" produces value = "" (empty but non-NULL string).
**    2. str has no '=':
**         key = ft_strdup(str)
**         value = NULL  (no equals sign means "exported but unset")
**
**  Failure handling: if any of the substr/strdup calls returns NULL we
**  tear the partial entry down with env_entry_del. ft_calloc gave us
**  zero-initialised key/value pointers, so env_entry_del's free() calls
**  are safe even on the failure path.
** ----------------------------------------------------------------------------
*/
static t_env_entry	*env_entry_new(const char *str)
{
	t_env_entry	*entry;
	const char	*eq;

	entry = ft_calloc(1, sizeof(t_env_entry));
	if (!entry)
		return (NULL);
	eq = ft_strchr(str, '=');
	if (eq)
	{
		entry->key = ft_substr(str, 0, eq - str);
		entry->value = ft_strdup(eq + 1);
	}
	else
		entry->key = ft_strdup(str);
	if (!entry->key || (eq && !entry->value))
	{
		env_entry_del(entry);
		return (NULL);
	}
	return (entry);
}

/*
** ----------------------------------------------------------------------------
**  env_entry_del — free one entry's key, value, and the entry struct.
**
**    content  Type-erased pointer (void *), because libft's ft_lstclear
**             and ft_lstdelone take this signature for their `del`
**             callback. We cast back to t_env_entry *.
**
**  NULL-safe at every level: a NULL content is a no-op; free(NULL) is
**  defined to do nothing. After this returns the pointer is gone — the
**  caller must not use it.
** ----------------------------------------------------------------------------
*/
void	env_entry_del(void *content)
{
	t_env_entry	*entry;

	entry = (t_env_entry *)content;
	if (!entry)
		return ;
	free(entry->key);
	free(entry->value);
	free(entry);
}

/*
** ----------------------------------------------------------------------------
**  env_init — turn envp[] into a t_list * environment.
**
**    envp  Third argv of main(), a NULL-terminated array of "KEY=VALUE"
**          strings. May be NULL on some weirdly-exec'd children — we
**          handle that by short-circuiting the loop.
**
**  Returns the head of the new list, or NULL on any allocation failure
**  (in which case any partially built list is freed before returning).
**
**  Walk envp[] index by index, build a t_env_entry from each string,
**  wrap it in a t_list node, append to the tail. ft_lstadd_back is O(N)
**  per call so this loop is O(N²) for N entries — fine for the few
**  dozen entries a real envp has.
**
**  Error handling: if env_entry_new returns NULL we free the partial
**  entry (the `entry` argument is NULL but env_entry_del handles that)
**  and clear the list-so-far. If ft_lstnew fails we still own the
**  entry and must clean it up before bailing.
** ----------------------------------------------------------------------------
*/
t_list	*env_init(char **envp)
{
	t_list		*list;
	t_list		*node;
	t_env_entry	*entry;
	int			i;

	list = NULL;
	i = 0;
	while (envp && envp[i])
	{
		entry = env_entry_new(envp[i]);
		if (entry)
			node = ft_lstnew(entry);
		if (!entry || !node)
		{
			env_entry_del(entry);
			env_free(&list);
			return (NULL);
		}
		ft_lstadd_back(&list, node);
		i++;
	}
	return (list);
}

/*
** ----------------------------------------------------------------------------
**  env_free — destroy the whole env list, including every entry.
**
**    env  Pointer to the head pointer (t_list **). Set to NULL afterwards
**         by ft_lstclear so the caller's variable is safely nullified.
**
**  Just delegates to libft's ft_lstclear, passing env_entry_del as the
**  per-node destructor. Wrapping it here gives every caller a single
**  short name to call.
** ----------------------------------------------------------------------------
*/
void	env_free(t_list **env)
{
	ft_lstclear(env, env_entry_del);
}
