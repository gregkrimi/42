#include "libft.h"
/*
** ft_memchr() cherche un octet dans une zone memoire.
**
** Exemple complet avec l'evolution des variables :
**   s = "abc", c = 'b', n = 3
**   ptr pointe sur s, cc = 'b'
**   i = 0 -> ptr[0] = 'a', pas trouve
**   i = 1 -> ptr[1] = 'b', retourne &ptr[1]
*/
void	*ft_memchr(const void *s, int c, size_t n)
{
	char	cc;
	size_t	i;
	char	*ptr;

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
