#include "libft.h"
/*
** Ici void * peut pointer vers n'importe quel type de variable.
** On le caste en unsigned char * pour traiter la zone memoire octet par
** octet. Si on castait en int *, on avancerait par blocs de plusieurs octets,
** ce qui ne correspondrait pas au comportement attendu de bzero.
*/
/*
** LOGIQUE DE LA FONCTION ft_bzero()
**
** Role: mettre une zone memoire a zero.
** Utile pour initialiser proprement des buffers.
**
** Exemple complet avec l'evolution des variables :
**   s pointe sur trois octets ['a', 'b', 'c']
**   n = 2
**   ptr = (unsigned char *)s
**   i = 0 -> ptr[0] devient 0
**   i = 1 -> ptr[1] devient 0
**   le troisieme octet reste 'c'
*/
void	ft_bzero(void *s, size_t n)
{
	unsigned char	*ptr;
	size_t			i;

	ptr = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		ptr[i] = 0;
		i++;
	}
}
