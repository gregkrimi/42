#include "libft.h"

/*
** ft_is_valid_long() verifie que str est un nombre valide pour exit.
**
** Elle refuse :
**   - les strings non numeriques : "abc"
**   - les nombres trop grands : 9223372036854775808
**   - les nombres trop petits : -9223372036854775809
**
** Elle accepte :
**   - 0
**   - 42
**   - -1
**   - +255
**   - 9223372036854775807
**   - -9223372036854775808
**
** Important :
**   On compare avec une limite non signee pour pouvoir accepter
**   LLONG_MIN. Sa valeur absolue est 1 plus grande que LLONG_MAX.
*/
int	ft_is_valid_long(char *str)
{
	int					i;
	int					sign;
	unsigned long long	result;
	unsigned long long	limit;

	i = 0;
	sign = 1;
	result = 0;
	if (!str || str[0] == '\0')
		return (0);
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!str[i])
		return (0);
	if (sign == 1)
		limit = LLONG_MAX;
	else
		limit = (unsigned long long)LLONG_MAX + 1;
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
