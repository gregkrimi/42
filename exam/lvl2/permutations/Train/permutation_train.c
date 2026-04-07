#include <unistd.h>
#include <stdio.h>

size_t  str_len(char *str)
{
    size_t  i;

    i = 0;
    while (str[i])
    {
        i++;
    }
    return (i);
}

void    ft_copy_str(char *dest, char *src)
{
    size_t  i;

    i = 0;
    while (src[i])
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}
char    *ft_sort_needle(char *needle, size_t needle_len)
{
    size_t  i;
    size_t  j;
    char    tmp;

    i = 0;
    if (needle_len <= 0)
        return (NULL);
    while (i < needle_len)
    {
        j = i + 1;
        while (j < needle_len)
        {
            if (needle[j] < needle[i])
            {
                tmp = needle[i];
                needle[i] = needle[j];
                needle[j] = tmp;
            }
            j++;
        }
        i++;
    }
    return (needle);
}


void    ft_permutations(char *sorted_needle, size_t needle_len, size_t *used, size_t index, char * perm)
{
    size_t  i;

    i = 0;
    if (index == needle_len)
    {
        write(STDOUT_FILENO, perm, needle_len);
        write(STDOUT_FILENO, "\n", 1);
        return ;
    }
    while (i < needle_len)
    {
        if (used[i] == 0)
        {
            used[i] = 1;
            perm[index] = sorted_needle[i];
            ft_permutations(sorted_needle, needle_len, used, index + 1, perm);
            used[i] = 0;
        }
        i++;
    }
}
void    ft_fill_used(size_t *used, size_t needle_len)
{
    size_t  i;

    i = 0;
    while(i < needle_len)
    {
        used[i] = 0;
        i++;
    }
}
int main(int argc, char **argv)
{
    size_t  needle_len;
    char    *needle;

    if (argc != 2)
        return (1);
    needle = argv[1];
    needle_len = str_len(needle);
    if (needle_len <= 0)
        return (0);

    char    sorted_needle[needle_len + 1];
    size_t    used[needle_len + 1];
    char    perm[needle_len];

    ft_fill_used(used, needle_len);
    ft_copy_str(sorted_needle, needle);
    ft_sort_needle(sorted_needle, needle_len);
    ft_permutations(sorted_needle, needle_len, used, 0, perm);
    return (0);
}