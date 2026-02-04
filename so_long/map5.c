#include "so_long.h"

char	**copy_map(t_game *g)
{
	char	**cpy;
	int		i;

	cpy = (char **)malloc(sizeof(char *) * g->height);
	if (cpy == NULL)
		return (NULL);
	i = 0;
	while (i < g->height)
	{
		cpy[i] = ft_strdup(g->map[i]);
		if (cpy[i] == NULL)
		{
			free_copy(cpy, i);
			return(NULL);
		}
		i++;
	}
	return (cpy);
}

int walkable(char c)
{
    if (c == '0' || c == 'C' || c == 'E' || c == 'P')
        return (1);
    return (0);
}

void flood(char **cpy, int w, int h, int x, int y)
{
    if (x < 0 || y < 0 || x >= w || y >= h)
        return;

    if (cpy[y][x] == 'V')
        return;
    if (walkable(cpy[y][x]) == 0)
        return;
    cpy[y][x] = 'V';
    flood(cpy, w, h, x + 1, y);
    flood(cpy, w, h, x - 1, y);
    flood(cpy, w, h, x, y + 1);
    flood(cpy, w, h, x, y - 1);
}

int	is_unreachable_target(t_game *g, char **cpy, int i, int j)
{
	if (g->map[i][j] == 'C' && cpy[i][j] != 'V')
		return (1);
	if (g->map[i][j] == 'E' && cpy[i][j] != 'V')
		return (1);
	return (0);
}


int	check_targets_reachable(t_game *g, char **cpy)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			if (is_unreachable_target(g, cpy, i, j) == 1)
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}