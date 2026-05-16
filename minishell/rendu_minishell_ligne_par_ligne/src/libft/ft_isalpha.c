#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_isalpha()
**
** Role: version libft de isalpha.
** Elle retourne vrai si c est une lettre ASCII.
** Utilisee notamment pour valider les noms de variables.
**
** Exemple complet avec l'evolution des variables :
**   c = 'A' -> entre 'A' et 'Z', retourne 1
**   c = 'z' -> entre 'a' et 'z', retourne 1
**   c = '1' -> aucune condition ne correspond, retourne 0
*/
int	ft_isalpha(int c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
	{
		return (1);
	}
	else
	{
		return (0);
	}
}
