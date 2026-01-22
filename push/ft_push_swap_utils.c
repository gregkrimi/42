#include "push_swap.h"
#include "stdio.h"


void ft_set_cost(t_stack **stack_a, t_stack **stack_b)
{
    int len_a;
    int len_b;
	t_stack *b;
	t_stack *a;

	a = *stack_a;
	b = *stack_b;
	len_a = ft_len_list(stack_a);
	len_b = ft_len_list(stack_b);
    while (a)
    {
        // Coût pour amener l'élément de A en haut
        if ((a)->above_median)
            (a)->cost_a = (a)->pos;
        else
            (a)->cost_a = -(len_a - (a)->pos);

        // Coût pour amener sa cible de B en haut
        // On utilise la position de sa cible (target_pos)
        if ((a)->target_node->above_median)
            (a)->cost_b = (a)->target_node->pos;
        else
            (a)->cost_b = -(len_b - (a)->target_node->pos);
        a = (a)->next;
    }

}
void	ft_put_nbr_on_top(t_stack **a , t_stack **b)
{
	t_stack *begin_a;
	t_stack	*min_node;
	if (!a || !*a)
		return;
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
	ft_pb(a, b);
	ft_set_current_pos(*a);
}

t_stack	*ft_find_min_node(t_stack *stack)
{
	long	min;
	t_stack	*min_node;

	if (!stack)
		return (NULL);
	min = 2147483648LL; // Un nombre plus grand que INT_MAX
	min_node = NULL;
	while (stack)
	{
		// Si la valeur actuelle est plus petite que notre min actuel
		if (stack->value < min)
		{
			min = stack->value;
			min_node = stack;
		}
		stack = stack->next;
	}
	return (min_node);
}

t_stack	*ft_find_max_node(t_stack *stack)
{
	long	max;
	t_stack	*max_node;

	if (!stack)
		return (NULL);
	max = -2147483649LL; // Plus petit que le plus petit des INT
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

void	ft_set_target_b(t_stack *a, t_stack *b)
{
	t_stack	*current_b;
	t_stack	*target_node;
	long	best_match_idx;

	while (a)
	{
		best_match_idx = -2147483649LL; // Plus petit qu'un INT_MIN
		current_b = b;
		while (current_b)
		{
			// Si le nombre en B est plus petit que celui de A
			// ET qu'il est plus grand que ce qu'on a trouvé avant
			if (current_b->value < a->value && current_b->value > best_match_idx)
			{
				best_match_idx = current_b->value;
				target_node = current_b;
			}
			current_b = current_b->next;
		}
		// Si on n'a pas trouvé de nombre plus petit, la cible est le MAX de B
		if (best_match_idx == -2147483649LL)
			a->target_node = ft_find_max_node(b);
		else
			a->target_node = target_node;
		a = a->next;
	}
}

void	ft_set_current_pos(t_stack *stack)
{
	int	i;
	int	median;

	if (!stack)
		return ;
	i = 0;
	// On calcule la médiane une seule fois au début
	median = ft_len_list(&stack) / 2;
	while (stack)
	{
		stack->pos = i;
		// Si l'index i est inférieur ou égal à la médiane
		if (i <= median)
			stack->above_median = 1; // TRUE : on utilisera ra / rb
		else
			stack->above_median = 0; // FALSE : on utilisera rra / rrb
		stack = stack->next;
		i++;
	}
}

void	ft_init_push_b(t_stack **stack_a, t_stack **stack_b)
{
	int	len;

	if (!stack_a ||  !*stack_a)
		return;
	len = ft_len_list(stack_a);
	if (len > 3)
	{
		ft_pb(stack_a, stack_b);
		ft_pb(stack_a, stack_b);
	}
}

int ft_check_push_swap(char **malloc_tab, int argc, int p)
{
	int i;
	int k;

	i = p;
	k = i;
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
		if ((ft_is_str_digit(malloc_tab[i]) == 0) || (ft_is_valid_int(ft_l_atoi(malloc_tab[i]))) == 0)
		{
			if (argc == 2)
				ft_free_tab(malloc_tab);
			return (ft_putstr_fd("Error\n", 2), -1);
		}
		i++;
	}
	return (0);
}

void ft_sort_three(t_stack **head)
{

	t_stack *first;
	t_stack *second;
	t_stack *third;

	if (!head || !*head || !(*head)->next)
		return;
	first = *head;
	second = (*head)->next;
	if ((*head)->next->next)
	{
		third = (*head)->next->next;
		if ((first->value > third->value) && first->value > second->value)
			ft_ra(head);
		else if ((second->value > first->value) && (second->value > third->value))
			ft_rra(head);
		first = *head;
		second = (*head)->next;
	}
	if (second->value < first->value)
		ft_sa(head);
	;
	return;
}

void ft_rra(t_stack **a)
{
	ft_reverse_rotate(a);
	write(1, "rra\n", 4);
}

void ft_rrb(t_stack **b)
{
	ft_reverse_rotate(b);
	write(1, "rrb\n", 4);
}

void ft_rrr(t_stack **a, t_stack **b)
{
	ft_reverse_rotate(a);
	ft_reverse_rotate(b);
	write(1, "rrr\n", 4);
}

void ft_reverse_rotate(t_stack **head)
{
	t_stack *last;
	t_stack *alast;
	t_stack *first;

	if (!head || !*head || !(*head)->next)
		return;
	last = *head;
	first = *head;
	while (last->next)
	{
		alast = last;
		last = last->next;
	}
	*head = last;
	(*head)->next = first;
	alast->next = NULL;
}
void ft_rotate(t_stack **head)
{
	t_stack *first;
	t_stack *last;

	if (!head || !*head || !(*head)->next)
		return;
	first = *head;
	last = *head;
	while (last->next)
		last = last->next;
	*head = first->next;
	last->next = first;
	first->next = NULL;
}

void ft_ra(t_stack **a)
{
	ft_rotate(a);
	write(1, "ra\n", 3);
}

void ft_rb(t_stack **b)
{
	ft_rotate(b);
	write(1, "rb\n", 3);
}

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

void ft_push(t_stack **src, t_stack **dst)
{
	t_stack *temp;
	if (!src || !*src)
		return;
	temp = *src;
	*src = (*src)->next;
	temp->next = *dst;
	*dst = temp;
}

void ft_visualize(t_stack *a, t_stack *b)
{
	t_stack *begin_a;
	t_stack *begin_b;

	begin_a = a;
	begin_b = b;
	if (!a && !b)
		return;
	ft_printf("stack a\nindex number target median\n");
	while (a)
	{
		ft_printf("[%d] %d ->(%d) |%d| $a = %d $b = %d\n",a->pos, a->value, a->target_node->pos, a->above_median, a->cost_a, a->cost_b);
		a = a->next;
	}
	ft_printf("stack b\nindex number target median\n");
	while (b)
	{
		ft_printf("[%d] %d ->(udf) |%d|\n",b->pos, b->value, b->above_median);
		b = b->next;
	}
	a = begin_a;
	b = begin_b;
	if (a)
		ft_printf("min number = %d\n",(ft_find_min_node(a))->value);
	return;
}

int ft_len_list(t_stack **head)
{
	t_stack *i;
	int count;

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

void ft_add_node(t_stack **head, t_stack *new_node)
{
	t_stack *i;

	if (!head)
		return;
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
	return;
}

void ft_free(t_stack **head)
{
	t_stack *tmp;

	if (!head || !*head)
		return;
	while (*head)
	{
		tmp = (*head)->next;
		free(*head);
		(*head) = tmp;
	}
	*head = NULL;
	return;
}

t_stack *ft_create_node(int content, t_stack **head)
{
	t_stack *new_node;

	if (!head)
		return NULL;
	new_node = malloc(sizeof(t_stack));
	if (!new_node)
		return (ft_free(head), NULL);
	new_node->value = content;
	new_node->next = NULL;
	return (new_node);
}