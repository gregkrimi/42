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
