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

static char	*strip_newline(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		len--;
	return (ft_substr(line, 0, len));
}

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
