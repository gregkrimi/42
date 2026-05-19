#include "libft.h"
/*
** LOGIQUE DE LA FONCTION num_length()
**
** Role: helper interne de ft_itoa.
** Il calcule combien de caracteres seront necessaires.
**
** Exemple complet avec l'evolution des variables :
**   n = -42
**   len = 1 pour le signe '-'
**   n / 10 donne -4, len devient 2
**   n / 10 donne 0, len devient 3
**   retourne 3
*/
static int	num_length(int n)
{
	int	len;

	len = 0;
	if (n == 0)
		return (1);
	if (n < 0)
		len++;
	while (n != 0)
	{
		n = n / 10;
		len++;
	}
	return (len);
}

/*
** ft_itoa() convertit un int en string malloc.
**
** Exemple complet avec l'evolution des variables :
**   n = -42
**   len = num_length(n), donc 3
**   nb devient 42 et char_number[0] = '-'
**   char_number[3] = '\0'
**   nb % 10 donne 2, place '2' a l'index 2
**   nb % 10 donne 4, place '4' a l'index 1
**   retourne "-42"
*/
char	*ft_itoa(int n)
{
	int				len;
	char			*char_number;
	unsigned int	nb;

	nb = n;
	len = num_length(n);
	char_number = NULL;
	char_number = malloc(sizeof(char) * len + 1);
	if (char_number == NULL)
		return (NULL);
	if (n == 0)
		char_number[0] = '0';
	if (n < 0)
	{
		nb = -n;
		char_number[0] = '-';
	}
	char_number[len] = '\0';
	while (nb > 0)
	{
		len--;
		char_number[len] = nb % 10 + '0';
		nb = nb / 10;
	}
	return (char_number);
}
