#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_putstr_fd()
**
** Role: ecrire une string sur un fd.
** Utilisee pour messages et erreurs.
**
** Exemple complet avec l'evolution des variables :
**   s = "abc", fd = 1
**   i = 0 -> ecrit 'a'
**   i = 1 -> ecrit 'b'
**   i = 2 -> ecrit 'c'
**   s[3] vaut '\0', la boucle s'arrete
*/
void	ft_putstr_fd(char *s, int fd)
{
	size_t	i;

	i = 0;
	if (s == NULL)
		return ;
	while (s[i] != '\0')
	{
		write(fd, &s[i], 1);
		i++;
	}
}
