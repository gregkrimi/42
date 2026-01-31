/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 11:50:05 by gpelmard          #+#    #+#             */
/*   Updated: 2025/12/26 13:33:41 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*free_and_null(char **p)
{
	free(*p);
	*p = NULL;
	return (NULL);
}

char	*join_and_free(char *saved, char *buff, int bytes)
{
	char	*new;
	size_t	len_s;

	if (bytes <= 0)
		return (saved);
	if (!saved)
	{
		new = malloc(bytes + 1);
		if (!new)
			return (NULL);
		gnl_ft_memcpy(new, buff, bytes);
		new[bytes] = '\0';
		return (new);
	}
	len_s = gnl_ft_strlen(saved);
	new = malloc(len_s + bytes + 1);
	if (!new)
		return (free_and_null(&saved));
	gnl_ft_memcpy(new, saved, len_s);
	gnl_ft_memcpy(new + len_s, buff, bytes);
	new[len_s + bytes] = '\0';
	free(saved);
	return (new);
}

static char	*read_and_save(int fd, char *saved)
{
	char	*buff;
	int		bytes;

	buff = malloc(BUFFER_SIZE + 1);
	if (!buff)
		return (free_and_null(&saved));
	while (find_newline(saved) == -1)
	{
		bytes = read(fd, buff, BUFFER_SIZE);
		if (bytes <= 0)
		{
			free(buff);
			if (bytes == -1 || !saved || saved[0] == '\0')
				return (free_and_null(&saved));
			return (saved);
		}
		buff[bytes] = '\0';
		saved = join_and_free(saved, buff, bytes);
		if (!saved)
			return (free(buff), NULL);
	}
	free(buff);
	return (saved);
}

static char	*extract_line(char **saved)
{
	char	*line;
	int		nl;

	if (!*saved)
		return (NULL);
	nl = find_newline(*saved);
	if (nl == -1)
	{
		line = gnl_ft_strdup(*saved);
		free_and_null(saved);
		return (line);
	}
	line = malloc(nl + 2);
	if (!line)
		return (free_and_null(saved));
	gnl_ft_memcpy(line, *saved, nl + 1);
	line[nl + 1] = '\0';
	cut_after_newline(saved);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*saved;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	saved = read_and_save(fd, saved);
	if (!saved)
		return (NULL);
	return (extract_line(&saved));
}
