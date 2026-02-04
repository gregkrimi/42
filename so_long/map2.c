#include "so_long.h"

void	free_map(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->height)
	{
		free(g->map[i]);
		i++;
	}
	free(g->map);
}
int	check_rectangle(t_game *g)
{
	int	i;
	int	len;

	i = 0;
	while (i < g->height)
	{
		len = ft_strlen(g->map[i]);
		if (len != g->width)
		{
			ft_printf("Error\nMap is not rectangular\n");
			return (1);
		}
		i++;
	}
	return (0);
}
 int	check_row(char *row, int width)
{
	int	i;

	i = 0;
	while (i < width)
	{
		if (row[i] != '1')
			return (1);
		i++;
	}
	return (0);
}
int	check_cols(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->height)
	{
		if (g->map[i][0] != '1')
			return (1);
		if (g->map[i][g->width - 1] != '1')
			return (1);
		i++;
	}
	return (0);
}

int	check_walls(t_game *g)
{
	if (check_row(g->map[0], g->width))
		return (1);
	if (check_row(g->map[g->height - 1], g->width))
		return (1);
	if (check_cols(g))
		return (1);
	return (0);
}