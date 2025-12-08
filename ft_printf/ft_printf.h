#ifndef FT_PRINTF_H
#   define FT_PRINTF_H

#include <stdio.h>
#include <stdarg.h>
#include "libft.h"
#include <unistd.h>
int FtPrintChar(char c);
int ft_printf(const char *, ...);
int FtPrintUnknow(char c);
#endif