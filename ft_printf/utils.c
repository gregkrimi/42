#include "ft_printf.h"

int	FtPrintChar(char c)
{
    write(1, &c, 1);
    return (1);
}

int	FtPrintUnknow(char c)
{
    write(1, "%", 1);
    write(1, &c, 1);
    return (2);
}

int	FtPrintNumber(int n)
{
	int		count;
    long			bign;
	char			c;

	count = 0;
    bign = n;
    if (bign < 0)
    {
        write(1, "-", 1);
        bign *= -1;
        count++; 
    }
	if (bign >= 10)
    	count += FtPrintNumber(bign / 10);
	c = bign % 10 + '0';
	write(1, &c, 1);
	count++;
	return (count); 
}