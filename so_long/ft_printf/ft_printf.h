/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 14:00:03 by gpelmard          #+#    #+#             */
/*   Updated: 2026/01/06 14:00:20 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "libft/libft.h"
# include <limits.h>
# include <stdarg.h>
# include <stdio.h>
# include <unistd.h>

int	ft_print_char(char c);
int	ft_printf(const char *str, ...);
int	ft_print_unknow(char c);
int	ft_print_number(int n);
int	ft_print_string(char *str);
int	ft_print_unsign_int(unsigned int n);
int	ft_print_hex(unsigned long n, char spec);
#endif