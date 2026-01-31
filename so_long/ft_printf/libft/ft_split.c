/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 14:09:36 by gpelmard          #+#    #+#             */
/*   Updated: 2025/11/25 16:48:26 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_words(const char *s, char c)
{
	int	count;
	int	i;
	int	inword;

	count = 0;
	i = 0;
	inword = 0;
	while (s[i] != '\0')
	{
		if (s[i] == c)
			inword = 0;
		if (s[i] != c && inword == 0)
		{
			inword = 1;
			count++;
		}
		i++;
	}
	return (count);
}

static size_t	size_of_words(char const *s, char c)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0' && s[len] != c)
	{
		len++;
	}
	return (len);
}

static void	free_split(char **tab, size_t i)
{
	while (i > 0)
	{
		i--;
		free(tab[i]);
	}
	free (tab);
	return ;
}

char	**ft_split(char const *s, char c)
{
	size_t	i;
	size_t	j;
	size_t	count;
	char	**tab_string;

	i = 0;
	j = 0;
	if (s == NULL)
		return (NULL);
	count = count_words(s, c);
	tab_string = malloc(sizeof(char *) * (count + 1));
	if (tab_string == NULL)
		return (NULL);
	while (i < count)
	{
		while (s[j] != '\0' && s[j] == c)
			j++;
		tab_string[i] = ft_substr(s, j, size_of_words(s + j, c));
		if (tab_string[i] == NULL)
			return (free_split(tab_string, i), NULL);
		j += size_of_words(s + j, c);
		i++;
	}
	tab_string[i] = NULL;
	return (tab_string);
}
