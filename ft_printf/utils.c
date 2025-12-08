#include "ft_printf.h"

int FtPrintChar(char c)
{
    write(1, &c, 1);
    return (1);
}

int FtPrintUnknow(char c)
{
    write(1, "%", 1);
    write(1, &c, 1);
    return (2);
}