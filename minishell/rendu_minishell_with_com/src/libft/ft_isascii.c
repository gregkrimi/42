#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_isascii()
**
** Role: tester si un caractere est dans la table ASCII.
** Fonction classique de libft.
**
** Exemple complet avec l'evolution des variables :
**   c = 65 -> entre 0 et 127, retourne 1
**   c = 200 -> hors de l'intervalle ASCII, retourne 0
*/
int	ft_isascii(int c)
{
	if (c >= 0 && c <= 127)
		return (1);
	else
		return (0);
}
