/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:40:59 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 16:41:00 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "ft_printf/ft_printf.h"
# include "ft_printf/libft/libft.h"
# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack
{
	int				value;
	int				pos;
	struct s_stack	*target_node;
	int				cost_a;
	int				cost_b;
	int				cheapest;
	int				above_median;
	struct s_stack	*next;
	struct s_stack	*prev;
}					t_stack;

void				ft_push(t_stack **src, t_stack **dst);
void				ft_pa(t_stack **src, t_stack **dst);
void				ft_visualize(t_stack *a, t_stack *b);
int					ft_len_list(t_stack **head);
void				ft_add_node(t_stack **head, t_stack *new_node);
void				ft_free(t_stack **head);
t_stack				*ft_create_node(int content, t_stack **head);
void				ft_push_swap(int argc, char **argv);
void				ft_sa(t_stack **src);
void				ft_sb(t_stack **src);
void				ft_rr(t_stack **head, t_stack **head_b);
void				ft_rb(t_stack **head);
void				ft_ra(t_stack **head);
void				ft_rotate(t_stack **head);
void				ft_reverse_rotate(t_stack **head);
void				ft_rrr(t_stack **a, t_stack **b);
void				ft_rrb(t_stack **b);
void				ft_rra(t_stack **a);
void				ft_sort_list(t_stack **head, int count);
int					ft_check_push_swap(char **malloc_tab, int argc, int p);
void				ft_pa(t_stack **src, t_stack **dst);
void				ft_pb(t_stack **src, t_stack **dst);
void				ft_set_current_pos(t_stack *stack);
void				ft_sort_three(t_stack **head);
void				ft_set_target_b(t_stack *a, t_stack *b);
t_stack				*ft_find_max_node(t_stack *stack);
t_stack				*ft_find_min_node(t_stack *stack);
void				ft_start_push_to_b(t_stack **stack_a, t_stack **stack_b);
void				ft_set_cost(t_stack **a, t_stack **b);
void				ft_execute_move(t_stack **a, t_stack **b, int cost_a,
						int cost_b);
void				ft_set_cheapest(t_stack *stack_a);
void				ft_prepare_moves_a_to_b(t_stack *a, t_stack *b);
void				ft_set_target_a(t_stack *a, t_stack *b);
void				ft_free_stack(t_stack **stack);
int					ft_prepare_args(int argc, char **argv, int *count,
						char ***malloc_tab);
int					ft_abs(int n);
void				ft_do_common_rotations(t_stack **a, t_stack **b, int *ca,
						int *cb);
void				ft_finish_rot_a(t_stack **a, int *ca);
void				ft_finish_rot_b(t_stack **b, int *cb);
void				ft_execute_move(t_stack **a, t_stack **b, int cost_a,
						int cost_b);
void				ft_set_cost(t_stack **stack_a, t_stack **stack_b);
void				ft_put_min_nbr_on_top(t_stack **a);
void				ft_rra(t_stack **a);
void				ft_rrb(t_stack **b);
void				ft_rrr(t_stack **a, t_stack **b);
void				ft_reverse_rotate(t_stack **head);
void				ft_rotate(t_stack **head);
void				ft_ra(t_stack **a);
void				ft_rb(t_stack **b);
void				ft_rr(t_stack **a, t_stack **b);
void				ft_sb(t_stack **src);
void				ft_sa(t_stack **src);
void				ft_push(t_stack **src, t_stack **dst);
void				ft_visualize(t_stack *a, t_stack *b);
int					ft_len_list(t_stack **head);
void				ft_add_node(t_stack **head, t_stack *new_node);
void				ft_free(t_stack **head);
t_stack				*ft_create_node(int content, t_stack **head);
void				ft_cleanup_args(int argc, char **tab);
void				ft_build_stack(t_stack **a, int argc, char **argv);
void				ft_smart_push_until_three(t_stack **a, t_stack **b);
void				ft_push_back_to_a(t_stack **a, t_stack **b);
int					ft_is_sorted(t_stack *stack);
#endif
