#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_strlcat()
**
** Role: concatener dans un buffer de taille connue.
** Retourne la taille que la string aurait eue sans troncature.
**
** Exemple complet avec l'evolution des variables :
**   dst = "ab", src = "cd", dstsize = 5
**   len_dst = 2, len_src = 2
**   len_available = 5 - 2 - 1, donc 2
**   copie "cd" apres "ab"
**   dst devient "abcd"
**   retourne 4
*/
size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	len_dst;
	size_t	len_src;
	size_t	len_available;

	len_dst = ft_strlen(dst);
	len_src = ft_strlen(src);
	if (dstsize <= len_dst)
		return (dstsize + len_src);
	len_available = dstsize - len_dst - 1;
	if (len_available >= len_src)
		len_available = len_src;
	ft_memcpy(dst + len_dst, src, len_available);
	dst[len_dst + len_available] = '\0';
	return (len_dst + len_src);
}
