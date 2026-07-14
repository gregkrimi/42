/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_unset_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  env_unset.c — remove an env entry by key
** ============================================================================
**
**  Used by builtin_unset. Bash's `unset FOO` removes FOO from the
**  environment entirely (next env_get would return NULL, not "").
**
**  WHY MAINTAIN A `prev` POINTER DURING THE WALK
**  Singly-linked list unlinking needs to rewrite the predecessor's
**  `next` pointer, but a t_list node doesn't carry a back-pointer.
**  We track `prev` ourselves as we walk: when we find the matching
**  node, prev is exactly the node whose `next` needs updating.
**
**  TWO UNLINK CASES
**    1. prev != NULL → match is somewhere in the middle/end of the list.
**       Just splice prev->next over the node.
**    2. prev == NULL → match is the FIRST node. We have to update the
**       caller's head pointer (`*env`), which is why env_unset takes
**       t_list ** rather than t_list *.
**
**  Both cases hand the unlinked node to libft's ft_lstdelone, which
**  applies env_entry_del to the content and frees the node struct.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  env_unset_node — unlink and free one matched node.
**
**    env   Pointer to head pointer (so we can update *env if needed).
**    prev  The predecessor in the list, or NULL if `node` is the head.
**    node  The node to remove. Must be a node currently in *env's list.
**
**  Algorithm:
**    1. If prev != NULL: prev->next = node->next   (skip-over).
**    2. Else:            *env       = node->next   (new head).
**    3. ft_lstdelone(node, env_entry_del) destroys the node properly.
**
**  After this, `node` is invalid. Callers must not touch it.
** ----------------------------------------------------------------------------
*/
static void	env_unset_node(t_list **env, t_list *prev, t_list *node)
{
	if (prev)
		prev->next = node->next;
	else
		*env = node->next;
	ft_lstdelone(node, env_entry_del);
}

/*
** ----------------------------------------------------------------------------
**  env_unset — find a key, unlink and destroy its node.
**
**    env  Pointer to head pointer of the env list. Required non-NULL.
**    key  String key to find. Required non-NULL.
**
**  Returns 0 if a matching entry was removed, -1 if no match was found
**  (or args were invalid).
**
**  Even though the listed "no match" return is -1, the BUILTIN_UNSET
**  doesn't propagate it — bash's `unset` returns 0 for non-existent
**  variables. Our return is just informational here.
**
**  Walk strategy:
**    - Start with node = *env, prev = NULL.
**    - For each node, compare entry->key against `key` using strncmp
**      with klen+1 bytes (so the null terminator is part of the
**      comparison — see env_get.c for the same trick explained).
**    - On match: call env_unset_node and return 0.
**    - On no match: advance both prev and node (prev becomes the node
**      we just looked at, node becomes its successor).
**    - Reach end-of-list: return -1.
** ----------------------------------------------------------------------------
*/
int	env_unset(t_list **env, const char *key)
{
	t_list		*node;
	t_list		*prev;
	t_env_entry	*entry;
	size_t		klen;

	if (!env || !key)
		return (-1);
	node = *env;
	prev = NULL;
	while (node)
	{
		entry = (t_env_entry *)node->content;
		klen = ft_strlen(entry->key);
		if (ft_strncmp(entry->key, key, klen + 1) == 0)
		{
			env_unset_node(env, prev, node);
			return (0);
		}
		prev = node;
		node = node->next;
	}
	return (-1);
}
