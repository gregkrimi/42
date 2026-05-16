#include "libft.h"
/*
** read_long_sign() lit le signe optionnel et avance l'index.
**
** Exemple :
**   "-42" retourne -1 et place i sur le premier chiffre.
*/
static int	read_long_sign(char *str, int *i)
{
	int	sign;

	sign = 1;
	if (str[*i] == '+' || str[*i] == '-')
	{
		if (str[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

/*
** long_limit() donne la limite positive selon le signe.
**
** Pourquoi deux limites ?
** LONG_MAX vaut 9223372036854775807.
** LONG_MIN descend jusqu'a -9223372036854775808, donc la valeur absolue
** autorisee est plus grande de 1 pour un nombre negatif.
*/
static unsigned long long	long_limit(int sign)
{
	if (sign == 1)
		return (LLONG_MAX);
	return ((unsigned long long)LLONG_MAX + 1);
}

/*
** check_long_digits() valide les chiffres et le depassement.
**
** On verifie le depassement avant de faire result * 10 + digit.
** Comme ca, on ne provoque pas d'overflow pendant la verification.
**
** Exemple :
**   "9223372036854775808" est refuse pour un nombre positif.
*/
static int	check_long_digits(char *str, int i, unsigned long long limit)
{
	unsigned long long	result;

	result = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		if (result > (limit - (str[i] - '0')) / 10)
			return (0);
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (1);
}

/*
** ft_is_valid_long() verifie que str est un nombre valide pour exit.
**
** Pourquoi pour exit ?
** Le builtin exit doit accepter un argument numerique dans la limite d'un
** long. Si l'argument depasse cette limite, bash affiche :
**   numeric argument required
*/
int	ft_is_valid_long(char *str)
{
	int					i;
	int					sign;
	unsigned long long	limit;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	sign = read_long_sign(str, &i);
	if (!str[i])
		return (0);
	limit = long_limit(sign);
	return (check_long_digits(str, i, limit));
}
