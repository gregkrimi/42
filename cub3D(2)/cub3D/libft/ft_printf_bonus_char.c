/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_char.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:18:35 by nlouis-a          #+#    #+#             */
/*   Updated: 2025/11/20 22:18:35 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ftpf_char_left_pad(t_fmt *f, int pad)
{
	char	pad_c;

	if (pad <= 0 || f->minus)
		return (0);
	pad_c = ' ';
	if (f->zero)
		pad_c = '0';
	return (ftpf_putnchar(pad_c, pad));
}

static int	ftpf_char_right_pad(t_fmt *f, int pad)
{
	if (pad <= 0 || !f->minus)
		return (0);
	return (ftpf_putnchar(' ', pad));
}

static int	ftpf_char_core(t_fmt *f, char c, int pad)
{
	int	total;
	int	tmp;

	total = 0;
	tmp = ftpf_char_left_pad(f, pad);
	if (tmp < 0)
		return (-1);
	total += tmp;
	if (write(1, &c, 1) < 0)
		return (-1);
	tmp = ftpf_char_right_pad(f, pad);
	if (tmp < 0)
		return (-1);
	total += tmp;
	return (total + 1);
}

int	ftpf_print_char(t_fmt *f, char c)
{
	int	pad;

	pad = 0;
	if (f->width > 1)
		pad = f->width - 1;
	return (ftpf_char_core(f, c, pad));
}

int	ftpf_print_percent(t_fmt *f)
{
	return (ftpf_print_char(f, '%'));
}
