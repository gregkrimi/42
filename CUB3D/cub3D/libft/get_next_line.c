/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/08 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/02/08 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

#ifndef OPEN_MAX
# define OPEN_MAX 10240
#endif

int	gnl_read_step(int fd, char **stash, char *buf);

static char	*gnl_free(char **stash)
{
	if (stash && *stash)
	{
		free(*stash);
		*stash = NULL;
	}
	return (NULL);
}

static char	*gnl_read(int fd, char *stash)
{
	char	*buf;
	int		status;

	buf = (char *)malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (gnl_free(&stash));
	while (!stash || !ft_strchr(stash, '\n'))
	{
		status = gnl_read_step(fd, &stash, buf);
		if (status < 0)
		{
			free(buf);
			return (gnl_free(&stash));
		}
		if (status == 0)
			break ;
	}
	free(buf);
	return (stash);
}

static char	*gnl_extract_line(char *stash)
{
	size_t	i;

	if (!stash || !stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	return (ft_substr(stash, 0, i));
}

static char	*gnl_save_rest(char *stash)
{
	size_t	i;
	char	*rest;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
		return (gnl_free(&stash));
	i++;
	rest = ft_strdup(stash + i);
	free(stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash[OPEN_MAX];
	char		*line;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	if (read(fd, 0, 0) < 0)
		return (gnl_free(&stash[fd]));
	stash[fd] = gnl_read(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = gnl_extract_line(stash[fd]);
	if (!line)
		return (gnl_free(&stash[fd]));
	stash[fd] = gnl_save_rest(stash[fd]);
	return (line);
}
