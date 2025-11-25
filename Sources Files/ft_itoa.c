/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 14:08:39 by gpelmard          #+#    #+#             */
/*   Updated: 2025/11/25 14:26:51 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	num_length(int n)
{
	int	len;

	len = 0;
	if (n == 0)
		return (1);
	if (n < 0)
		len++;
	while (n != 0)
	{
		n = n / 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	int				len;
	char			*char_number;
	unsigned int	nb;

	nb = n;
	len = num_length(n);
	char_number = NULL;
	char_number = malloc(sizeof(char) * len + 1);
	if (char_number == NULL)
		return (NULL);
	if (n == 0)
		char_number[0] = '0';
	if (n < 0)
	{
		nb = -n;
		char_number[0] = '-';
	}
	char_number[len] = '\0';
	while (nb > 0)
	{
		len--;
		char_number[len] = nb % 10 + '0';
		nb = nb / 10;
	}
	return (char_number);
}
