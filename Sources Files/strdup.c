#include "libft.h"

char	*ft_strdup(const char *s1)
{
	size_t len;
	char *dup;

	len = ft_strlen(s1);
	dup = malloc((len + 1) * sizeof(char));
	if (dup == NULL)
		return (NULL);
	ft_memcpy(dup, s1, len);
	dup[len] = '\0';
	return (dup);
}