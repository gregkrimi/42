/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_validate_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** is_player — true for the four spawn-orientation characters.
*/
static int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

/*
** leaky — true if cell (i,j) is "open to the void": out of vertical bounds,
**   past the end of its (ragged) row, or a space. A walkable cell touching a
**   leaky neighbour means the map is not sealed by walls. A closed door ('D')
**   is solid, so it seals just like a wall and is NOT leaky.
*/
static int	leaky(t_map *map, int i, int j)
{
	if (i < 0 || i >= map->height)
		return (1);
	if (j < 0 || j >= map->row_len[i])
		return (1);
	if (map->grid[i][j] == ' ')
		return (1);
	return (0);
}

/*
** check_cell — validate one cell: its character must be legal (0/1/space, a
**   door 'D', or a player char), and if it can ever be walked or seen THROUGH
**   (0, player, or door) all four orthogonal neighbours must be sealed.
**
**   A door has two states and the map is only read in the first one. Closed,
**   it seals like a wall — which is why it is not leaky as a NEIGHBOUR. But
**   the player can open it, and an open door is floor to both the player and
**   the rays. So the door cell must itself be enclosed exactly like a 0. This
**   check once skipped doors ("solid, needs no check"), which accepted a door
**   on the outer wall: opened, it let a ray walk off the grid, and the bonus
**   pick_texture read grid[-1] — a segfault on the real binary. Returns 0 if
**   fine, -1 on violation.
*/
static int	check_cell(t_map *map, int i, int j)
{
	char	c;

	c = map->grid[i][j];
	if (c != CH_EMPTY && c != CH_WALL && c != CH_SPACE && c != CH_DOOR
		&& !is_player(c))
		return (-1);
	if ((c == CH_EMPTY || c == CH_DOOR || is_player(c))
		&& (leaky(map, i - 1, j) || leaky(map, i + 1, j)
			|| leaky(map, i, j - 1) || leaky(map, i, j + 1)))
		return (-1);
	return (0);
}

/*
** validate_map — scan every cell: reject illegal characters and any cell that
**   can be walked or seen through — floor, player, or door — that is not fully
**   surrounded (the "map must be closed" rule, in every door state). That is
**   also what keeps every ray inside the grid: a ray only ever steps between
**   orthogonal neighbours, so if every passable cell's neighbours are in-range
**   non-space cells, the DDA can only stop on a real cell. Returns 0 if the map
**   is valid, -1 otherwise.
*/
int	validate_map(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (game->map.grid[i][j])
		{
			if (check_cell(&game->map, i, j))
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}
