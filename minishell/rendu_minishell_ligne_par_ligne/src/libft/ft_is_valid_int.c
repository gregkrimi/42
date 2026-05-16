#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_is_valid_int()
**
** Role: verifier si un long rentre dans un int.
** Fonction utilitaire libft.
**
** Exemple complet avec l'evolution des variables :
**   nb = 42 -> entre INT_MIN et INT_MAX, retourne 1
**   nb = 2147483648 -> trop grand pour int, retourne 0
*/
int	ft_is_valid_int(long nb)
{
	if (nb >= INT_MIN && nb <= INT_MAX)
		return (1);
	return (0);
}
