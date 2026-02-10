/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft6.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 15:56:19 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 15:56:20 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Rotates both stacks and prints the "rr" operation.
*/
void	ft_rr(t_stack **a, t_stack **b)
{
	ft_rotate(a);
	ft_rotate(b);
	write(1, "rr\n", 3);
}

/*
** Swaps the first two elements of stack B and prints "sb".
*/
void	ft_sb(t_stack **src)
{
	t_stack	*second;

	if (!src || !*src || !(*src)->next)
		return ;
	second = (*src)->next;
	(*src)->next = second->next;
	second->next = *src;
	*src = second;
	write(1, "sb\n", 3);
}

/*
** Swaps the first two elements of stack A and prints "sa".
*/
void	ft_sa(t_stack **src)
{
	t_stack	*second;

	if (!src || !*src || !(*src)->next)
		return ;
	second = (*src)->next;
	(*src)->next = second->next;
	second->next = *src;
	*src = second;
	write(1, "sa\n", 3);
}

/*
** Pushes the top element from stack B to stack A and prints "pa".
*/
void	ft_pa(t_stack **src, t_stack **dst)
{
	ft_push(dst, src);
	write(1, "pa\n", 3);
}

/*
** Pushes the top element from stack A to stack B and prints "pb".
*/
void	ft_pb(t_stack **src, t_stack **dst)
{
	ft_push(src, dst);
	write(1, "pb\n", 3);
}
