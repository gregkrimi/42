#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_free_tab()
**
** Role: liberer un tableau de strings termine par NULL.
** Utilisee pour shell.env et tableaux temporaires.
**
** Exemple complet avec l'evolution des variables :
**   tab = ["A=1", "B=2", NULL]
**   i = 0 -> free(tab[0])
**   i = 1 -> free(tab[1])
**   tab[2] vaut NULL, la boucle s'arrete
**   free(tab)
*/
void	ft_free_tab(char **tab)
{
	int		i;

	i = 0;
	if (!tab)
		return ;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}
