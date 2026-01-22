#include "push_swap.h"
#include "stdio.h"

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
	else if (argc > 3)
	{
		ft_set_current_pos(a);
		ft_set_current_pos(b);
	}
	while (a)
	{
	//	ft_visualize(a, b);
		ft_put_nbr_on_top(&a, &b);
	}
	while (b)
	{
		ft_pa(&a, &b);
	}
	//ft_visualize(a,b);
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
