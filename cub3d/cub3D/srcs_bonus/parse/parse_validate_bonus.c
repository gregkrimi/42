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
	if (j < 0 || j >= (int)ft_strlen(map->grid[i]))
		return (1);
	if (map->grid[i][j] == ' ')
		return (1);
	return (0);
}

/*
** check_cell — validate one cell: its character must be legal (0/1/space, a
**   door 'D', or a player char). Floor, players and doors must have four
**   neighbours inside the map: opening a door must never expose the void.
**   Returns 0 if fine, -1 on violation.
*/
static int	check_cell(t_map *map, int i, int j)
{
	char	c;

	c = map->grid[i][j];
	if (c != CH_EMPTY && c != CH_WALL && c != CH_SPACE && c != CH_DOOR
		&& !is_player(c))
		return (-1);
	if ((c == CH_EMPTY || c == CH_DOOR || is_player(c))
		&& (leaky(map, i - 1, j)
			|| leaky(map, i + 1, j) || leaky(map, i, j - 1)
			|| leaky(map, i, j + 1)))
		return (-1);
	return (0);
}

/*
** validate_map — scan every cell: reject illegal characters and any walkable
**   cell that isn't fully surrounded by walls/doors (the "map must be closed"
**   rule). Returns 0 if the map is valid, -1 otherwise.
*/
int	validate_map(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		if (line_is_blank(game->map.grid[i]))
			return (-1);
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
