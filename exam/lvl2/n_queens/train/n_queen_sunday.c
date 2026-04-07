#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int ft_abs(int n)
{
    if (n < 0)
        return (-n);
    return (n);
}

int ft_is_safe(int *tab, int col, int row)
{
    int i;

    if (!tab)
        return (1);
    i = 0;
    while (i < col)
    {
        if (tab[i] == row)
            return (1);
        if (ft_abs(tab[i] - row) == ft_abs(col - i))
            return (1);
        i++;
    }
    return (0);
}

void    ft_print_tab(int *tab, int n)
{
    int i;

    if (n <= 0)
        return ;
    i = 0;
    while (i < n - 1)
    {
        fprintf(stdout, "%d ", tab[i]);
        i++;
    }
    fprintf(stdout, "%d", tab[i]);
}

void    ft_solve(int *tab, int col, int n)
{
    int row;

    row = 0;
    if (col == n)
    {
        ft_print_tab(tab, n);
        fprintf(stdout, "\n");
        return ;
    }
    while (row < n)
    {
        if (ft_is_safe(tab, col, row) == 0)
        {
            tab[col] = row;
            ft_solve(tab, col + 1, n);
        }
        row++;
    }
}

int main(int argc, char **argv)
{
    int n;
    int *tab;

    if (argc != 2)
        return (1);
    n = atoi(argv[1]);
    if (n <= 0)
        return (1);

    tab = malloc(sizeof(*tab)  * n);
    if (!tab)
        return (1);
    ft_solve(tab, 0, n);
    free(tab);
    return (0);
}
