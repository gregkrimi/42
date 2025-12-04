#include "get_next_line.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*d;
	unsigned char	*s;

	if (dst == NULL && src == NULL)
		return (0);
	d = (unsigned char *)dst;
	s = (unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

char	*ft_strdup(const char *s1)
{
	size_t	len;
	char	*dup;

   	if (!s1)
    	return (NULL);
	len = ft_strlen(s1);
	dup = malloc((len + 1) * sizeof(char));
    if (!dup)
		return (NULL);
	
	ft_memcpy(dup, s1, len);
	dup[len] = '\0';
	return (dup);
}

int ft_strlen(const char *str)
{
    int i;

    i = 0;
    if (str == NULL)
        return (0);
    while (str[i] != '\0')
        i++;
    return (i);
}

int find_newline(char *str)
{
    int i;

    i = 0;
    if (!str)
        return (-1);
    while (str[i] && str[i] != '\n')
        i++;
    if (str[i] == '\n')
        return (i);
    return (-1);
}

void    cut_after_newline(char  **saved)
{
    int     pos;
    char    *new;

    pos = find_newline(*saved);
    if (pos == -1)
    {
        free(saved);
        saved = NULL;
        return;
    }
    pos++;
    new = malloc(sizeof(char) * ft_strlen(*saved + pos) + 1);
    if (!new)
    {
        free(saved);
        saved = NULL;
        return;
    }
    ft_memcpy(new, *saved + pos, ft_strlen(*saved + pos) + 1);
    free(*saved);
    *saved = new;
}


