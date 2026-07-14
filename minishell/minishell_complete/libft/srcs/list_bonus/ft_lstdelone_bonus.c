/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstdelone
** ------------
** Frees a SINGLE node. Calls the user-provided `del`
** function on the node's `content` first, then `free`s the
** node itself.
**
** WHY WE NEED A USER-PROVIDED `del` CALLBACK
** The list stores `void *` content — we don't know what
** it actually is. It could be:
**   - a heap-allocated string (needs `free`)
**   - a struct pointing to other heap memory
**     (needs a custom destructor)
**   - a pointer to static memory or a literal
**     (DOES NOT need any free at all)
** Only the caller knows the right cleanup routine. So
** they pass it as a function pointer and we call it.
**
** Examples:
**   `ft_lstdelone(node, free);`         // content was strdup'd
**   `ft_lstdelone(node, free_user);`    // custom struct
**   `ft_lstdelone(node, my_noop);`      // content is a literal
**
** WHAT IT DOES NOT DO
** This function frees ONE node, not the rest of the list.
** It also does NOT update any neighbor's `next` pointer.
** If you call it on a node in the middle of a list, the
** previous node still has a `next` pointer to the freed
** memory — a dangling pointer. The caller is responsible
** for unlinking the node first or for using
** `ft_lstclear` instead (which handles a whole sub-list).
**
** STEP BY STEP
** 1. NULL-guard `lst` and `del`. If either is NULL, do
**    nothing (returning silently is the libft convention).
** 2. `del(lst->content);` runs the user's destructor on
**    the content. If the content was heap-allocated, this
**    frees it.
** 3. `free(lst);` releases the node itself (the `t_list`
**    struct — the malloc done by `ft_lstnew`).
**
** ORDER MATTERS — content first, node second. If we did it
** the other way around, `free(lst)` would invalidate
** `lst->content` and `del` would dereference freed memory
** (use-after-free, undefined behavior).
**
** RETURN VALUE
** None.
*/

#include "libft.h"

void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	if (!lst || !del)
		return ;
	del(lst->content);
	free(lst);
}
