/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** byte_value — parse one R/G/B component from a token like " 220 ". Allows
**   surrounding whitespace, requires at least one digit and nothing else, and
**   the value must be in [0,255]. Returns the value, or -1 on any violation.
*/
static int	byte_value(char *s)
{
	int	value;
	int	digits;

	while (*s == ' ' || *s == '\t' || *s == '\n')
		s++;
	value = 0;
	digits = 0;
	while (*s >= '0' && *s <= '9')
	{
		value = value * 10 + (*s - '0');
		if (value > 255)
			return (-1);
		digits++;
		s++;
	}
	while (*s == ' ' || *s == '\t' || *s == '\n')
		s++;
	if (digits == 0 || *s != '\0')
		return (-1);
	return (value);
}

/*
** comma_count — how many ',' characters the value contains.
**
**   The subject's format is exactly "R,G,B", so there must be exactly two. This
**   check has to happen BEFORE the split, because ft_split treats a RUN of
**   separators as a single one: "1,,2,3" splits into {"1","2","3"} and would
**   otherwise be accepted as though it read "1,2,3". Counting first rejects an
**   empty component ("1,,2,3", "1,2,,3") as the misconfiguration it is.
*/
static int	comma_count(char *s)
{
	int	n;

	n = 0;
	while (*s)
	{
		if (*s == ',')
			n++;
		s++;
	}
	return (n);
}

/*
** parse_rgb — turn "R,G,B" into a packed 0x00RRGGBB int. Requires exactly two
**   commas, splits on them, requires exactly three components, validates each,
**   and packs them. Returns 0 on success (color written), -1 on any format
**   error.
*/
static int	parse_rgb(char *s, int *color)
{
	char	**parts;
	int		rgb[3];
	int		i;

	if (comma_count(s) != 2)
		return (-1);
	parts = ft_split(s, ',');
	if (!parts)
		return (-1);
	i = 0;
	while (parts[i] && i < 3)
	{
		rgb[i] = byte_value(parts[i]);
		if (rgb[i] < 0)
			return (free_split(parts), -1);
		i++;
	}
	if (i != 3 || parts[3])
		return (free_split(parts), -1);
	free_split(parts);
	*color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	return (0);
}

/*
** parse_color — handle an "F ..." or "C ..." line. Rejects a duplicate of the
**   same element, skips the identifier and following whitespace, and parses
**   the R,G,B triple into the matching color field. Returns 0 on success, -1
**   on a duplicate or a malformed color.
*/
int	parse_color(t_config *cfg, char *line)
{
	int	is_floor;

	while (*line == ' ' || *line == '\t')
		line++;
	is_floor = (*line == 'F');
	line++;
	if ((is_floor && cfg->floor_set) || (!is_floor && cfg->ceil_set))
		return (-1);
	if (is_floor && parse_rgb(line, &cfg->floor_color) == 0)
		return (cfg->floor_set = 1, 0);
	if (!is_floor && parse_rgb(line, &cfg->ceil_color) == 0)
		return (cfg->ceil_set = 1, 0);
	return (-1);
}
