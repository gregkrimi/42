/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_dispatch.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:23:05 by nlouis-a          #+#    #+#             */
/*   Updated: 2025/11/20 22:23:05 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ftpf_print_conv(t_fmt *f, va_list ap)
{
	if (f->spec == 'c')
		return (ftpf_print_char(f, (char)va_arg(ap, int)));
	if (f->spec == 's')
		return (ftpf_print_str(f, va_arg(ap, char *)));
	if (f->spec == 'p')
		return (ftpf_print_ptr(f, va_arg(ap, void *)));
	if (f->spec == 'd' || f->spec == 'i')
		return (ftpf_print_signed(f, va_arg(ap, int)));
	if (f->spec == 'u')
		return (ftpf_print_unsigned(f, va_arg(ap, unsigned int)));
	if (f->spec == 'x')
		return (ftpf_print_hex(f, va_arg(ap, unsigned int), 0));
	if (f->spec == 'X')
		return (ftpf_print_hex(f, va_arg(ap, unsigned int), 1));
	if (f->spec == '%')
		return (ftpf_print_percent(f));
	return (0);
}
