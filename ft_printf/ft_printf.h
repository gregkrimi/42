#ifndef FT_PRINTF_H
#   define FT_PRINTF_H

# include <stdio.h>
# include <stdarg.h>
# include "libft.h"
# include <unistd.h>
# include <limits.h>
int FtPrintChar(char c);
int ft_printf(const char *, ...);
int FtPrintUnknow(char c);
int	FtPrintNumber(int n);
int	FtPrintString(char *str);
int	FtPrintUnsignInt(unsigned int n);
int	FtPrintHex(unsigned long n, char spec);
#endif