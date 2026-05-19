#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_memcmp()
**
** Role: comparer deux zones memoire.
** Fonction classique de libft.
**
** Exemple complet avec l'evolution des variables :
**   s1 = "abc", s2 = "abd", n = 3
**   i = 0 -> 'a' == 'a'
**   i = 1 -> 'b' == 'b'
**   i = 2 -> 'c' != 'd'
**   retourne 'c' - 'd', donc une valeur negative
*/
int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t	i;
	char	*str1;
	char	*str2;

	str1 = (char *)s1;
	str2 = (char *)s2;
	i = 0;
	while (i < n && str1[i] == str2[i])
		i++;
	if (i == n)
		return (0);
	return ((unsigned char)str1[i] - (unsigned char)str2[i]);
}
