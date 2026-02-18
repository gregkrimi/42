/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_pathfinding.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:26:28 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 14:26:29 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** copy_map
** ----------
** Creates a copy of the game map.
** - Allocates an array of strings (char **)
** - Duplicates each line with ft_strdup
**
** Useful for tests (e.g. flood fill) without modifying g->map.
** Returns NULL if an allocation fails (and frees what was allocated).
*/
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
			return (NULL);
		}
		i++;
	}
	return (cpy);
}

/*
** walkable
** ----------
** Tells if a tile is "walkable" for flood fill.
** Here we allow:
** - '0' floor
** - 'C' collectible
** - 'E' exit
** - 'P' player
** Returns 1 if walkable, otherwise 0.
*/
int	walkable(char c)
{
	if (c == '0' || c == 'C' || c == 'E' || c == 'P')
		return (1);
	return (0);
}

/*
** flood
** ----------
** Recursive flood fill on a map copy.
**
** Marks all tiles reachable from (x, y) with 'V' (visited).
** Flood stops if:
** - out of bounds
** - the tile is already visited ('V')
** - the tile is not walkable (wall, etc.)
**
** Parameters:
** f   = context (copied map + dimensions)
** x/y = start position / current position
*/
void	flood(t_flood *f, int x, int y)
{
	if (x < 0 || y < 0 || x >= f->w || y >= f->h)
		return ;
	if (f->cpy[y][x] == 'V')
		return ;
	if (walkable(f->cpy[y][x]) == 0)
		return ;
	f->cpy[y][x] = 'V';
	flood(f, x + 1, y);
	flood(f, x - 1, y);
	flood(f, x, y + 1);
	flood(f, x, y - 1);
}

/*
** is_unreachable_target
** ----------
** Checks if a target tile (collectible or exit) is unreachable
** after the flood fill.
**
** - If g->map[i][j] is 'C' or 'E' and cpy[i][j] is not 'V',
**   then the target was not reached -> unreachable.
**
** Returns 1 if unreachable, otherwise 0.
*/
int	is_unreachable_target(t_game *g, char **cpy, int i, int j)
{
	if (g->map[i][j] == 'C' && cpy[i][j] != 'V')
		return (1);
	if (g->map[i][j] == 'E' && cpy[i][j] != 'V')
		return (1);
	return (0);
}

/*
** check_targets_reachable
** ----------
** Scans the whole map and checks that all targets are reachable
** (all 'C' and the 'E').
**
** Assumes flood() has already been called and cpy contains the 'V's.
**
** Return:
** - 1 if at least one target is unreachable
** - 0 if everything is reachable
*/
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
