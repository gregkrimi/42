#include "libft.h"
/*
** ft_strchr() cherche la premiere occurrence de c dans s.
**
** Exemple complet avec l'evolution des variables :
**   s = "abc", c = 'b'
**   cc = 'b', i = 0
**   s[0] = 'a' -> pas trouve, i devient 1
**   s[1] = 'b' -> retourne l'adresse de s[1]
**
**   avec c = '\0', retourne l'adresse du \0 final.
*/
char	*ft_strchr(const char *s, int c)
{
	char	cc;
	size_t	i;

	i = 0;
	cc = (char)c;
	while (s[i] != '\0')
	{
		if (s[i] == cc)
			return ((char *)&s[i]);
		i++;
	}
	if (cc == '\0')
		return ((char *)&s[i]);
	return (NULL);
}
