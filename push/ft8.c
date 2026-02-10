/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft8.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:03:45 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 16:07:54 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Creates a new stack node with the given value.
** Allocates memory and initializes the node fields.
**
** If allocation fails, frees the current stack and returns NULL.
*/
t_stack	*ft_create_node(int content, t_stack **head)
{
	t_stack	*new_node;

	if (!head)
		return (NULL);
	new_node = malloc(sizeof(t_stack));
	if (!new_node)
		return (ft_free(head), NULL);
	new_node->value = content;
	new_node->next = NULL;
	return (new_node);
}

/*
** Frees the argument array only when it was created by ft_split
** (i.e. when argc == 2).
*/
void	ft_cleanup_args(int argc, char **tab)
{
	if (argc == 2)
		ft_free_tab(tab);
}

/*
** Builds stack A from the given argument array.
** Converts each argument to an integer and appends it as a new node.
**
** The resulting stack preserves the order of the input arguments.
*/
void	ft_build_stack(t_stack **a, int argc, char **argv)
{
	t_stack	*new_node;
	int		i;

	i = 0;
	*a = NULL;
	while (i < argc)
	{
		new_node = ft_create_node(ft_l_atoi(argv[i]), a);
		ft_add_node(a, new_node);
		i++;
	}
}

/*
** Pushes elements from stack A to stack B until only 3 elements remain in A.
** At each step:
** - Computes movement costs and target nodes
** - Finds the cheapest node to move
** - Executes the optimal move to push it into B
**
** This is the main reduction phase of the push_swap algorithm.
*/
void	ft_smart_push_until_three(t_stack **a, t_stack **b)
{
	t_stack	*tmp;

	ft_start_push_to_b(a, b);
	ft_prepare_moves_a_to_b(*a, *b);
	while (ft_len_list(a) > 3)
	{
		ft_prepare_moves_a_to_b(*a, *b);
		tmp = *a;
		while (tmp)
		{
			if (tmp->cheapest)
			{
				ft_execute_move(a, b, tmp->cost_a, tmp->cost_b);
				break ;
			}
			tmp = tmp->next;
		}
	}
}

/*
** Pushes all elements from stack B back into stack A in sorted order.
** For each node in B:
** - Updates current positions
** - Computes the target position in A
** - Rotates A to align with the target node
** - Pushes the node from B to A
**
** This finalizes the sorting after stack A has been reduced to 3 elements.
*/
void	ft_push_back_to_a(t_stack **a, t_stack **b)
{
	t_stack	*target;

	while (*b)
	{
		ft_set_current_pos(*a);
		ft_set_current_pos(*b);
		ft_set_target_a(*a, *b);
		target = (*b)->target_node;
		while (*a != target)
		{
			if (target->above_median)
				ft_ra(a);
			else
				ft_rra(a);
		}
		ft_pa(a, b);
	}
}
