#include "so_long.h"

int	is_valid_char(char c)
{
	if (c == '0')
		return (1);
	if (c == '1')
		return (1);
	if (c == 'P')
		return (1);
	if (c == 'E')
		return (1);
	if (c == 'C')
		return (1);
	return (0);
}
int	scan_map(t_game *g)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			if (update_counts(g, i, j) != 0)
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
int	update_counts(t_game *g, int i, int j)
{
	char	c;

	c = g->map[i][j];
	if (is_valid_char(c) == 0)
		return (1);
	if (c == 'P')
	{
		g->nb_p += 1;
		g->player_x = j;
		g->player_y = i;
	}
	else if (c == 'E')
		g->nb_e += 1;
	else if (c == 'C')
		g->nb_c += 1;
	return (0);
}





int	check_counts(t_game *g)
{
	if (g->nb_p != 1)
	{
		ft_printf("Error\nOnly 1 Player Please !\n");
		return (1);
	}
	if (g->nb_e != 1)
	{
		ft_printf("Error\nOnly 1 Exit Please !\n");
		return (1);
	}
	if (g->nb_c < 1)
	{
		ft_printf("Error\n 1 or more Collectible Please !\n");
		return (1);
	}
	return (0);
}


void	free_copy(char **cpy, int h)
{
	int	i;

	if (cpy == NULL)
		return ;
	i = 0;
	while (i < h)
	{
		free(cpy[i]);
		i++;
	}
	free(cpy);
}