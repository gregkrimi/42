/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_hex_ptr.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:22:22 by nlouis-a          #+#    #+#             */
/*   Updated: 2025/11/20 22:22:22 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static void	ftpf_set_hex_base(int uppercase, char **base)
{
	if (uppercase)
		*base = "0123456789ABCDEF";
	else
		*base = "0123456789abcdef";
}

static const char	*ftpf_get_hex_prefix(t_fmt *f, unsigned int n, int U_case)
{
	if (!f->hash || n == 0)
		return (NULL);
	if (U_case)
		return ("0X");
	return ("0x");
}

int	ftpf_print_hex(t_fmt *f, unsigned int n, int uppercase)
{
	char		*base;
	char		*digits;
	const char	*prefix;
	int			res;

	ftpf_set_hex_base(uppercase, &base);
	digits = ftpf_utoa_base((unsigned long)n, base);
	if (!digits)
		return (-1);
	prefix = ftpf_get_hex_prefix(f, n, uppercase);
	res = ftpf_num_print(f, 0, prefix, digits);
	free(digits);
	return (res);
}

int	ftpf_print_ptr(t_fmt *f, void *ptr)
{
	unsigned long	addr;
	char			*digits;
	int				res;

	if (!ptr)
		return (ftpf_print_str(f, "(nil)"));
	addr = (unsigned long)ptr;
	digits = ftpf_utoa_base(addr, "0123456789abcdef");
	if (!digits)
		return (-1);
	res = ftpf_num_print(f, 0, "0x", digits);
	free(digits);
	return (res);
}
