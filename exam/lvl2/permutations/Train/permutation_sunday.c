#include <stdio.h>

size_t  ft_strlen(char *str)
{
    size_t  i;

    if (!str || str[0] == '\0')
        return (0);
    i = 0;
    while (str[i])
    {
        i++;
    }
    return (i);
}

int    ft_copy_str(char *dest, char *src)
{
    size_t  i;

    i = 0;
    if (!src || src[i] == '\0')
        return (1);
    while (src[i])
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return (0);
}

int ft_sort_str(char *str)
{
    size_t  i;
    size_t  j;
    char    tmp;

    if (!str || str[0] == '\0')
        return (1);
    i = 0;
    while (str[i])
    {
        j = i + 1;
        while (str[j])
        {
            if (str[j] < str[i])
            {
                tmp = str[i];
                str[i] = str[j];
                str[j] = tmp;
            }
            j++;
        }
        i++;
    }
    return (0);
}

int ft_put_x_in_tab(size_t x, size_t *tab, size_t tab_len)
{
    size_t  i;

    if (!tab)
        return (1);
    i = 0;
    while (i < tab_len)
    {
        tab[i] = x;
        i++;
    }
    return (0);
}

int ft_permutations(char *letters, size_t *used, char *perm, size_t needle_len, size_t index)
{
    size_t  i;

    i = 0;
    if (index == needle_len)
    {
        perm[needle_len] = '\0';
        puts(perm);
        return(0);
    }
    while (i < needle_len)
    {
        if (used[i] == 0)
        {
            used[i] = 1;
            perm[index] = letters[i];
            ft_permutations(letters, used, perm, needle_len, index + 1);
            used[i] = 0;
        }
        i++;
    }
    return (0);
}

int main(int argc, char **argv)
{
    char    *needle;
    size_t  needle_len;
    
    if (argc != 2)
        return (1);
    needle = argv[1];
    needle_len = ft_strlen(needle);
    if (needle_len == 0)
        return (1);

    char sorted_needle[needle_len + 1];
    ft_copy_str(sorted_needle, needle);
    ft_sort_str(sorted_needle);
    
    size_t  used[needle_len];
    ft_put_x_in_tab(0, used, needle_len);

    char    perm[needle_len + 1];
    ft_permutations(sorted_needle, used, perm, needle_len, 0);

    return (0);
}
