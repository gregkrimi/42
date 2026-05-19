#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_putendl_fd()
**
** Role: ecrire une string puis un retour ligne sur un fd.
** Fonction classique de libft.
**
** Exemple complet avec l'evolution des variables :
**   s = "abc", fd = 1
**   ecrit a, b, c avec la boucle
**   puis write(fd, "\n", 1)
**   la sortie devient "abc\n"
*/
void	ft_putendl_fd(char *s, int fd)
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
	write(fd, "\n", 1);
}
