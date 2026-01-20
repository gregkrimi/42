#include "push_swap.h"
#include "stdio.h"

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
}

void ft_pa(t_stack **src, t_stack **dst)
{
	ft_push(dst, src);
}
void ft_pb(t_stack **src, t_stack **dst)
{
	ft_push(src, dst);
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
	if (!a && !b)
		return;
	ft_printf("stack a\n");
	while (a)
	{
		ft_printf("%d\n", a->value);
		a = a->next;
	}
	ft_printf("\n\nstack b\n");
	while (b)
	{
		ft_printf("%d\n", b->value);
		b = b->next;
	}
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
	while (i->next)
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

void ft_push_swap(int argc, char **argv)
{
	t_stack *a;
	t_stack *new_node;
	t_stack *b;
	int i;

	b = NULL;
	i = 0;
	a = NULL;
	while (i < argc)
	{
		new_node = ft_create_node(ft_l_atoi(argv[i]), &a);
		ft_add_node(&a, new_node);
		i++;
	}
	if (argc <= 3)
		ft_sort_three(&a);
	ft_visualize(a, b);
}

int main(int argc, char **argv)
{
	int i;
	char **malloc_tab;
	int count;

	if (argc < 2)
		return (0);
	if (argc == 2)
	{
		count = ft_count_words(argv[1], ' ');
		malloc_tab = ft_split(argv[1], ' ');
		if (!malloc_tab || !malloc_tab[0])
			return (ft_free_tab(malloc_tab), -1);
		i = 0;
	}
	else if (argc > 2)
	{
		count = argc - 1;
		malloc_tab = argv;
		i = 1;
	}
	if (ft_check_push_swap(malloc_tab, argc, i) == 0)
	{
		ft_push_swap(count, malloc_tab + i);
		if (argc == 2) 
			ft_free_tab(malloc_tab);
	}
	return (0);
}
