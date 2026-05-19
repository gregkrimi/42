#include "libft.h"
/*
** ft_substr() extrait une partie de string dans une nouvelle string.
**
** Exemple complet avec l'evolution des variables :
**   s = "hello", start = 1, len = 3
**   s_len = 5
**   substr = malloc(4)
**   i = 0 -> substr[0] = s[1], donc 'e'
**   i = 1 -> substr[1] = s[2], donc 'l'
**   i = 2 -> substr[2] = s[3], donc 'l'
**   substr[3] = '\0', retourne "ell"
*/
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*substr;
	size_t	i;
	size_t	s_len;

	if (s == NULL)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		return (ft_strdup(""));
	if (len > ft_strlen(s + start))
		len = ft_strlen(s + start);
	substr = malloc(sizeof(char) * (len + 1));
	if (substr == NULL)
		return (NULL);
	i = 0;
	while (i < len && s[start + i] != '\0')
	{
		substr[i] = s[start + i];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}
