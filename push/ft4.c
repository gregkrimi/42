/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft4.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 15:53:41 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 15:54:23 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Pushes two elements from stack A 
		to stack B to "seed" stack B at the start.
** This is only done when A has more than 3 elements 
		(since 3 will be sorted in A).
*/
void	ft_start_push_to_b(t_stack **stack_a, t_stack **stack_b)
{
	int	len;

	if (!stack_a || !*stack_a)
		return ;
	len = ft_len_list(stack_a);
	if (len > 3)
	{
		ft_pb(stack_a, stack_b);
		ft_pb(stack_a, stack_b);
	}
}

/*
** Validates push_swap input arguments.
** - Checks duplicates
** - Checks that each string is a valid integer representation
** - Checks that the value fits in an int range
**
** On error:
** - prints "Error\n" to stderr
** - frees the split tab only if argc == 2
** - returns -1
**
** Returns 0 if input is valid.
*/
int	ft_check_push_swap(char **malloc_tab, int argc, int p)
{
	int	i;

	i = p;
	if (!malloc_tab || !*malloc_tab)
		return (-1);
	if (ft_check_duplicate(malloc_tab, p) == 1)
	{
		ft_putstr_fd("Error\n", 2);
		if (argc == 2)
			ft_free_tab(malloc_tab);
		return (-1);
	}
	while (malloc_tab[i])
	{
		if ((ft_is_str_digit(malloc_tab[i]) == 0)
			|| (ft_is_valid_int(ft_l_atoi(malloc_tab[i]))) == 0)
		{
			if (argc == 2)
				ft_free_tab(malloc_tab);
			return (ft_putstr_fd("Error\n", 2), -1);
		}
		i++;
	}
	return (0);
}

/*
** Sorts a stack of 2 or 3 elements using only allowed operations.
** - For 2 elements: swaps if needed.
** - For 3 elements: rotates to put the maximum in the right place,
**   then swaps if needed to finish sorting.
*/
void	ft_sort_three(t_stack **head)
{
	t_stack	*max_node;

	if (!head || !*head || !(*head)->next)
		return ;
	if (ft_len_list(head) == 2)
	{
		if ((*head)->value > (*head)->next->value)
			ft_sa(head);
		return ;
	}
	max_node = ft_find_max_node(*head);
	if (*head == max_node)
		ft_ra(head);
	else if ((*head)->next == max_node)
		ft_rra(head);
	if ((*head)->value > (*head)->next->value)
		ft_sa(head);
}

/*
** Reverse rotates stack A and prints the "rra" operation.
*/
void	ft_rra(t_stack **a)
{
	ft_reverse_rotate(a);
	write(1, "rra\n", 4);
}

/*
** Reverse rotates stack B and prints the "rrb" operation.
*/
void	ft_rrb(t_stack **b)
{
	ft_reverse_rotate(b);
	write(1, "rrb\n", 4);
}
