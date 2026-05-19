#include "libft.h"
/*
** LOGIQUE DE LA FONCTION is_space()
**
** Role: reconnaitre les espaces ASCII acceptes par atoi.
** Permet de sauter les blancs au debut du nombre.
**
** Exemple complet avec l'evolution des variables :
**   c = ' ' -> retourne 1
**   c = '\n' -> retourne 1
**   c = '-' -> retourne 0
*/
static int	is_space(char c)
{
	if (c == ' ' || c == '\n' || c == '\t' || c == '\v' || c == '\f'
		|| c == '\r')
		return (1);
	return (0);
}

/*
** LOGIQUE DE LA FONCTION ft_l_atoi()
**
** Role: convertir une string en long.
** Utilisee par exit apres validation avec ft_is_valid_long.
**
** Exemple complet avec l'evolution des variables :
**   str = "-42"
**   sign = 1 puis devient -1
**   i avance sur '4'
**   result = 0 -> 4 -> 42
**   retourne result * sign, donc -42
*/
long	ft_l_atoi(const char *str)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	sign = 1;
	result = 0;
	if (!str)
		return (0);
	while (is_space(str[i]) == 1)
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result * sign);
}
