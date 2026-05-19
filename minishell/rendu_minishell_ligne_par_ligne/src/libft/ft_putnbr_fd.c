#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_putnbr_fd()
**
** Role: ecrire un nombre sur un fd.
** Fonction classique de libft.
**
** Exemple complet avec l'evolution des variables :
**   n = -42
**   ecrit '-' puis n devient 42
**   n >= 10, appelle ft_putnbr_fd(4, fd)
**   ecrit ensuite '2'
**   la sortie devient "-42"
*/
void	ft_putnbr_fd(int n, int fd)
{
	char	c;

	if (n == -2147483648)
	{
		write(fd, "-2147483648", 11);
		return ;
	}
	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	if (n >= 10)
	{
		ft_putnbr_fd(n / 10, fd);
	}
	c = n % 10 + '0';
	write(fd, &c, 1);
}
