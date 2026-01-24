#include "push_swap.h"

void ft_rr(t_stack **a, t_stack **b)
{
	ft_rotate(a);
	ft_rotate(b);
	write(1, "rr\n", 3);
}

void ft_sb(t_stack **src)
{
	t_stack *second;

	if (!src || !*src || !(*src)->next)
		return;
	second = (*src)->next;
	(*src)->next = second->next;
	second->next = *src;
	*src = second;
	write(1, "sb\n", 3);
}

void ft_sa(t_stack **src)
{
	t_stack *second;

	if (!src || !*src || !(*src)->next)
		return;
	second = (*src)->next;
	(*src)->next = second->next;
	second->next = *src;
	*src = second;
	write(1, "sa\n", 3);
}

void ft_pa(t_stack **src, t_stack **dst)
{
	ft_push(dst, src);
	write(1, "pa\n", 3);
}
void ft_pb(t_stack **src, t_stack **dst)
{
	ft_push(src, dst);
	write(1, "pb\n", 3);
}