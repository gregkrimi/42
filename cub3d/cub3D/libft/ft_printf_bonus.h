/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:12:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2025/11/20 22:12:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <stdarg.h>
# include "libft.h"

typedef struct s_fmt
{
	int		minus;
	int		zero;
	int		hash;
	int		space;
	int		plus;
	int		width;
	int		precision;
	int		has_precision;
	char	spec;
}	t_fmt;

typedef struct s_numfmt
{
	char		sign;
	const char	*prefix;
	char		*digits;
	int			d_len;
	int			pre_len;
	int			zeros;
	int			pad;
	int			total;
}	t_numfmt;

/* parsing */
void	ftpf_fmt_init(t_fmt *f);
void	ftpf_parse_flags(const char *s, int *i, t_fmt *f);
void	ftpf_parse_width(const char *s, int *i, t_fmt *f);
void	ftpf_parse_precision(const char *s, int *i, t_fmt *f);
int		ftpf_parse_format(const char *s, int *i, t_fmt *f);

/* utils */
int		ftpf_putnchar(char c, int n);
char	*ftpf_utoa_base(unsigned long n, const char *base);

/* generic number output */
int		ftpf_num_print(t_fmt *f, char sign,
			const char *prefix, char *digits);

/* char / str / % */
int		ftpf_print_char(t_fmt *f, char c);
int		ftpf_print_str(t_fmt *f, const char *s);
int		ftpf_print_percent(t_fmt *f);

/* numbers */
int		ftpf_print_signed(t_fmt *f, int n);
int		ftpf_print_unsigned(t_fmt *f, unsigned int n);
int		ftpf_print_hex(t_fmt *f, unsigned int n, int uppercase);
int		ftpf_print_ptr(t_fmt *f, void *ptr);

/* dispatch */
int		ftpf_print_conv(t_fmt *f, va_list ap);

#endif
