#include "libft.h"
/*
** ft_strtrim() retire les caracteres de set au debut et a la fin.
**
** Exemple complet avec l'evolution des variables :
**   s1 = "  hello  ", set = " "
**   start avance de 0 a 2
**   end recule de 9 a 7
**   copie s1[2] jusqu'a s1[6]
**   trimmed devient "hello"
**   retourne trimmed
*/
char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;
	size_t	i;
	char	*trimmed;

	if (s1 == NULL || set == NULL)
		return (NULL);
	start = 0;
	end = ft_strlen(s1);
	while (s1[start] != '\0' && ft_strchr(set, s1[start]))
		start++;
	while (end > start && ft_strchr(set, s1[end - 1]))
		end--;
	trimmed = malloc(sizeof(char) * (end - start + 1));
	if (trimmed == NULL)
		return (NULL);
	i = 0;
	while (start < end)
	{
		trimmed[i] = s1[start];
		i++;
		start++;
	}
	trimmed[i] = '\0';
	return (trimmed);
}
