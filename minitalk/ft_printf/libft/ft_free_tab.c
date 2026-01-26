#include "libft.h"

void ft_free_tab(char **tab)
{
    int i = 0;
    if (!tab)
        return;
    while (tab[i])
        free(tab[i++]);
    free(tab);
}