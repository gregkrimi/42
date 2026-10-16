/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xpm_read_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** Why this file exists
**   mlx_xpm_file_to_image trusts its input. Fed a malformed .xpm it does not
**   return NULL, it crashes: a header with fewer than four numbers is read
**   through a NULL token, and a pixel key byte above 127 becomes a negative
**   index into its colour table. MiniLibX is the school's and must not be
**   edited, so cub3D checks the file first (xpm_check.c) and only hands mlx a
**   file it can parse safely; anything else is a clean "Error".
**
**   To check the SAME strings mlx will read, the file is prepared the way mlx
**   prepares it: comments blanked with mlx's own rules (find_cote,
**   strip_comments), then the quoted strings taken in order (xpm_next_string).
*/

/*
** find_cote — position of the two-character token f outside double quotes,
**   or -1. A copy of mlx_int_str_str_cote: the quote state flips on every '"'
**   and the scan stops when the second character of a candidate is the end.
*/
static int	find_cote(char *s, char *f)
{
	int	pos;
	int	cote;

	pos = 0;
	cote = 0;
	while (s[pos] && s[pos + 1])
	{
		if (s[pos] == '"')
			cote = 1 - cote;
		if (!cote && s[pos] == f[0] && s[pos + 1] == f[1])
			return (pos);
		pos++;
	}
	return (-1);
}

/*
** strip_comments — blank comments exactly as mlx_int_file_get_rid_comment
**   does: every block comment first, then every line comment up to and
**   including its newline. An unterminated block comment is refused (-1):
**   mlx would blank three bytes and scan on past the end of the text.
*/
static int	strip_comments(char *buf)
{
	int		begin;
	char	*end;

	begin = find_cote(buf, "/*");
	while (begin >= 0)
	{
		end = ft_strnstr(buf + begin + 2, "*/", ft_strlen(buf + begin + 2));
		if (!end)
			return (-1);
		ft_memset(buf + begin, ' ', end - (buf + begin) + 2);
		begin = find_cote(buf, "/*");
	}
	begin = find_cote(buf, "//");
	while (begin >= 0)
	{
		end = ft_strchr(buf + begin + 2, '\n');
		if (end)
			ft_memset(buf + begin, ' ', end - (buf + begin) + 1);
		else
			ft_memset(buf + begin, ' ', 2);
		begin = find_cote(buf, "//");
	}
	return (0);
}

/*
** file_size — bytes in the file, or -1 if it cannot be read in full, holds a
**   NUL byte (mlx's string scans stop at one, so text after it would never be
**   checked) or is larger than XPM_MAX_BYTES. A directory fails at read().
*/
static long	file_size(char *path)
{
	char	chunk[4096];
	long	total;
	ssize_t	bytes;
	int		fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (-1);
	total = 0;
	bytes = read(fd, chunk, sizeof(chunk));
	while (bytes > 0 && !ft_memchr(chunk, '\0', bytes)
		&& total <= XPM_MAX_BYTES)
	{
		total += bytes;
		bytes = read(fd, chunk, sizeof(chunk));
	}
	close(fd);
	if (bytes != 0)
		return (-1);
	return (total);
}

/*
** xpm_read_file — the whole file as one NUL-terminated string with comments
**   blanked, or NULL (unreadable, empty, NUL byte, too big, bad comment). The
**   size is measured first so the buffer is allocated once.
*/
char	*xpm_read_file(char *path)
{
	char	*buf;
	long	size;
	long	got;
	ssize_t	bytes;
	int		fd;

	size = file_size(path);
	if (size <= 0)
		return (NULL);
	buf = malloc(size + 1);
	fd = open(path, O_RDONLY);
	got = 0;
	bytes = 1;
	while (buf && fd >= 0 && got < size && bytes > 0)
	{
		bytes = read(fd, buf + got, size - got);
		if (bytes > 0)
			got += bytes;
	}
	close(fd);
	if (buf && got == size)
		buf[size] = '\0';
	if (!buf || got != size || strip_comments(buf) < 0)
		return (free(buf), NULL);
	return (buf);
}

/*
** xpm_next_string — the next "quoted" string after *pos, or NULL. Like
**   mlx_int_get_line, both quotes are overwritten with '\0' so the returned
**   pointer is the bare string, and *pos moves past the closing quote.
*/
char	*xpm_next_string(char *buf, int *pos)
{
	char	*start;
	char	*end;

	start = ft_strchr(buf + *pos, '"');
	if (!start)
		return (NULL);
	end = ft_strchr(start + 1, '"');
	if (!end)
		return (NULL);
	*start = '\0';
	*end = '\0';
	*pos = end - buf + 1;
	return (start + 1);
}
