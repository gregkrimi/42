/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft5.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 15:55:10 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 15:55:33 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Reverse rotates both stacks and prints the "rrr" operation.
*/
void	ft_rrr(t_stack **a, t_stack **b)
{
	ft_reverse_rotate(a);
	ft_reverse_rotate(b);
	write(1, "rrr\n", 4);
}

/*
** Reverse rotates a stack:
** the last element becomes the first.
**
** Example:
** [1] -> [2] -> [3] -> NULL
** becomes
** [3] -> [1] -> [2] -> NULL
*/
void	ft_reverse_rotate(t_stack **head)
{
	t_stack	*last;
	t_stack	*alast;
	t_stack	*first;

	if (!head || !*head || !(*head)->next)
		return ;
	last = *head;
	first = *head;
	while (last->next)
	{
		alast = last;
		last = last->next;
	}
	*head = last;
	(*head)->next = first;
	alast->next = NULL;
}

/*
** Rotates a stack:
** the first element becomes the last.
**
** Example:
** [1] -> [2] -> [3] -> NULL
** becomes
** [2] -> [3] -> [1] -> NULL
*/
void	ft_rotate(t_stack **head)
{
	t_stack	*first;
	t_stack	*last;

	if (!head || !*head || !(*head)->next)
		return ;
	first = *head;
	last = *head;
	while (last->next)
		last = last->next;
	*head = first->next;
	last->next = first;
	first->next = NULL;
}

/*
** Rotates stack A and prints the "ra" operation.
*/
void	ft_ra(t_stack **a)
{
	ft_rotate(a);
	write(1, "ra\n", 3);
}

/*
** Rotates stack B and prints the "rb" operation.
*/
void	ft_rb(t_stack **b)
{
	ft_rotate(b);
	write(1, "rb\n", 3);
}
