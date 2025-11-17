#include "libft.h"

void *ft_memchr(const void *s, int c, size_t n)
{
	char cc;
	size_t i;
	char *ptr;

	ptr = (char *)s;
	cc = (char)c;
	i = 0;
	while (i < n)
	{
		if (ptr[i] == cc)
			return ((void *)&ptr[i]);
		i++;
	}
	return (NULL);
}