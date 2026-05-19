#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_tolower()
**
** Role: convertir une majuscule ASCII en minuscule.
** Laisse les autres caracteres inchanges.
**
** Exemple complet avec l'evolution des variables :
**   c = 'A' -> retourne 'A' + 32, donc 'a'
**   c = 'a' -> pas une majuscule, retourne 'a'
*/
int	ft_tolower(int c)
{
	if (c >= 'A' && c <= 'Z')
		return (c + 32);
	return (c);
}
