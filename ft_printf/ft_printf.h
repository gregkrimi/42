#ifndef FT_PRINTF_H
#   define FT_PRINTF_H

# include <stdio.h>
# include <stdarg.h>
# include "libft.h"
# include <unistd.h>
# include <limits.h>
int ft_print_char(char c);
int ft_printf(const char *, ...);
int ft_urint_unknow(char c);
int	ft_print_number(int n);
int	ft_print_string(char *str);
int	ft_print_unsign_int(unsigned int n);
int	ft_print_hex(unsigned long n, char spec);
#endif