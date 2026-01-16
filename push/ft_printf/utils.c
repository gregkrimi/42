/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 13:57:14 by gpelmard          #+#    #+#             */
/*   Updated: 2026/01/06 13:59:25 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_char(char c)
{
	write(1, &c, 1);
	return (1);
}

int	ft_print_unknow(char c)
{
	write(1, "%", 1);
	write(1, &c, 1);
	return (2);
}

int	ft_print_number(int n)
{
	int		count;
	long	bign;
	char	c;

	count = 0;
	bign = n;
	if (bign < 0)
	{
		write(1, "-", 1);
		bign *= -1;
		count++;
	}
	if (bign >= 10)
		count += ft_print_number(bign / 10);
	c = bign % 10 + '0';
	write(1, &c, 1);
	count++;
	return (count);
}

int	ft_print_string(char *str)
{
	int	count;
	int	i;

	if (!str)
	{
		write(1, "(null)", 6);
		return (6);
	}
	count = 0;
	i = 0;
	while (str[i])
	{
		write(1, &str[i], 1);
		count++;
		i++;
	}
	return (count);
}

int	ft_print_unsign_int(unsigned int n)
{
	int		count;
	char	c;

	count = 0;
	if (n >= 10)
		count += ft_print_unsign_int(n / 10);
	c = n % 10 + '0';
	write(1, &c, 1);
	count++;
	return (count);
}
