/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_num.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:20:28 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/02/09 05:09:25 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static void	ftpf_num_setup_lengths(t_fmt *f, t_numfmt *n)
{
	int	is_zero;

	n->d_len = (int)ft_strlen(n->digits);
	is_zero = (n->d_len == 1 && n->digits[0] == '0');
	if (f->has_precision && f->precision == 0 && is_zero)
		n->d_len = 0;
	n->pre_len = 0;
	if (n->prefix)
		n->pre_len = (int)ft_strlen(n->prefix);
	n->zeros = 0;
	if (f->has_precision && f->precision > n->d_len)
		n->zeros = f->precision - n->d_len;
	n->total = n->d_len + n->zeros + n->pre_len;
	if (n->sign)
		n->total++;
	n->pad = 0;
	if (f->width > n->total)
		n->pad = f->width - n->total;
	if (f->has_precision || f->minus)
		f->zero = 0;
}

static int	ftpf_num_write_left(t_fmt *f, t_numfmt *n)
{
	if (!f->minus && n->pad > 0 && !f->zero)
		return (ftpf_putnchar(' ', n->pad));
	return (0);
}

static int	ftpf_num_write_zero_pad(t_fmt *f, t_numfmt *n)
{
	int	zeros;

	zeros = n->zeros;
	if (!f->minus && n->pad > 0 && f->zero)
	{
		zeros += n->pad;
		n->total += n->pad;
		n->pad = 0;
	}
	if (zeros <= 0)
		return (0);
	return (ftpf_putnchar('0', zeros));
}

static int	ftpf_num_write_right(t_fmt *f, t_numfmt *n)
{
	if (f->minus && n->pad > 0)
		return (ftpf_putnchar(' ', n->pad));
	return (0);
}

int	ftpf_num_print(t_fmt *f, char sign, const char *prefix, char *digits)
{
	t_numfmt	n;
	
	n.sign = sign;
	n.prefix = prefix;
	n.digits = digits;
	ftpf_num_setup_lengths(f, &n);
	if (ftpf_num_write_left(f, &n) < 0)
		return (-1);
	if (n.sign && write(1, &n.sign, 1) < 0)
		return (-1);
	if (n.pre_len > 0 && write(1, n.prefix, n.pre_len) < 0)
		return (-1);
	if (ftpf_num_write_zero_pad(f, &n) < 0)
		return (-1);
	if (n.d_len > 0 && write(1, n.digits, n.d_len) < 0)
		return (-1);
	if (ftpf_num_write_right(f, &n) < 0)
		return (-1);
	return (n.total + n.pad);
}
