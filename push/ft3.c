/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft3.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 15:50:26 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 15:51:41 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Rotates stack A until the smallest value is on top (position 0).
** Chooses ra or rra depending on whether the minimum node is above the median.
** Updates node positions after each rotation.
*/
void	ft_put_min_nbr_on_top(t_stack **a)
{
	t_stack	*min_node;

	if (!a || !*a)
		return ;
	ft_set_current_pos(*a);
	min_node = ft_find_min_node(*a);
	while (min_node->pos != 0)
	{
		if (min_node->above_median == 0)
		{
			ft_rra(a);
			ft_set_current_pos(*a);
		}
		else if (min_node->above_median == 1)
		{
			ft_ra(a);
			ft_set_current_pos(*a);
		}
	}
	ft_set_current_pos(*a);
}

/*
** Returns the node with the minimum value in the given stack.
** If the stack is empty, returns NULL.
*/
t_stack	*ft_find_min_node(t_stack *stack)
{
	long	min;
	t_stack	*min_node;

	if (!stack)
		return (NULL);
	min = 2147483648LL;
	min_node = NULL;
	while (stack)
	{
		if (stack->value < min)
		{
			min = stack->value;
			min_node = stack;
		}
		stack = stack->next;
	}
	return (min_node);
}

/*
** Returns the node with the maximum value in the given stack.
** If the stack is empty, returns NULL.
*/
t_stack	*ft_find_max_node(t_stack *stack)
{
	long	max;
	t_stack	*max_node;

	if (!stack)
		return (NULL);
	max = -2147483649LL;
	max_node = NULL;
	while (stack)
	{
		if (stack->value > max)
		{
			max = stack->value;
			max_node = stack;
		}
		stack = stack->next;
	}
	return (max_node);
}

/*
** For each node in stack A, sets its target node in stack B.
** The target is the greatest value in B that is smaller than A's value
** (i.e. the closest lower value).
**
** If no lower value exists in B, the maximum node in B is chosen.
** This helps place nodes in B in a way that keeps B ordered.
*/
void	ft_set_target_b(t_stack *a, t_stack *b)
{
	t_stack	*current_b;
	t_stack	*target_node;
	long	best_match_idx;

	while (a)
	{
		best_match_idx = -2147483649LL;
		current_b = b;
		while (current_b)
		{
			if (current_b->value < a->value
				&& current_b->value > best_match_idx)
			{
				best_match_idx = current_b->value;
				target_node = current_b;
			}
			current_b = current_b->next;
		}
		if (best_match_idx == -2147483649LL)
			a->target_node = ft_find_max_node(b);
		else
			a->target_node = target_node;
		a = a->next;
	}
}

/*
** Updates each node's position (pos) and above_median flag in a stack.
** - pos is the index from the top of the stack (0..len-1)
** - above_median is true (1) if pos is in the first half of the stack,
**   otherwise false (0).
**
** This data is used to decide whether ra/rb or rra/rrb is cheaper.
*/
void	ft_set_current_pos(t_stack *stack)
{
	int	i;
	int	median;

	if (!stack)
		return ;
	i = 0;
	median = ft_len_list(&stack) / 2;
	while (stack)
	{
		stack->pos = i;
		if (i <= median)
			stack->above_median = 1;
		else
			stack->above_median = 0;
		stack = stack->next;
		i++;
	}
}

/*
** Returns 1 if the stack is strictly sorted in ascending order,
** otherwise returns 0.
*/
int	ft_is_sorted(t_stack *stack)
{
	if (!stack)
		return (1);
	while (stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}
