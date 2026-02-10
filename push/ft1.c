/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft1.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 15:38:44 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 15:40:42 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Frees all nodes of a stack and sets the stack pointer to NULL.
** Safely handles NULL pointers.
*/
void	ft_free_stack(t_stack **stack)
{
	t_stack	*tmp;
	t_stack	*current;

	if (!stack || !*stack)
		return ;
	current = *stack;
	while (current)
	{
		tmp = current->next;
		free(current);
		current = tmp;
	}
	*stack = NULL;
}

/*
** For each node in stack B, finds the target node in stack A.
** The target is the smallest value in A that is greater than the value in B.
** If no such value exists, the minimum node in A is chosen as the target.
*/
void	ft_set_target_a(t_stack *a, t_stack *b)
{
	t_stack	*target_n;
	t_stack	*curr_a;
	long	best_match;

	while (b)
	{
		best_match = 2147483648LL;
		curr_a = a;
		while (curr_a)
		{
			if (curr_a->value > b->value && curr_a->value < best_match)
			{
				best_match = curr_a->value;
				target_n = curr_a;
			}
			curr_a = curr_a->next;
		}
		if (best_match == 2147483648LL)
			b->target_node = ft_find_min_node(a);
		else
			b->target_node = target_n;
		b = b->next;
	}
}

/*
** Prepares all movement data needed to push nodes from stack A to stack B.
** - Updates current positions of nodes in both stacks
** - Computes target nodes in stack B
** - Calculates movement costs
** - Marks the cheapest node in stack A
*/
void	ft_prepare_moves_a_to_b(t_stack *a, t_stack *b)
{
	ft_set_current_pos(a);
	ft_set_current_pos(b);
	ft_set_target_b(a, b);
	ft_set_cost(&a, &b);
	ft_set_cheapest(a);
}

/*
** Returns the absolute value of an integer.
*/
int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

/*
** Marks the node in stack A with the lowest total move cost as the cheapest.
** The total cost is computed as |cost_a| + |cost_b|.
** All other nodes are unmarked.
*/
void	ft_set_cheapest(t_stack *stack_a)
{
	long	best_value;
	t_stack	*best_node;

	if (!stack_a)
		return ;
	best_value = 2147483647;
	best_node = NULL;
	while (stack_a)
	{
		stack_a->cheapest = 0;
		if ((ft_abs(stack_a->cost_a) + ft_abs(stack_a->cost_b)) < best_value)
		{
			best_value = ft_abs(stack_a->cost_a) + ft_abs(stack_a->cost_b);
			best_node = stack_a;
		}
		stack_a = stack_a->next;
	}
	if (best_node)
		best_node->cheapest = 1;
}
