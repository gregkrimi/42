#include "libft.h"
/*
** ft_strdup() duplique une string dans une nouvelle zone malloc.
**
** Exemple complet avec l'evolution des variables :
**   s1 = "abc"
**   len = ft_strlen(s1), donc 3
**   dup = malloc(4)
**   ft_memcpy(dup, s1, len) copie a, b, c
**   dup[3] = '\0'
**   retourne dup, qui contient "abc"
*/
char	*ft_strdup(const char *s1)
{
	size_t	len;
	char	*dup;

	len = ft_strlen(s1);
	dup = malloc((len + 1) * sizeof(char));
	if (dup == NULL)
		return (NULL);
	ft_memcpy(dup, s1, len);
	dup[len] = '\0';
	return (dup);
}
