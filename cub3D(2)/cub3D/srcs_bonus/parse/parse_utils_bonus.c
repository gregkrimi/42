/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** line_is_blank — true if the line is empty or made only of spaces/tabs and an
**   optional trailing newline. Such lines separate elements and are skipped
**   during the pre-map phase.
*/
int	line_is_blank(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

/*
** skip_ws — return a pointer past leading spaces and tabs.
*/
static char	*skip_ws(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}

/*
** match_id — does `s` (after leading whitespace) begin with identifier `id`
**   followed by a whitespace separator? This is how we tell the element line
**   "NO ./tex.xpm" from a map row, and avoids matching "N0111" as "NO".
*/
static int	match_id(char *s, char *id)
{
	size_t	len;

	s = skip_ws(s);
	len = ft_strlen(id);
	if (ft_strncmp(s, id, len) != 0)
		return (0);
	if (s[len] == ' ' || s[len] == '\t')
		return (1);
	return (0);
}

/*
** is_element_line — true if the line is one of the scene elements (NO/SO/WE/EA
**   wall texture, DO/OD door texture, or F/C color). Used only in the pre-map
**   phase: the first non-blank, non-element line is where the map begins.
*/
int	is_element_line(char *line)
{
	if (match_id(line, "NO") || match_id(line, "SO"))
		return (1);
	if (match_id(line, "WE") || match_id(line, "EA"))
		return (1);
	if (match_id(line, "DO") || match_id(line, "OD"))
		return (1);
	if (match_id(line, "F") || match_id(line, "C"))
		return (1);
	return (0);
}

/*
** drain_fd — read and free the rest of `fd` to EOF. On a parse error we stop
**   reading mid-file, but get_next_line keeps its leftover in a static buffer;
**   reading to EOF makes it return NULL and free that buffer, so no allocation
**   survives an aborted parse. A no-op when the fd is already at EOF.
*/
void	drain_fd(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}
