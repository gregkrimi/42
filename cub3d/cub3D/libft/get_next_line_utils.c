/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 02:51:06 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/02/09 02:51:06 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

static char	*gnl_strjoin_free(char *s1, const char *s2)
{
	char	*res;

	if (!s2)
	{
		if (s1)
			free(s1);
		return (NULL);
	}
	if (!s1)
		s1 = ft_strdup("");
	if (!s1)
		return (NULL);
	res = ft_strjoin(s1, s2);
	free(s1);
	return (res);
}

int	gnl_read_step(int fd, char **stash, char *buf)
{
	ssize_t	bytes;
	char	*tmp;

	bytes = read(fd, buf, BUFFER_SIZE);
	if (bytes < 0)
		return (-1);
	if (bytes == 0)
		return (0);
	buf[bytes] = '\0';
	tmp = gnl_strjoin_free(*stash, buf);
	*stash = tmp;
	if (!*stash)
		return (-1);
	return (1);
}
