/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft2.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 15:41:02 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 15:49:10 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Applies combined rotations on stacks A and B when both costs move
** in the same direction:
** - If cost_a and cost_b are positive: uses rr (rotate both)
** - If cost_a and cost_b are negative: uses rrr (reverse rotate both)
** Updates *ca and *cb until they no longer share the same sign.
*/
void	ft_do_common_rotations(t_stack **a, t_stack **b, int *ca, int *cb)
{
	while (*ca > 0 && *cb > 0)
	{
		ft_rr(a, b);
		(*ca)--;
		(*cb)--;
	}
	while (*ca < 0 && *cb < 0)
	{
		ft_rrr(a, b);
		(*ca)++;
		(*cb)++;
	}
}

/*
** Finishes remaining rotations needed for stack A only.
** - If *ca > 0: rotates A (ra) *ca times
** - If *ca < 0: reverse rotates A (rra) until *ca becomes 0
*/
void	ft_finish_rot_a(t_stack **a, int *ca)
{
	while (*ca != 0)
	{
		if (*ca > 0)
		{
			ft_ra(a);
			(*ca)--;
		}
		else
		{
			ft_rra(a);
			(*ca)++;
		}
	}
}

/*
** Finishes remaining rotations needed for stack B only.
** - If *cb > 0: rotates B (rb) *cb times
** - If *cb < 0: reverse rotates B (rrb) until *cb becomes 0
*/
void	ft_finish_rot_b(t_stack **b, int *cb)
{
	while (*cb != 0)
	{
		if (*cb > 0)
		{
			ft_rb(b);
			(*cb)--;
		}
		else
		{
			ft_rrb(b);
			(*cb)++;
		}
	}
}

/*
** Executes the optimal move to push one node from A to B.
** - First performs common rotations (rr/rrr) when possible
** - Then completes rotations for A and B separately
** - Finally pushes the top of A to B (pb)
*/
void	ft_execute_move(t_stack **a, t_stack **b, int cost_a, int cost_b)
{
	ft_do_common_rotations(a, b, &cost_a, &cost_b);
	ft_finish_rot_a(a, &cost_a);
	ft_finish_rot_b(b, &cost_b);
	ft_pb(a, b);
}

/*
** Computes the rotation costs for each node in stack A
				to be pushed into stack B.
** cost_a: number of rotations needed to bring the node to the top of A
** cost_b: number of rotations needed to bring its target node to the top of B
**
** Positive cost  -> rotate (ra/rb)
** Negative cost  -> reverse rotate (rra/rrb)
** Costs are computed using node position and median information.
*/
void	ft_set_cost(t_stack **stack_a, t_stack **stack_b)
{
	int		len_a;
	int		len_b;
	t_stack	*a;

	a = *stack_a;
	len_a = ft_len_list(stack_a);
	len_b = ft_len_list(stack_b);
	while (a)
	{
		if ((a)->above_median)
			(a)->cost_a = (a)->pos;
		else
			(a)->cost_a = -(len_a - (a)->pos);
		if ((a)->target_node->above_median)
			(a)->cost_b = (a)->target_node->pos;
		else
			(a)->cost_b = -(len_b - (a)->target_node->pos);
		a = (a)->next;
	}
}
