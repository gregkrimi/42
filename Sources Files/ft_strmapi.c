#include "libft.h"

char *ft_strmapi(const char *s, char (*f)(unsigned int, char))
{
	char	*new;
	size_t	i;

	i = 0;
	if (s == NULL || f == NULL)
		return NULL;
	new = ft_strlen(s + 1);
	while(s[i] != '\0')
	{
		new[i] = f(i, s[i]);
		i++;
	}
	new[i] = '\0';
	return (new);
}
