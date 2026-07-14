/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_set_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  env_set.c — insert or update an env entry
** ============================================================================
**
**  Used by builtin_export (and indirectly by cd/exit setting $PWD,
**  $OLDPWD, etc.). Behaviour matches bash's `KEY=VALUE` semantics:
**
**    If the key already exists: replace the value (free the old one).
**    Otherwise: append a new entry at the tail of the list.
**
**  WHY VALUE IS DUP'D UPFRONT
**  We allocate the new value string BEFORE doing any list manipulation.
**  This way, if the strdup fails, we haven't modified the env at all.
**  Caller-friendly: env_set is atomic — either it succeeds and the new
**  state is visible, or it fails and the old state is intact.
**
**  NULL VALUE = "EXPORTED BUT UNSET"
**  Calling env_set(env, "FOO", NULL) creates/updates the entry with
**  value == NULL. This is the bash "exported but no value" state,
**  produced by plain `export FOO`. env_to_array then skips it when
**  building envp for execve (the entry is "exported" from the shell's
**  point of view but has nothing to pass to children).
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  env_set_new — append a brand-new entry to the env list.
**
**    env    Pointer to the head pointer (t_list **). Tail-append happens
**           via libft's ft_lstadd_back.
**    key    The key string (we make our own duplicate via ft_strdup).
**    value  ALREADY-DUP'D value pointer. We take ownership: on success
**           it becomes entry->value; on failure we free it ourselves.
**
**  Returns 0 on success, -1 on alloc failure.
**
**  The trick with `value` ownership is what lets env_set be atomic:
**  the caller duplicates first, hands the pointer here, and we either
**  take it (success path) or destroy it cleanly (failure path).
**
**  Allocation order:
**    1. ft_calloc the entry struct. Failure → free the value we were
**       handed (caller already gave up ownership) and return -1.
**    2. ft_strdup the key into entry->key.
**    3. If key dup succeeded, ft_lstnew wraps the entry in a list node.
**    4. If EITHER step failed: env_entry_del cleans up partial state
**       (the entry's key if present, its value (which is the one the
**       caller dup'd and handed us), and the entry struct itself).
** ----------------------------------------------------------------------------
*/
static int	env_set_new(t_list **env, const char *key, char *value)
{
	t_env_entry	*entry;
	t_list		*node;

	entry = ft_calloc(1, sizeof(t_env_entry));
	if (!entry)
	{
		free(value);
		return (-1);
	}
	entry->key = ft_strdup(key);
	entry->value = value;
	node = NULL;
	if (entry->key)
		node = ft_lstnew(entry);
	if (!entry->key || !node)
	{
		env_entry_del(entry);
		return (-1);
	}
	ft_lstadd_back(env, node);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  env_set — public insert-or-update.
**
**    env    Pointer to the head pointer.
**    key    Key to set. Must be non-NULL (returns -1 otherwise).
**    value  Value to set. Can be NULL (= "exported but unset" form).
**
**  Returns 0 on success, -1 on bad args or alloc failure.
**
**  Flow:
**    1. Validate args. NULL env or NULL key is a programmer error;
**       return -1 immediately.
**    2. Duplicate `value` into `new_value` if non-NULL. If the dup
**       fails return -1 — no env state changed.
**    3. Find an existing entry for `key` via env_entry_find.
**         IF FOUND:
**           - free old value (NULL-safe)
**           - install new_value (which might also be NULL)
**           - done, return 0
**         IF NOT FOUND:
**           - delegate to env_set_new to allocate, populate, and
**             append a fresh entry. env_set_new takes ownership of
**             new_value either way.
**
**  Notice the value-ownership story: by the time we call env_set_new
**  we've already dup'd the caller's value into new_value. env_set_new
**  is then responsible for the dup'd buffer's fate (success: lives in
**  the new entry; failure: freed). Either path leaves no leak.
** ----------------------------------------------------------------------------
*/
int	env_set(t_list **env, const char *key, const char *value)
{
	t_list		*node;
	t_env_entry	*entry;
	char		*new_value;

	if (!env || !key)
		return (-1);
	new_value = NULL;
	if (value)
	{
		new_value = ft_strdup(value);
		if (!new_value)
			return (-1);
	}
	node = env_entry_find(*env, key);
	if (node)
	{
		entry = (t_env_entry *)node->content;
		free(entry->value);
		entry->value = new_value;
		return (0);
	}
	return (env_set_new(env, key, new_value));
}
