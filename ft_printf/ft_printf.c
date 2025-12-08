#include "ft_printf.h"
int IfFormatIsFound(char spec, va_list args)
{
    if (spec == 'c')
    {
        ft_putchar(va_arg(args, int));
        return (1);
    }
    else if (spec == '%')
    {
        ft_putchar('%');
        return (1);
    }
    else
    {
        ft_putchar('%');
        ft_putchar(spec);
        return (2);
    }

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
            continue;
        }
        if (str[i])
        {
            ft_putchar(str[i]);
            count++;
        }
        i++;
    }
    return (count);

}