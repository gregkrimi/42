#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_putchar_fd()
**
** Role: ecrire un caractere sur un fd.
** Utilisee pour stdout ou stderr.
**
** Exemple complet avec l'evolution des variables :
**   c = 'A', fd = 2
**   write(fd, &c, 1)
**     ecrit A sur stderr
*/
void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}
