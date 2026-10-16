/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_signed.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:21:49 by nlouis-a          #+#    #+#             */
/*   Updated: 2025/11/20 22:21:49 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static void	ftpf_signed_setup(t_fmt *f, int n,
			char *sign, unsigned long *u)
{
	long	val;

	val = (long)n;
	*sign = 0;
	if (val < 0)
	{
		*sign = '-';
		*u = (unsigned long)(-val);
	}
	else
	{
		*u = (unsigned long)val;
		if (f->plus)
			*sign = '+';
		else if (f->space)
			*sign = ' ';
	}
}

int	ftpf_print_signed(t_fmt *f, int n)
{
	unsigned long	u;
	char			sign;
	char			*digits;
	int				res;

	ftpf_signed_setup(f, n, &sign, &u);
	digits = ftpf_utoa_base(u, "0123456789");
	if (!digits)
		return (-1);
	res = ftpf_num_print(f, sign, NULL, digits);
	free(digits);
	return (res);
}

int	ftpf_print_unsigned(t_fmt *f, unsigned int n)
{
	char	*digits;
	int		res;

	digits = ftpf_utoa_base((unsigned long)n, "0123456789");
	if (!digits)
		return (-1);
	res = ftpf_num_print(f, 0, NULL, digits);
	free(digits);
	return (res);
}
