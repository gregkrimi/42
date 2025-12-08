#include "ft_printf.h"
int IfFormatIsFound(char spec, va_list args)
{
    if (spec == 'c')
    {
        ft_putchar(va_arg(args, int));
        return (1);
    }
    return (0);

}

int ft_printf(const char *str, ...)
{
    int count;
    int i;
    va_list args;

    va_start(args, str);

    count = 0;
    i = 0;
    while (str[i])
    {
        if (str[i] == '%' && str[i + 1] != '\0')
        {
            i++;
            count += IfFormatIsFound(str[i], args);
            i++;
            ; 
        }
        ft_putchar(str[i]); 
        i++;
    }
    return (count);

}