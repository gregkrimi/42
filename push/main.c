/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:08:30 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/10 16:20:10 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Main push_swap algorithm.
** - Builds stack A from input arguments
** - Handles small cases (<= 3 elements)
** - Pushes elements to B until 3 remain in A
** - Sorts the remaining 3 elements
** - Pushes everything back to A in order
** - Rotates A to put the minimum value on top
** - Frees stack A at the end
*/
void	ft_push_swap(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;

	b = NULL;
	ft_build_stack(&a, argc, argv);
	if (ft_is_sorted(a))
	{
		ft_free_stack(&a);
		return ;
	}
	if (argc <= 3)
		ft_sort_three(&a);
	else
	{
		ft_smart_push_until_three(&a, &b);
		ft_prepare_moves_a_to_b(a, b);
		ft_sort_three(&a);
		ft_push_back_to_a(&a, &b);
		ft_put_min_nbr_on_top(&a);
	}
	ft_free_stack(&a);
}

/*
** Prepares argument array for push_swap.
**
** If argc == 2:
** - Splits argv[1] into an array
** - Sets count to the number of split words
** - Returns 0 (start index = 0)
**
** If argc > 2:
** - Uses argv directly
** - Sets count to argc - 1
** - Returns 1 (start index = 1)
**
** Returns -1 on error.
*/
int	ft_prepare_args(int argc, char **argv, int *count, char ***malloc_tab)
{
	if (argc == 2)
	{
		*count = ft_count_words(argv[1], ' ');
		*malloc_tab = ft_split(argv[1], ' ');
		if (!*malloc_tab || !(*malloc_tab)[0])
			return (ft_free_tab(*malloc_tab), -1);
		return (0);
	}
	else if (argc > 2)
	{
		*count = argc - 1;
		*malloc_tab = argv;
		return (1);
	}
	return (-1);
}

/*
** Entry point of the program.
** - Prepares arguments (split or direct argv)
** - Validates input
** - Runs push_swap
** - Frees allocated argument array if needed
*/
int	main(int argc, char **argv)
{
	int		i;
	char	**malloc_tab;
	int		count;

	if (argc < 2)
		return (0);
	i = ft_prepare_args(argc, argv, &count, &malloc_tab);
	if (i < 0)
	{
		ft_putstr_fd("Error\n", 2);
		return (-1);
	}
	if (ft_check_push_swap(malloc_tab, argc, i) == 0)
	{
		ft_push_swap(count, malloc_tab + i);
		if (argc == 2)
			ft_free_tab(malloc_tab);
	}
	return (0);
}
