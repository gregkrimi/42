#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_count_words()
**
** Role: compter les mots separes par un caractere.
** Fonction utilitaire pour split-like.
**
** Exemple complet avec l'evolution des variables :
**   s = "a:b", c = ':'
**   count = 0, inword = 0
**   'a' demarre un mot, count devient 1
**   ':' remet inword a 0
**   'b' demarre un mot, count devient 2
**   retourne 2
*/
int	ft_count_words(const char *s, char c)
{
	int	count;
	int	i;
	int	inword;

	count = 0;
	i = 0;
	inword = 0;
	while (s[i] != '\0')
	{
		if (s[i] == c)
			inword = 0;
		if (s[i] != c && inword == 0)
		{
			inword = 1;
			count++;
		}
		i++;
	}
	return (count);
}
