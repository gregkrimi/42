/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 14:14:47 by gpelmard          #+#    #+#             */
/*   Updated: 2025/11/25 14:53:41 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	cc;
	size_t	i;
	char	*last_occurrence;

	i = 0;
	last_occurrence = NULL;
	cc = (char)c;
	while (s[i] != '\0')
	{
		if (s[i] == cc)
			last_occurrence = (char *)&s[i];
		i++;
	}
	if (cc == '\0')
		return ((char *)&s[i]);
	return (last_occurrence);
}
