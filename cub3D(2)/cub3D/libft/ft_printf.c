/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 16:30:13 by nlouis-a          #+#    #+#             */
/*   Updated: 2025/11/20 16:30:13 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ftpf_handle_format(const char *fmt, int *i, va_list ap)
{
	t_fmt	f;
	int		res;

	(*i)++;
	if (!fmt[*i])
		return (0);
	if (!ftpf_parse_format(fmt, i, &f))
		return (0);
	res = ftpf_print_conv(&f, ap);
	return (res);
}

static int	ftpf_write_char(char c)
{
	if (write(1, &c, 1) < 0)
		return (-1);
	return (1);
}

static int	ftpf_step(const char *fmt, int *i, va_list ap)
{
	if (fmt[*i] == '%' && fmt[*i + 1])
		return (ftpf_handle_format(fmt, i, ap));
	return (ftpf_write_char(fmt[(*i)++]));
}

static int	ftpf_process(const char *fmt, va_list ap)
{
	int	i;
	int	count;
	int	res;

	i = 0;
	count = 0;
	while (fmt[i])
	{
		res = ftpf_step(fmt, &i, ap);
		if (res < 0)
			return (-1);
		count += res;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		res;

	if (!format)
		return (-1);
	va_start(ap, format);
	res = ftpf_process(format, ap);
	va_end(ap);
	return (res);
}
