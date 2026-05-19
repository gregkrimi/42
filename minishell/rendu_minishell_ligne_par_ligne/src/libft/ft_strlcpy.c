#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_strlcpy()
**
** Role: copier une string dans un buffer de taille connue.
** Retourne la taille de src pour detecter une troncature.
**
** Exemple complet avec l'evolution des variables :
**   src = "hello", dstsize = 4
**   len_src = 5
**   copie dstsize - 1 caracteres: h, e, l
**   dst[3] = '\0'
**   dst contient "hel"
**   retourne 5, la taille totale de src
*/
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	len_src;

	len_src = ft_strlen(src);
	if (dstsize == 0)
		return (len_src);
	if (src == NULL)
		return (0);
	if (dstsize > len_src)
	{
		ft_memcpy(dst, src, len_src);
		dst[len_src] = '\0';
	}
	else
	{
		ft_memcpy(dst, src, dstsize - 1);
		dst[dstsize - 1] = '\0';
	}
	return (len_src);
}
