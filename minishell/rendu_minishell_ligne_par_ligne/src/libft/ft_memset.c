#include "libft.h"
/*
** ft_memset() remplit n octets avec la valeur c.
**
** Exemple complet avec l'evolution des variables :
**   s pointe sur un buffer "abc"
**   c = 'x', n = 2
**   ptr = (unsigned char *)s
**   i = 0 -> ptr[0] devient 'x'
**   i = 1 -> ptr[1] devient 'x'
**   retourne s, le buffer vaut "xxc"
*/
void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*ptr;

	i = 0;
	ptr = (unsigned char *)s;
	while (i < n)
	{
		ptr[i] = (unsigned char)c;
		i++;
	}
	return (s);
}
