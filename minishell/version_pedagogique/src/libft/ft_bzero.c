/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 14:08:15 by gpelmard          #+#    #+#             */
/*   Updated: 2025/11/25 14:24:06 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
// ici void peut etre nimporte quel type de variable ,
	a la ligne (9) on lui dit traite s comme un ensemble d octet
// un ensemble d octect = char * ou char[] ,
	rappel seulement char[] est en ecriture
// mtn on peut se balader dans ptr et changer la valeur octet par octet
// si on avait fait un cast vers int , on se serait balader par 4 octets
*/
void	ft_bzero(void *s, size_t n)
{
	unsigned char	*ptr;
	size_t			i;

	ptr = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		ptr[i] = 0;
		i++;
	}
}
