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

static char	*skip_ws(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}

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
