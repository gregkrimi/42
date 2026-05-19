#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_toupper()
**
** Role: convertir une minuscule ASCII en majuscule.
** Laisse les autres caracteres inchanges.
**
** Exemple complet avec l'evolution des variables :
**   c = 'a' -> retourne 'a' - 32, donc 'A'
**   c = 'A' -> pas une minuscule, retourne 'A'
*/
int	ft_toupper(int c)
{
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}
