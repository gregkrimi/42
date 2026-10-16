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

/*
** handle_elements — read and parse the element lines (textures/colors) that
**   precede the map. Blank lines are skipped. The first non-blank, non-element
**   line is the start of the map: it's handed back through *map_first and the
**   function returns (read_map continues from the same fd). Returns -1 if an
**   element line fails to parse, 0 otherwise (*map_first = first map line, or
**   NULL if end-of-file was reached with no map).
*/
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

/*
** scene_has_nul — scan the raw bytes of the scene for a NUL. A .cub file is
**   text, and get_next_line cannot represent a NUL: it joins each read chunk
**   with ft_strjoin, which stops at the first '\0', so everything after a NUL
**   in that chunk silently vanishes. A file could hide trailing garbage — or a
**   whole unclosed stretch of map — behind one and be accepted. So the bytes
**   are checked here, with ft_memchr over exactly what read() returned, before
**   the line parser ever sees them. A file that cannot be opened returns 0:
**   the real open just below reports it. A read() that FAILS returns -1: it
**   must not look like end of file, or a matching failure in get_next_line
**   would let both byte counts agree on a truncated scene and the prefix be
**   accepted. The same pass records the file's size in scene_bytes;
**   parse_scene compares it with the bytes scene_line counted.
*/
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

/*
** open_scene — refuse an unreadable scene or one with a NUL byte, then open
**   it for the parser.
**   Split out of parse_scene, which is at the Norm's 25-line limit. Returns
**   the fd; every failure exits through error_exit.
*/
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

/*
** scene_line — get_next_line, plus a running count of the bytes it handed back.
**
**   get_next_line answers NULL both at end of file and when an allocation
**   inside it fails, and a failed copy in gnl_save_rest drops the rest of the
**   buffered text while the next call carries on reading the fd: rows vanish
**   from the middle of the map and the parse goes on as if nothing happened.
**   Allocation failures injected one at a time showed it — the bonus rendered
**   a map that was not the file's, and exited 0. parse_scene compares the
**   count with the file size, so a scene is only accepted if every byte of it
**   reached the parser. (No NUL can hide a byte from ft_strlen: open_scene has
**   already refused any scene that contains one.)
*/
char	*scene_line(t_game *game, int fd)
{
	char	*line;

	line = get_next_line(fd);
	if (line)
		game->read_bytes += ft_strlen(line);
	return (line);
}

/*
** parse_scene — open the .cub file (via open_scene) and drive the whole
**   parse: elements first, then the map, then the check that every byte of
**   the file was read (see scene_line). Every failure routes through
**   error_exit (which prints "Error\n", a message, frees everything, and
**   exits). On success the game holds the textures' paths, the colors, the
**   map grid, and the player setup.
*/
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
