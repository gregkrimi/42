#include "get_next_line.h"

int main(void)
{
    char    *str;

    str = malloc(ft_strlen("Hello\n How AreYou ?") + 1);
    ft_memcpy(str, "Hello\n How AreYou ?", ft_strlen("Hello\n How AreYou ?") + 1);


    printf("\nMAIN\n");
    cut_after_newline(&str);
    printf("\n%s\n", str);
}