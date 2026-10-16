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
**   NULL-terminates. Returns 0 on success, -1 on allocation failure (the
**   caller then frees row itself; free_game frees the rows already added).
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
**   newline, producing an empty last row), then record every remaining row's
**   length in row_len and the longest as the map width. Returns -1 if the
**   row_len array cannot be allocated. A blank row left in the MIDDLE is
**   caught next, by has_inner_gap.
*/
static int	finalize_map(t_map *map)
{
	int	i;

	while (map->height > 0 && line_is_blank(map->grid[map->height - 1]))
	{
		free(map->grid[map->height - 1]);
		map->height--;
		map->grid[map->height] = NULL;
	}
	map->row_len = malloc(sizeof(int) * (map->height + 1));
	if (!map->row_len)
		return (-1);
	map->width = 0;
	i = 0;
	while (i < map->height)
	{
		map->row_len[i] = ft_strlen(map->grid[i]);
		if (map->row_len[i] > map->width)
			map->width = map->row_len[i];
		i++;
	}
	return (0);
}

/*
** has_inner_gap — true if any row left after trimming is EMPTY.
**
**   The subject reserves the empty line as an element separator and names the
**   map as the exception: "Except for the map content, each type of element can
**   be separated by one or more empty lines." So a blank line inside the map is
**   a misconfiguration.
**
**   It has to be rejected here rather than left to validate_map, which cannot
**   see it: that scan walks `while (grid[i][j])`, so a zero-length row has no
**   cells and is stepped straight over. The row still counts toward height, and
**   is_wall reports every column of it as a wall (j is past the row's end) — so
**   a split map was accepted and silently rendered with a solid slab where the
**   blank line had been, which is not the map the file shows.
**
**   A row of SPACES is a different thing and stays legal: spaces are valid map
**   cells standing for void, and such a row is only void the map already
**   allows anywhere else.
*/
static int	has_inner_gap(t_map *map)
{
	int	i;

	i = 0;
	while (i < map->height)
	{
		if (map->grid[i][0] == '\0')
			return (1);
		i++;
	}
	return (0);
}

/*
** read_map — read the remaining lines (starting from `first_line`, already
**   consumed by parse_scene) into the grid. Each line is newline-stripped and
**   appended. The first line is freed here; subsequent lines come from
**   scene_line. Returns 0 on success, -1 on allocation failure. A blank line
**   inside the map exits here, with its own message: it used to share "could
**   not read map" with an allocation failure, which told a user who left an
**   empty line in their map that the FILE could not be read. The fd is at end
**   of file by then, so closing it is all the cleanup it needs.
**
**   There is no empty-map test: the first line is never blank (handle_elements
**   hands over the first NON-blank line), so it survives finalize_map's trim
**   and the map always has at least one row. A `height == 0` check stood here
**   and could never be true.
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
		line = scene_line(game, fd);
	}
	if (finalize_map(&game->map))
		return (-1);
	if (has_inner_gap(&game->map))
		return (close(fd), error_exit(game, "empty line inside the map"));
	return (0);
}
