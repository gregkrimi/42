#include "libft.h"
/*
** ft_strjoin() concatene deux strings dans une nouvelle string malloc.
**
** Exemple complet avec l'evolution des variables :
**   s1 = "ab", s2 = "cd"
**   len1 = 2, len2 = 2
**   joined = malloc(5)
**   copie "ab" au debut de joined
**   copie "cd" a partir de joined + len1
**   joined[4] = '\0', retourne "abcd"
*/
char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len1;
	size_t	len2;
	char	*joined;

	if (s1 == NULL || s2 == NULL)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	joined = malloc(sizeof(char) * (len1 + len2 + 1));
	if (joined == NULL)
		return (NULL);
	ft_memcpy(joined, s1, len1);
	ft_memcpy(joined + len1, s2, len2);
	joined[len1 + len2] = '\0';
	return (joined);
}
