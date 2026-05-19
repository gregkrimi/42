#include "libft.h"
/*
** ft_calloc() alloue count * size octets et les met a zero.
**
** Exemple complet avec l'evolution des variables :
**   count = 3, size = sizeof(char)
**   total_size = 3
**   ptr = malloc(3)
**   ft_memset(ptr, 0, total_size)
**     les 3 octets valent maintenant 0
**   retourne ptr
*/
void	*ft_calloc(size_t count, size_t size)
{
	void	*ptr;
	size_t	total_size;

	total_size = count * size;
	ptr = malloc(total_size);
	if (ptr == NULL)
		return (NULL);
	ft_memset(ptr, 0, total_size);
	return (ptr);
}
