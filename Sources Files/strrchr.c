#include "libft.h"

char *ft_strrchr(const char *s, int c)
{
	char cc;
	size_t i;
	char *last_occurrence;

	i = 0;
	last_occurrence = NULL;
	cc = (char)c;
	while(s[i] != '\0')
	{
		if (s[i] == cc)
			last_occurrence = (char *)&s[i];
		i++;
	}	
	if (cc == '\0')
		return ((char *)&s[i]);
	return (last_occurrence);	
	
}