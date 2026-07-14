/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_parse.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:16:57 by nlouis-a          #+#    #+#             */
/*   Updated: 2025/11/20 22:16:57 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	ftpf_fmt_init(t_fmt *f)
{
	f->minus = 0;
	f->zero = 0;
	f->hash = 0;
	f->space = 0;
	f->plus = 0;
	f->width = 0;
	f->precision = 0;
	f->has_precision = 0;
	f->spec = 0;
}

void	ftpf_parse_flags(const char *s, int *i, t_fmt *f)
{
	while (s[*i] == '-' || s[*i] == '0' || s[*i] == '#'
		|| s[*i] == ' ' || s[*i] == '+')
	{
		if (s[*i] == '-')
			f->minus = 1;
		else if (s[*i] == '0')
			f->zero = 1;
		else if (s[*i] == '#')
			f->hash = 1;
		else if (s[*i] == ' ')
			f->space = 1;
		else if (s[*i] == '+')
			f->plus = 1;
		(*i)++;
	}
}

void	ftpf_parse_width(const char *s, int *i, t_fmt *f)
{
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		f->width = f->width * 10 + (s[*i] - '0');
		(*i)++;
	}
}

void	ftpf_parse_precision(const char *s, int *i, t_fmt *f)
{
	if (s[*i] != '.')
		return ;
	f->has_precision = 1;
	f->precision = 0;
	(*i)++;
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		f->precision = f->precision * 10 + (s[*i] - '0');
		(*i)++;
	}
}

int	ftpf_parse_format(const char *s, int *i, t_fmt *f)
{
	ftpf_fmt_init(f);
	ftpf_parse_flags(s, i, f);
	ftpf_parse_width(s, i, f);
	ftpf_parse_precision(s, i, f);
	f->spec = s[*i];
	if (f->plus)
		f->space = 0;
	if (f->minus)
		f->zero = 0;
	if (f->spec == 's' || f->spec == 'c' || f->spec == '%')
		f->zero = 0;
	if (!f->spec)
		return (0);
	(*i)++;
	return (1);
}
