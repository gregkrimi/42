#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_isdigit()
**
** Role: version libft de isdigit.
** Elle retourne vrai si c est un chiffre ASCII.
** Utilisee pour parser les nombres et noms de variables.
**
** Exemple complet avec l'evolution des variables :
**   c = '7' -> entre '0' et '9', retourne 1
**   c = 'a' -> hors de l'intervalle, retourne 0
*/
int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
	{
		return (1);
	}
	else
		return (0);
}
