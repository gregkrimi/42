#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_striteri()
**
** Role: appliquer une fonction a chaque caractere d une string existante.
** Fonction classique de libft.
**
** Exemple complet avec l'evolution des variables :
**   s = "ab"
**   f modifie le caractere pointe en majuscule
**   i = 0 -> f(0, &s[0]) transforme a en A
**   i = 1 -> f(1, &s[1]) transforme b en B
**   s devient "AB"
*/
void	ft_striteri(char *s, void (*f)(unsigned int, char *))
{
	unsigned int	i;

	if (s == NULL || f == NULL)
		return ;
	i = 0;
	while (s[i] != '\0')
	{
		f(i, &s[i]);
		i++;
	}
}
