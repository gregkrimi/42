/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstsize
** ----------
** Counts how many nodes are in the list `lst`. Returns 0
** for an empty (NULL) list.
**
** ALGORITHM
** Walk every node, incrementing a counter. Same shape as
** `ft_strlen` but for nodes instead of bytes.
**
**     size = 0;
**     while (lst != NULL) {
**         size++;
**         lst = lst->next;     // advance to the next node
**     }
**
** Like `ft_lstlast`, we reuse the parameter `lst` as our
** walker variable. Reassigning a local copy doesn't affect
** the caller, so this is safe.
**
** WHY NO NULL CHECK ON `lst`
** Because the loop condition `while (lst)` already handles
** NULL correctly: if `lst` starts as NULL, the loop body
** never runs and we return 0. That's the right answer for
** an empty list.
**
** COMPLEXITY
** O(n). Same trade-off as everything else in linked lists:
** if you need this count often, cache it.
**
** RETURN VALUE
** Number of nodes in the list, 0 for empty.
*/

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	int	size;

	size = 0;
	while (lst)
	{
		size++;
		lst = lst->next;
	}
	return (size);
}
