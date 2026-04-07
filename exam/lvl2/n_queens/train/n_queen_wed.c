#include <stdio.h>
#include <stdlib.h>

void	ft_print_tab(int *tab, int len)
{
	int	i;

	i = 0;
	if (len <= 0)
		return ;
	while (i < len - 1)
	{
		fprintf(stdout, "%d ", tab[i]);
		i++;
	}
	fprintf(stdout, "%d", tab[i]);
	return ;
}

int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

int	ft_is_safe(int *tab, int col, int row)
{
	int	i;

	i = 0;
	while (i < col)
	{
		if (tab[i] == row)
			return (1);
		if (ft_abs(i - col) == ft_abs(tab[i] - row))
			return (1);
		i++;
	}
	return (0);
}

void	ft_permutations(int	*tab, int col, int len)
{
	int	row;

	row = 0;
	if (col == len)
	{
		ft_print_tab(tab, len);
		printf("\n");
		return ;
	}
	while (row < len)
	{
		if (ft_is_safe(tab, col, row) == 0)
		{
			tab[col] = row;
			ft_permutations(tab, col + 1, len);
		}
		row++;
	}
	
}
int	main(int argc, char **argv)
{
	int		n;
	int		*tab;

	if (argc != 2)
		return (1);
	n = atoi(argv[1]);
	if (n <= 0)
		return (0);
	tab = malloc(sizeof(*tab) * n);
	if (!tab)
		return (1);
	ft_permutations(tab, 0, n);
	free(tab);
	return (0);
}