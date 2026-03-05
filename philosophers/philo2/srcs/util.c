#include "philo.h"

size_t ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	print_error(const char *msg)
{
	write(2, "Error: ", 7);
	write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
	return (1);
}

int	is_positive_number(const char *s)
{
	int	i;

	i = 0;
	if (!s || s[0] == '\0')
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}
/*
On veut vérifier que:
val * 10 + digit <= LONG_MAX

On réarrange:
val <= (LONG_MAX - digit) / 10

Donc si:
val > (LONG_MAX - digit) / 10         ca va overflow */      
int	ft_atol(const char *s, long *out)
{
	int		i;
	long	val;
	int		digit;

	if (!is_positive_number(s))
		return (1);
	i = 0;
	val = 0;
	while (s[i])
	{
		digit = s[i] - '0';
		if (val > (LONG_MAX - digit) / 10 )
			return (1);
		val = val * 10 + digit;
		i++; 
	}
	*out = val;
	return (0);
}
