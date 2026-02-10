/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft7.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 15:59:05 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 16:03:16 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Pushes the top element from the source stack to the destination stack.
** - Removes the first node from *src
** - Inserts it at the front of *dst
**
** Does nothing if src is NULL or empty.
*/
void	ft_push(t_stack **src, t_stack **dst)
{
	t_stack	*temp;

	if (!src || !*src)
		return ;
	temp = *src;
	*src = (*src)->next;
	temp->next = *dst;
	*dst = temp;
}

/*
** Displays the current state of stacks A and B for debugging purposes.
** Prints for each node:
** - its position
** - its value
** - its target position (if any)
** - its median status
** - its movement costs
** - whether it is marked as cheapest
**
** Also prints the minimum value in stack A at the end.
*/
/*void	ft_visualize(t_stack *a, t_stack *b)
{
	t_stack	*begin_a;
	t_stack	*begin_b;

	begin_a = a;
	begin_b = b;
	if (!a && !b)
		return ;
	ft_printf("stack a\nindex number target median\n");
	while (a)
	{
		if (a->target_node)
			ft_printf("[%d] %d ->(%d) |%d| $a = %d $b = %d $$ = %d\n", a->pos,
				a->value, a->target_node->pos, a->above_median, a->cost_a,
				a->cost_b, a->cheapest);
		a = a->next;
	}
	ft_printf("stack b\nindex number target median\n");
	while (b)
	{
		ft_printf("[%d] %d ->(udf) |%d|\n", b->pos, b->value, b->above_median);
		b = b->next;
	}
	a = begin_a;
	b = begin_b;
	if (a)
		ft_printf("min number = %d\n", (ft_find_min_node(a))->value);
	return ;
}*/
/*
** Returns the number of nodes in a stack.
** - Returns 0 if the stack is empty
** - Returns -1 if the head pointer itself is NULL
*/
int	ft_len_list(t_stack **head)
{
	t_stack	*i;
	int		count;

	if (!head)
		return (-1);
	if (!*head)
		return (0);
	i = *head;
	count = 0;
	while (i)
	{
		i = i->next;
		count++;
	}
	return (count);
}

/*
** Adds a new node at the end of a stack.
** If the stack is empty, the new node becomes the head.
*/
void	ft_add_node(t_stack **head, t_stack *new_node)
{
	t_stack	*i;

	if (!head)
		return ;
	if (!*head)
		*head = new_node;
	else
	{
		i = *head;
		while (i->next)
		{
			i = i->next;
		}
		i->next = new_node;
	}
	return ;
}

/*
** Frees all nodes of a stack and sets the head pointer to NULL.
** Safely handles NULL pointers.
*/
void	ft_free(t_stack **head)
{
	t_stack	*tmp;

	if (!head || !*head)
		return ;
	while (*head)
	{
		tmp = (*head)->next;
		free(*head);
		(*head) = tmp;
	}
	*head = NULL;
	return ;
}
