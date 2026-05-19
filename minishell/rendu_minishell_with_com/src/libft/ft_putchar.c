#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_putchar()
**
** Role: ecrire un caractere sur stdout.
** Petite fonction utilitaire.
**
** Exemple complet avec l'evolution des variables :
**   c = 'A'
**   write(1, &c, 1)
**     ecrit A sur stdout
*/
void	ft_putchar(char c)
{
	write(1, &c, 1);
}
