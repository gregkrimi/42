#include "libft.h"
/*
** ft_strrchr() cherche la derniere occurrence de c dans s.
**
** Exemple complet avec l'evolution des variables :
**   s = "abca", c = 'a'
**   last_occurrence = NULL
**   i = 0 trouve 'a', last_occurrence = &s[0]
**   i = 3 trouve 'a', last_occurrence = &s[3]
**   fin de string, retourne &s[3]
*/
char	*ft_strrchr(const char *s, int c)
{
	char	cc;
	size_t	i;
	char	*last_occurrence;

	i = 0;
	last_occurrence = NULL;
	cc = (char)c;
	while (s[i] != '\0')
	{
		if (s[i] == cc)
			last_occurrence = (char *)&s[i];
		i++;
	}
	if (cc == '\0')
		return ((char *)&s[i]);
	return (last_occurrence);
}
