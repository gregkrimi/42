/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 14:00:38 by gpelmard          #+#    #+#             */
/*   Updated: 2026/01/08 17:22:14 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_mem_adress(void *ptr)
{
	unsigned long	n_mem_adress;
	int				count;

	count = 0;
	if (!ptr)
	{
		write(1, "(nil)", 5);
		return (5);
	}
	n_mem_adress = (unsigned long)ptr;
	write(1, "0x", 2);
	count += 2;
	count += ft_print_hex(n_mem_adress, 'x');
	return (count);
}

int	ft_print_hex(unsigned long n, char spec)
{
	int		count;
	char	*base;
	char	*u_pper_base;
	char	c;

	count = 0;
	base = "0123456789abcdef";
	u_pper_base = "0123456789ABCDEF";
	if (n >= 16)
		count += ft_print_hex(n / 16, spec);
	if (spec == 'x')
		c = base[n % 16];
	else if (spec == 'X')
		c = u_pper_base[n % 16];
	write(1, &c, 1);
	count++;
	return (count);
}

static int	if_format_is_found(char spec, va_list *args)
{
	if (spec == 'c')
		return (ft_print_char(va_arg(*args, int)));
	else if (spec == '%')
		return (ft_print_char('%'));
	else if (spec == 'd' || spec == 'i')
		return (ft_print_number(va_arg(*args, int)));
	else if (spec == 's')
		return (ft_print_string(va_arg(*args, char *)));
	else if (spec == 'u')
		return (ft_print_unsign_int(va_arg(*args, unsigned int)));
	else if (spec == 'x' || spec == 'X')
		return (ft_print_hex(va_arg(*args, unsigned int), spec));
	else if (spec == 'p')
		return (ft_print_mem_adress(va_arg(*args, void *)));
	else
		return (ft_print_unknow(spec));
}

int	ft_printf(const char *str, ...)
{
	int		count;
	int		i;
	va_list	args;

	va_start(args, str);
	count = 0;
	i = 0;
	if (!str)
		return (-1);
	while (str[i])
	{
		if (str[i] == '%' && str[i + 1] != '\0')
		{
			i++;
			count += if_format_is_found(str[i], &args);
			i++;
			continue ;
		}
		ft_print_char(str[i]);
		count++;
		i++;
	}
	va_end(args);
	return (count);
}
