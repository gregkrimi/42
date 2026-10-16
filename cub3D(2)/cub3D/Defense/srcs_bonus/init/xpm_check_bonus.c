/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm_check_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	printable_prefix(char *s, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (!ft_isprint(s[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	read_number(char **s, int *val, int max)
{
	char	*p;

	p = *s;
	while (*p == ' ' || *p == '\t')
		p++;
	if (!ft_isdigit(*p))
		return (0);
	*val = 0;
	while (ft_isdigit(*p))
	{
		*val = *val * 10 + (*p - '0');
		if (*val > max)
			return (0);
		p++;
	}
	*s = p;
	return (*val > 0 && (*p == ' ' || *p == '\t' || *p == '\0'));
}

static int	has_color_value(char *s)
{
	while (*s)
	{
		while (*s == ' ' || *s == '\t')
			s++;
		if (s[0] == 'c' && (s[1] == ' ' || s[1] == '\t'))
		{
			s++;
			while (*s == ' ' || *s == '\t')
				s++;
			return (*s != '\0');
		}
		while (*s && *s != ' ' && *s != '\t')
			s++;
	}
	return (0);
}

static int	check_body(char *buf, int *pos, int *dim)
{
	char	*line;
	int		i;

	i = 0;
	while (i < dim[2])
	{
		line = xpm_next_string(buf, pos);
		if (!line || !printable_prefix(line, dim[3])
			|| !has_color_value(line + dim[3]))
			return (0);
		i++;
	}
	i = 0;
	while (i < dim[1])
	{
		line = xpm_next_string(buf, pos);
		if (!line || !printable_prefix(line, dim[0] * dim[3]))
			return (0);
		i++;
	}
	return (1);
}

int	xpm_is_valid(char *path)
{
	char	*buf;
	char	*line;
	int		pos;
	int		dim[4];
	int		ok;

	buf = xpm_read_file(path);
	if (!buf)
		return (0);
	pos = 0;
	line = xpm_next_string(buf, &pos);
	ok = (line && read_number(&line, &dim[0], XPM_MAX_SIDE)
			&& read_number(&line, &dim[1], XPM_MAX_SIDE)
			&& read_number(&line, &dim[2], XPM_MAX_COLORS)
			&& read_number(&line, &dim[3], XPM_MAX_CPP)
			&& check_body(buf, &pos, dim));
	free(buf);
	return (ok);
}
