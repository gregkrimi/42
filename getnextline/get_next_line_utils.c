/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 11:49:18 by gpelmard          #+#    #+#             */
/*   Updated: 2025/12/26 14:26:33 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*gnl_ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t				i;
	unsigned char		*d;
	const unsigned char	*s;

	if (dst == NULL || src == NULL)
		return (dst);
	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

char	*gnl_ft_strdup(const char *s1)
{
	size_t	len;
	char	*dup;

	if (!s1)
		return (NULL);
	len = gnl_ft_strlen(s1);
	dup = malloc((len + 1) * sizeof(char));
	if (!dup)
		return (NULL);
	gnl_ft_memcpy(dup, s1, len);
	dup[len] = '\0';
	return (dup);
}

size_t	gnl_ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (str == NULL)
		return (0);
	while (str[i] != '\0')
		i++;
	return (i);
}

int	find_newline(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (-1);
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		return (i);
	return (-1);
}

void	cut_after_newline(char **saved)
{
	int		pos;
	char	*new;
	size_t	len_rest;

	pos = find_newline(*saved);
	if (pos == -1)
	{
		free_and_null(saved);
		return ;
	}
	pos++;
	len_rest = gnl_ft_strlen(*saved + pos);
	if (len_rest == 0)
		return ((void)free_and_null(saved));
	new = malloc(len_rest + 1);
	if (!new)
	{
		free_and_null(saved);
		return ;
	}
	gnl_ft_memcpy(new, *saved + pos, len_rest + 1);
	free(*saved);
	*saved = new;
}
