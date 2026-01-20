#ifndef PUSH_SWAP_H
#	define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "ft_printf/libft/libft.h"
# include "ft_printf/ft_printf.h"

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
	struct s_stack	*prev;
}	t_stack;

void	ft_push(t_stack **src, t_stack **dst);
void	ft_pa(t_stack **src, t_stack **dst);
void	ft_visualize(t_stack *a, t_stack *b);
int	ft_len_list(t_stack **head);
void	ft_add_node(t_stack **head, t_stack *new_node);
void	ft_free(t_stack **head);
t_stack	*ft_create_node(int	content, t_stack **head);
void ft_push_swap(int argc, char **argv);
void	ft_sa(t_stack **src);
void	ft_sb(t_stack **src);
void	ft_rr(t_stack **head, t_stack **head_b);
void	ft_rb(t_stack **head);
void	ft_ra(t_stack **head);
void	ft_rotate(t_stack **head);
void 	ft_reverse_rotate(t_stack **head);
void	ft_rrr(t_stack **a, t_stack **b);
void	ft_rrb(t_stack **b);
void	ft_rra(t_stack **a);
void	ft_sort_list(t_stack **head, int count);
int ft_check_push_swap(char **malloc_tab, int argc, int p);
#endif