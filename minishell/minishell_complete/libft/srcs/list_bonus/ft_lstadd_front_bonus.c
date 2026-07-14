/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstadd_front
** ---------------
** Inserts `new_node` at the FRONT of the list pointed to by
** `lst`. After this call, `*lst` points at `new_node`, and
** `new_node->next` points at whatever was the head before.
**
** WHY THE PARAMETER IS `t_list **lst` (POINTER TO POINTER)
** The caller is going to pass us their list-head variable,
** typically a `t_list *list = NULL;`. We need to MODIFY
** that variable — to make it point at the new front node.
** If we took a `t_list *` (single pointer), we'd only get
** a copy of the value; modifying it wouldn't affect the
** caller's variable. Taking the ADDRESS of their variable
** (a `t_list **`) lets us write through the pointer and
** change what the caller sees.
**
** Calling pattern:
**     t_list *my_list = NULL;
**     ft_lstadd_front(&my_list, ft_lstnew("hello"));
**     // my_list now points at the new node.
**
** STEP-BY-STEP DIAGRAM
** Before: `*lst` → [A] → [B] → NULL
**           and we have a fresh `new_node` → [N] → NULL
**
** Step 1: `new_node->next = *lst;`
**         [N] → [A] → [B] → NULL
**         (new_node is now linked TO the old head.)
**
** Step 2: `*lst = new_node;`
**         lst now points at [N], so the caller sees:
**         *lst → [N] → [A] → [B] → NULL
**
** Two pointer assignments and we've added an element to
** the front. This is O(1) — constant time, no matter how
** long the list is. That's the whole pitch of linked lists.
**
** THE NULL CHECK
** `if (!lst || !new_node) return;` — defensive. If `lst`
** is NULL, we have nothing to modify; if `new_node` is
** NULL, we'd be making the head of the list NULL, which
** would lose every existing node.
**
** RETURN VALUE
** None — modifies `*lst` in place.
*/

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new_node)
{
	if (!lst || !new_node)
		return ;
	new_node->next = *lst;
	*lst = new_node;
}
