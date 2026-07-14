/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstclear
** -----------
** Frees an ENTIRE list. Walks every node from `*lst` to the
** end, calling `del` on each content and freeing each node.
** Sets `*lst` to NULL when finished, so the caller's head
** pointer reflects the now-empty list.
**
** This is THE list destructor. Pair it with `ft_lstnew` /
** `ft_lstadd_*` the way you'd pair `free` with `malloc`.
**
** WHY THE LITTLE `next` DANCE INSIDE THE LOOP
**     while (*lst) {
**         next = (*lst)->next;        // remember next BEFORE freeing
**         ft_lstdelone(*lst, del);    // free current
**         *lst = next;                // advance head
**     }
**
** This is the classic "save the pointer to the next node
** before destroying the current node" pattern. After
** `ft_lstdelone(*lst, del)` returns, the memory at `*lst`
** has been freed — so `(*lst)->next` would be reading
** freed memory (use-after-free, undefined behavior).
**
** Saving `next` BEFORE freeing the current node sidesteps
** that: we hold our own copy of the next-pointer in a local
** variable, then we free, then we follow the saved pointer
** to continue.
**
** WHY `*lst = NULL` IS IMPLICIT
** The loop condition `while (*lst)` exits when `*lst` is
** NULL. The last iteration does `*lst = next;` where
** `next` was the (NULL) `next` field of the last node.
** So `*lst` ends up NULL automatically. The caller's head
** pointer is now NULL, signaling an empty list.
**
** WHY WE TAKE `t_list **lst` (DOUBLE POINTER)
** Same reason as `ft_lstadd_front`/`add_back`: we want to
** modify the caller's head variable. Single pointer
** wouldn't propagate the "now empty" state back.
**
** Calling pattern:
**     ft_lstclear(&my_list, free);
**     // my_list is now NULL.
**
** RETURN VALUE
** None.
*/

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*next;

	if (!lst || !del)
		return ;
	while (*lst)
	{
		next = (*lst)->next;
		ft_lstdelone(*lst, del);
		*lst = next;
	}
}
