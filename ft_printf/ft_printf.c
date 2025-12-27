#include "ft_printf.h"
int	FtPrintMemAdress(void *ptr)
{
	unsigned long	NMemAdress;
	int	count;

	count = 0;
	if (!ptr)
	{
		write(1, "(nil)", 5);
		return (5);
	}
	NMemAdress = (unsigned long)ptr;
	write(1, "0x", 2);
	count += 2;
	count += FtPrintHex(NMemAdress, 'x');
	return (count);
}

int	FtPrintHex(unsigned long n, char spec)
{
	int				count;
	char			*base;
	char			*UpperBase;
	char			c;

	count = 0;
	base = "0123456789abcdef";
	UpperBase = "0123456789ABCDEF";
	if (n >= 16)
		count += FtPrintHex(n / 16, spec);
	if (spec == 'x')
		c = base[n % 16];
	else if (spec == 'X')
		c = UpperBase[n % 16];
	else
	 	c = base[n % 16];
	write (1, &c, 1);
	count++;
	return (count);
}

static int IfFormatIsFound(char spec, va_list *args)
{
    if (spec == 'c')
        return (FtPrintChar(va_arg(*args, int)));
    else if (spec == '%')
       return (FtPrintChar('%'));
	else if (spec == 'd' || spec == 'i')
		return (FtPrintNumber(va_arg(*args, int)));
	else if (spec == 's')
		return (FtPrintString(va_arg(*args, char*)));
	else if (spec == 'u')
		return (FtPrintUnsignInt(va_arg(*args, unsigned int)));
	else if (spec == 'x' || spec == 'X')
		return (FtPrintHex(va_arg(*args, unsigned int), spec));
	else if (spec == 'p')
		return (FtPrintMemAdress(va_arg(*args, void*)));
    else
        return (FtPrintUnknow(spec));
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
            count += IfFormatIsFound(str[i], &args);
            i++;
            continue;
        }
        FtPrintChar(str[i]);
        count++;
        i++;
    }
    va_end(args);
    return (count);
}
