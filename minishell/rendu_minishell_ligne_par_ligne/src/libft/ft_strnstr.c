#include "libft.h"
/*
** ft_strnstr() cherche needle dans haystack, limite a len caracteres.
**
** Exemple complet avec l'evolution des variables :
**   haystack = "hello", needle = "ll", len = 5
**   i avance jusqu'a 2
**   j = 0 -> haystack[2] == needle[0], donc 'l'
**   j = 1 -> haystack[3] == needle[1], donc 'l'
**   needle[j + 1] vaut '\0', retourne haystack + 2
*/
char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	size_t	i;
	size_t	j;

	i = 0;
	if (needle[i] == '\0')
		return ((char *)haystack);
	while (haystack[i] != '\0' && i < len)
	{
		j = 0;
		while (haystack[i + j] == needle[j] && (i + j) < len)
		{
			if (needle[j + 1] == '\0')
				return ((char *)(haystack + i));
			j++;
		}
		i++;
	}
	return (NULL);
}
