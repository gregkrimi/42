#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_isalnum()
**
** Role: version libft de isalnum.
** Elle accepte lettres ou chiffres.
** Utilisee pour les noms de variables shell.
**
** Exemple complet avec l'evolution des variables :
**   c = 'A' -> ft_isalpha(c) vaut 1, retourne 1
**   c = '4' -> ft_isdigit(c) vaut 1, retourne 1
**   c = '_' -> les deux tests valent 0, retourne 0
*/
int	ft_isalnum(int c)
{
	if (ft_isalpha(c) == 1 || ft_isdigit(c) == 1)
	{
		return (1);
	}
	else
	{
		return (0);
	}
}
