#include "exemple.h"
#include "libft.h"
void    add(int count, ...)
{
    va_list args;
    int     sum;

    sum = 0;
    va_start(args, count);
    while (count > 0)
    {
        sum += va_arg(args, int);
        printf("\nsum = %d\n", sum);
        count--;
    }

}

int main(void)
{
    int a;
    char    *str = "Hello World";

    a = ft_strlen(str);
    printf("\na = %d\n", a);
    add(3, 1, 2, 3);
    return (0);
}