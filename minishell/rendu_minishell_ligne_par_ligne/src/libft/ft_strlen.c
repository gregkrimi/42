#include "libft.h"
#include "stddef.h"
/*
** LOGIQUE DE LA FONCTION ft_strlen()
**
** Role: compter les caracteres avant le \0 final.
** Indispensable pour allouer, comparer ou ecrire des strings.
**
** Exemple complet avec l'evolution des variables :
**   s = "abc"
**   i = 0 -> s[0] = 'a', i devient 1
**   i = 1 -> s[1] = 'b', i devient 2
**   i = 2 -> s[2] = 'c', i devient 3
**   s[3] = '\0', retourne 3
*/
size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
	{
		i++;
	}
	return (i);
}
