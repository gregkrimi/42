#include <stdio.h>
#include <stdlib.h>

void print_tab(int *tab, int n);
int    is_safe(int *tab, int col, int row);

void    solve(int *tab, int col, int n)
{
    int row;

    row = 0;
    if (col == n)
    {
        print_tab(tab, n);
        return ;
    }
    while (row < n)
    {
        if (is_safe(tab, col, row))
        {
            tab[col] = row;
            solve(tab, col + 1, n);
        }
        row++;
    }
}

int ft_abs(int n)
{
    if (n < 0)
        return (-n);
    return (n);
}

int    is_safe(int *tab, int col, int row)
{
    int  i;

    i = 0;
    while (i < col)
    {
        if (tab[i] == row)
            return (0);
        if (ft_abs(i - col) == ft_abs(tab[i] - row))
            return (0);
        i++;
    }
    return (1);
}

void print_tab(int *tab, int n)
{
    int i;

    i = 0;
    while (i < n - 1)
    {
        fprintf(stdout,"%d ", tab[i]);
        i++;
    }
    fprintf(stdout,"%d\n", tab[i]);
}

int main(int argc, char **argv)
{
    int len;
    //int *tab;
    
    if (argc != 2)
    {
        return (1);
    }
    len = (int)atoi(argv[1]);
    if (len <= 0)
        return (0);
    int tab[len];
    //tab = malloc(sizeof(*n / int) * n);
    // tab[0] = 1;
    // tab[1] = 3;
    // fprintf(stdout, "%d\n", is_safe(tab, 2, 0));
    // fprintf(stdout, "%d\n", is_safe(tab, 2, 1));
    // fprintf(stdout, "%d\n", is_safe(tab, 2, 2));
    //print_tab(tab, n);
    solve(tab, 0, len);
    //free(tab);
    return (0);
}