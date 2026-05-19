#include "libft.h"
/*
** ft_memcpy() copie n octets de src vers dst sans gerer le chevauchement.
**
** Exemple complet avec l'evolution des variables :
**   src = "abc", dst = "xxx", n = 2
**   d pointe sur dst, s pointe sur src
**   i = 0 -> d[0] = s[0], donc 'a'
**   i = 1 -> d[1] = s[1], donc 'b'
**   retourne dst, qui commence par "ab"
*/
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
