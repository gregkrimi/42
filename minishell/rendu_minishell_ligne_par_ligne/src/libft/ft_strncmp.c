#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_strncmp()
**
** Role: comparer deux strings sur n caracteres.
** Utilisee pour reconnaitre builtins et variables.
**
** Exemple complet avec l'evolution des variables :
**   s1 = "echo", s2 = "env", n = 3
**   i = 0 -> 'e' == 'e', i devient 1
**   i = 1 -> 'c' != 'n'
**   retourne 'c' - 'n', donc une valeur negative
**
**   si les n caracteres sont egaux, retourne 0.
*/
int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && s1[i] != '\0' && s1[i] == s2[i])
	{
		i++;
	}
	if (i == n)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
