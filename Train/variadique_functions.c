#include "exemple.h"
void add(int count, ...)
{
    va_list args;
    int sum;

    sum = 0;
    va_start(args, count);
    while (count > 0)
    {
        sum += va_arg(args, int);
        printf("\n sum = %d\n", sum);
        count--;
    }
    va_end(args);
}
int main(void)
{
    add(3, 10, 11, 12);
    return (0);
}