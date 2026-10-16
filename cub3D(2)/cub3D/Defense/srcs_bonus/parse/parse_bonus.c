/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	handle_elements(t_game *game, int fd, char **map_first)
{
	char	*line;

	line = scene_line(game, fd);
	while (line)
	{
		if (line_is_blank(line))
			free(line);
		else if (!is_element_line(line))
			return (*map_first = line, 0);
		else if (parse_element(game, line))
			return (free(line), -1);
		else
			free(line);
		line = scene_line(game, fd);
	}
	*map_first = NULL;
	return (0);
}

static int	scene_has_nul(t_game *game, char *path)
{
	char	buf[4096];
	ssize_t	bytes;
	int		fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	bytes = read(fd, buf, sizeof(buf));
	while (bytes > 0)
	{
		if (ft_memchr(buf, '\0', (size_t)bytes))
			return (close(fd), 1);
		game->scene_bytes += bytes;
		bytes = read(fd, buf, sizeof(buf));
	}
	close(fd);
	if (bytes < 0)
		return (-1);
	return (0);
}

static int	open_scene(t_game *game, char *path)
{
	int	fd;
	int	status;

	status = scene_has_nul(game, path);
	if (status < 0)
		return (error_exit(game, "cannot read scene file"));
	if (status > 0)
		return (error_exit(game, "scene file contains a NUL byte"));
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (error_exit(game, "cannot open scene file"));
	return (fd);
}

char	*scene_line(t_game *game, int fd)
{
	char	*line;

	line = get_next_line(fd);
	if (line)
		game->read_bytes += ft_strlen(line);
	return (line);
}

int	parse_scene(t_game *game, char *path)
{
	int		fd;
	char	*first;

	fd = open_scene(game, path);
	if (handle_elements(game, fd, &first))
		return (drain_fd(fd), close(fd),
			error_exit(game, "invalid or duplicate element"));
	if (!all_elements_set(&game->cfg) || !first)
	{
		free(first);
		drain_fd(fd);
		close(fd);
		return (error_exit(game, "missing element or empty map"));
	}
	if (read_map(game, fd, first) || game->read_bytes != game->scene_bytes)
		return (drain_fd(fd), close(fd),
			error_exit(game, "the scene file could not be read in full"));
	close(fd);
	if (validate_map(game))
		return (error_exit(game, "map is not closed or has bad characters"));
	if (find_player(game))
		return (error_exit(game, "map must contain exactly one player"));
	return (0);
}
