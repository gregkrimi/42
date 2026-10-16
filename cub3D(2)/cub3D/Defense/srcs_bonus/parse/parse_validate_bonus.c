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

static int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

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
