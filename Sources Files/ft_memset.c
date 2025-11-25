/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 14:12:37 by gpelmard          #+#    #+#             */
/*   Updated: 2025/11/25 14:40:29 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// s doit etre une adresse modifiable par exemple :
// char *word  = "hello" est en lecture seule
// char word[] = "hello" est en lecture et ecriture
// unsigned est important ici
// bonus :une variable  avec "const" devant 
//veut dire qu elle est en lecture seule
void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*ptr;

	i = 0;
	ptr = (unsigned char *)s;
	while (i < n)
	{
		ptr[i] = (unsigned char)c;
		i++;
	}
	return (s);
}
