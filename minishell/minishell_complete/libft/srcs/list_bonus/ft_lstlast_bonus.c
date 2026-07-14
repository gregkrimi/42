/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstlast
** ----------
** Returns a pointer to the last node of the list `lst`, or
** NULL if `lst` is NULL.
**
** WALKING A LINKED LIST
** Unlike an array, you can't jump straight to the end of a
** linked list. Each node only knows where the NEXT node is.
** To find the last node, you have to start at the head and
** follow `next` pointers until you find one whose `next`
** is NULL — that node IS the last one.
**
** THE LOOP
**     while (lst->next)
**         lst = lst->next;
** Read it as: "while the current node has a successor,
** move forward to that successor." When the loop ends,
** `lst` points at a node with `next == NULL`, which by
** definition is the last node.
**
** WHY THIS WORKS DESPITE REASSIGNING `lst`
** The parameter `lst` is a LOCAL COPY of the caller's
** pointer. Reassigning it inside the function doesn't
** affect the caller. We're essentially using `lst` as a
** "current node" walker variable. Saves us from declaring
** an extra `t_list *cur = lst;`.
**
** COMPLEXITY
** O(n) — we visit every node. This is the price of linked
** lists: finding the end is slow. If you need to append a
** lot of items, consider keeping a separate "tail pointer"
** in your data structure (we don't, because the libft
** subject doesn't define one).
**
** USED BY
** `ft_lstadd_back` (to find where to attach the new node).
**
** RETURN VALUE
** The last node, or NULL if `lst` is NULL.
*/

#include "libft.h"

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}
