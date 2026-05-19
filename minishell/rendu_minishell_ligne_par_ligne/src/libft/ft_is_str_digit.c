#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_is_str_digit()
**
** Role: verifier si une string ne contient que des chiffres.
** Utile pour validations numeriques simples.
**
** Exemple complet avec l'evolution des variables :
**   str = "-42"
**   i = 0, voit '-' et avance a 1
**   '4' puis '2' sont des chiffres
**   fin de string, retourne 1
**
**   str = "4a"
**   'a' n'est pas un chiffre, retourne 0
*/
int	ft_is_str_digit(char *str)
{
	size_t	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}
