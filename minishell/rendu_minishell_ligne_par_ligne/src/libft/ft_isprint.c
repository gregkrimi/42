#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_isprint()
**
** Role: tester si un caractere ASCII est imprimable.
** Fonction classique de libft.
**
** Exemple complet avec l'evolution des variables :
**   c = 'A' -> code 65, entre 32 et 126, retourne 1
**   c = '\n' -> code 10, non imprimable, retourne 0
*/
int	ft_isprint(int c)
{
	if (c >= 32 && c <= 126)
	{
		return (1);
	}
	else
		return (0);
}
