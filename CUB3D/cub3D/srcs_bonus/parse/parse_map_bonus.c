/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** strip_newline — return a fresh copy of `line` without its trailing '\n'.
**   Spaces are KEPT (they are valid map cells); only the line terminator is
**   removed so the stored row is exactly the map content.
*/
static char	*strip_newline(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		len--;
	return (ft_substr(line, 0, len));
}

/*
** add_row — append one row to the (growing) map grid. Reallocates the row
**   pointer array one larger, copies the existing pointers, adds `row`, and
**   NULL-terminates. Returns 0 on success, -1 on allocation failure (row is
**   freed by the caller's error path via free_game).
*/
static int	add_row(t_map *map, char *row)
{
	char	**new;
	int		i;

	new = malloc(sizeof(char *) * (map->height + 2));
	if (!new)
		return (-1);
	i = 0;
	while (i < map->height)
	{
		new[i] = map->grid[i];
		i++;
	}
	new[i] = row;
	new[i + 1] = NULL;
	free(map->grid);
	map->grid = new;
	map->height++;
	return (0);
}

/*
** finalize_map — drop trailing blank rows (a file commonly ends with a
**   newline, producing an empty last row), then compute the map width as the
**   length of the longest remaining row. A blank row left in the MIDDLE is
**   caught later by validate_map (it breaks the surrounded-by-walls check).
*/
static void	finalize_map(t_map *map)
{
	int	i;
	int	len;

	while (map->height > 0 && line_is_blank(map->grid[map->height - 1]))
	{
		free(map->grid[map->height - 1]);
		map->height--;
		map->grid[map->height] = NULL;
	}
	map->width = 0;
	i = 0;
	while (i < map->height)
	{
		len = ft_strlen(map->grid[i]);
		if (len > map->width)
			map->width = len;
		i++;
	}
}

/*
** read_map — read the remaining lines (starting from `first_line`, already
**   consumed by parse_scene) into the grid. Each line is newline-stripped and
**   appended. The first line is freed here; subsequent lines come from
**   get_next_line. Returns 0 on success, -1 on allocation failure.
*/
int	read_map(t_game *game, int fd, char *first_line)
{
	char	*line;
	char	*row;

	line = first_line;
	while (line)
	{
		row = strip_newline(line);
		free(line);
		if (!row || add_row(&game->map, row))
			return (free(row), -1);
		line = get_next_line(fd);
	}
	finalize_map(&game->map);
	if (game->map.height == 0)
		return (-1);
	return (0);
}
