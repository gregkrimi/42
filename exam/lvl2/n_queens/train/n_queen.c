#include <stdio.h>
#include <stdlib.h>

size_t  ft_strlen(char *str)
{
    size_t  i;

    i = 0;
    while (str[i])
    {
        i++;
    }
    return (i);
}

void    ft_print_tab(int *tab, int len)
{
    int i;

    i = 0;
    while (i < len - 1)
    {
        fprintf(stdout, "%d ", tab[i]);
        i++;
    }
    fprintf(stdout, "%d", tab[i]);
}

int ft_abs(int n)
{
    if (n < 0)
        return (-n);
    return (n);
}

int ft_is_safe(int *tab, int col, int row)
{
    int i;

    i = 0;
    while (i < col)
    {
        if (tab[i] == row)
            return (0);
        if (ft_abs(tab[i] - row) == ft_abs(i - col))
            return (0);
        i++;
    }
    return (1);
}

void    ft_solve(int *tab, int col, int len)
{
    int row;

    row = 0;
    if (col == len)
    {
        ft_print_tab(tab, len);
        fprintf(stdout, "\n");
        return ;
    }
    while (row < len)
    {
        if (ft_is_safe(tab, col, row))
        {
            tab[col] = row;
            ft_solve(tab, col + 1, len); 
        }
        row++;
    }

}


int main(int argc, char ** argv)
{
    int  len;

    if (argc != 2)
        return (1);
    len = atoi(argv[1]);
    if (len <= 0)
        return (0);
    int tab[len];
    ft_solve(tab, 0, len);
    return (0);
}