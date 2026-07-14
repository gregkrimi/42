/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstadd_back
** --------------
** Appends `new_node` at the END of the list pointed to by
** `lst`. If the list is empty (i.e. `*lst == NULL`),
** `new_node` becomes the new head.
**
** TWO CASES TO HANDLE
**
** CASE 1 — EMPTY LIST
** `if (!*lst) { *lst = new_node; return; }`
** When the list has no nodes, there's no "end" to walk to.
** The new node simply becomes the head. We need to write
** through `*lst` (hence the `t_list **` parameter — same
** reasoning as `ft_lstadd_front`).
**
** CASE 2 — NON-EMPTY LIST
** `last = ft_lstlast(*lst);` finds the last node.
** `last->next = new_node;` attaches the new one after it.
** Note we don't touch `*lst` in this case — the head of
** the list is unchanged when we add to the back. Only
** the tail's `next` pointer needs updating.
**
** WHY THIS IS O(n) AND `ft_lstadd_front` IS O(1)
** Adding to the front: just rewire the head pointer (one
** pointer assignment). Adding to the back: walk all the
** way to the end first, THEN rewire (n + 1 pointer reads).
** This is the classic linked-list trade-off.
**
** WHY `new_node->next` IS NOT EXPLICITLY SET TO NULL HERE
** Because `ft_lstnew` already sets it to NULL when the
** node was created, and the caller is expected to pass a
** node freshly produced by `ft_lstnew`. If the caller
** passes a pre-built sub-list (with non-NULL `next`),
** we'd attach the whole sub-list at the end, which is
** sometimes useful and intentional.
**
** THE NULL CHECKS
** `if (!lst || !new_node) return;` — same defensive
** pattern as the other list mutators.
**
** RETURN VALUE
** None — modifies the list in place via `*lst`.
*/

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new_node)
{
	t_list	*last;

	if (!lst || !new_node)
		return ;
	if (!*lst)
	{
		*lst = new_node;
		return ;
	}
	last = ft_lstlast(*lst);
	last->next = new_node;
}
