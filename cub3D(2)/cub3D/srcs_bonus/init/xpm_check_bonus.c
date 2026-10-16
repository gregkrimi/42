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

/*
** printable_prefix — 1 if the first n characters of s exist and are all
**   printable ASCII. Used on colour keys and pixel rows: a missing character
**   ('\0' is not printable) means mlx would read past the string, and a byte
**   above 127 becomes a negative index into mlx's colour table.
*/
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

/*
** read_number — read one header field: blanks, then digits forming a value in
**   1..max, then a blank or the end. mlx reads these four fields with atoi and
**   its own word splitter, which dereferences a missing field.
*/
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

/*
** has_color_value — mlx looks for the first word "c" after the key and reads
**   the word that follows it as the colour; a "c" with nothing after it is
**   dereferenced. 1 if that first "c" word exists and is followed by a word.
*/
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

/*
** check_body — dim is {width, height, colours, chars per pixel}. Each colour
**   line needs a printable key and a "c <value>"; each of the height pixel
**   rows needs width * cpp printable characters.
*/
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

/*
** xpm_is_valid — 1 if mlx_xpm_file_to_image can safely parse this file:
**   a header "width height colours cpp" within the XPM_MAX_* limits, then
**   the colour lines and pixel rows it announces. 0 for anything else, so
**   the caller reports an error instead of mlx crashing.
*/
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
