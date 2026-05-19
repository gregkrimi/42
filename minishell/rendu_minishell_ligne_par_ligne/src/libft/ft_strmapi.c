#include "libft.h"
/*
** ft_strmapi() cree une nouvelle string en appliquant f a chaque caractere.
**
** Exemple complet avec l'evolution des variables :
**   s = "ab"
**   f transforme chaque caractere en majuscule
**   new = malloc(3)
**   i = 0 -> new[0] = f(0, 'a'), donc 'A'
**   i = 1 -> new[1] = f(1, 'b'), donc 'B'
**   new[2] = '\0', retourne "AB"
*/
char	*ft_strmapi(const char *s, char (*f)(unsigned int, char))
{
	char			*new;
	unsigned int	i;

	i = 0;
	if (s == NULL || f == NULL)
		return (NULL);
	new = malloc(sizeof(char) * ft_strlen(s) + 1);
	if (new == NULL)
		return (NULL);
	while (s[i] != '\0')
	{
		new[i] = f(i, s[i]);
		i++;
	}
	new[i] = '\0';
	return (new);
}
