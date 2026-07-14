/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_str.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:19:20 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/02/09 05:10:04 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ftpf_write_str_body(t_fmt *f, const char *s, int len, int pad)
{
	int	res;
	res = 0;
	
	if (!f->minus && pad > 0)
	{
		res = ftpf_putnchar(' ', pad);
		if (res < 0)
			return (-1);
	}
	if (len > 0 && write(1, s, len) < 0)
		return (-1);
	if (f->minus && pad > 0)
	{
		if (ftpf_putnchar(' ', pad) < 0)
			return (-1);
		res += pad;
	}
	return (res + len);
}

int	ftpf_print_str(t_fmt *f, const char *s)
{
	int	len;
	int	pad;

	if (!s)
		s = "(null)";
	len = (int)ft_strlen(s);
	if (f->has_precision && f->precision < len)
		len = f->precision;
	pad = 0;
	if (f->width > len)
		pad = f->width - len;
	return (ftpf_write_str_body(f, s, len, pad));
}
