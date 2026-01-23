#include "push_swap.h"
#include "stdio.h"

int	ft_prepare_args2(int argc, char **argv, char ***tab, int *count, int *start)
{
	if (argc < 2)
		return (0);
	if (argc == 2)
	{
		*count = ft_count_words(argv[1], ' ');
		*tab = ft_split(argv[1], ' ');
		if (!*tab || !(*tab)[0])
			return (-1);
		*start = 0;
	}
	else
	{
		*count = argc - 1;
		*tab = argv;
		*start = 1;
	}
	return (1);
}
static void	ft_cleanup_args(int argc, char **tab)
{
	if (argc == 2)
		ft_free_tab(tab);
}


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


void	ft_push_until_three(t_stack **a, t_stack **b)
{
	t_stack	*tmp;

	ft_init_push_b(a, b);
	ft_init_push_a_to_b(*a, *b);
	while (ft_len_list(a) > 3)
	{
		ft_init_push_a_to_b(*a, *b);
		tmp = *a;
		while (tmp)
		{
			if (tmp->cheapest)
			{
				ft_execute_move(a, b, tmp->cost_a, tmp->cost_b);
				break;
			}
			tmp = tmp->next;
		}
	}
}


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


void	ft_push_swap(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;

	b = NULL;
	ft_build_stack(&a, argc, argv);
	if (argc <= 3)
		ft_sort_three(&a);
	else
	{
		ft_push_until_three(&a, &b);
		ft_init_push_a_to_b(a, b);
		ft_sort_three(&a);
		ft_push_back_to_a(&a, &b);
		ft_put_min_nbr_on_top(&a, &b);
	}
	ft_free_stack(&a);
}

int ft_prepare_args(int argc, char **argv, int *count, char ***malloc_tab)
{
  if (argc == 2)
    {
      *count = ft_count_words(argv[1], ' ');
      *malloc_tab = ft_split(argv[1], ' ');
      if (!malloc_tab || !malloc_tab[0])
        return (ft_free_tab(*malloc_tab), -1);
      return (0);
    }
    else if (argc > 2)
    {
      *count = argc - 1;
      *malloc_tab = argv;
      return (1);
    }
}

int main(int argc, char **argv)
{
	int i;
	char **malloc_tab;
	int count;

	if (argc < 2)
		return (0);
	i = ft_prepare_args(argc, argv, &count,  &malloc_tab);

  	if (i < 0)
    	return -1;
	if (ft_check_push_swap(malloc_tab, argc, i) == 0)
	{
		ft_push_swap(count, malloc_tab + i);
		if (argc == 2) 
			ft_free_tab(malloc_tab);
	}
	return (0);
}
