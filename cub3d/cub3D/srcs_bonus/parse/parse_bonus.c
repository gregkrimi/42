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

	line = get_next_line(fd);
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
		line = get_next_line(fd);
	}
	*map_first = NULL;
	return (0);
}

/*
** parse_scene — open the .cub file and drive the whole parse: elements first,
**   then the map. Every failure routes through error_exit (which prints
**   "Error\n", a message, frees everything, and exits). On success the game
**   holds the textures' paths, the colors, the map grid, and the player setup.
*/
int	parse_scene(t_game *game, char *path)
{
	int		fd;
	char	*first;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (error_exit(game, "cannot open scene file"));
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
	if (read_map(game, fd, first))
		return (drain_fd(fd), close(fd),
			error_exit(game, "could not read map"));
	close(fd);
	if (validate_map(game))
		return (error_exit(game, "map is not closed or has bad characters"));
	if (find_player(game))
		return (error_exit(game, "map must contain exactly one player"));
	return (0);
}
