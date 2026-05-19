#include "libft.h"
/*
** ft_memmove() copie n octets en gerant les zones qui se chevauchent.
**
** Exemple complet avec l'evolution des variables :
**   buffer = "abcde"
**   dst = buffer + 1, src = buffer, n = 3
**   comme dst > src, la copie se fait depuis la fin
**   d[2] = s[2] -> 'c'
**   d[1] = s[1] -> 'b'
**   d[0] = s[0] -> 'a'
**   buffer commence ensuite par "aabc"
*/
void	*ft_memmove(void *dst, const void *src, size_t n)
{
	unsigned char	*d;
	unsigned char	*s;
	size_t			i;

	d = (unsigned char *)dst;
	s = (unsigned char *)src;
	i = 0;
	if (dst == NULL && src == NULL)
		return (NULL);
	if (dst < src)
	{
		while (i < n)
		{
			d[i] = s[i];
			i++;
		}
	}
	else
	{
		i = n;
		while (i-- > 0)
			d[i] = s[i];
	}
	return (dst);
}
