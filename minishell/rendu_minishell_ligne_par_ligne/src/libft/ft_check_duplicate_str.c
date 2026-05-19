#include "libft.h"
/*
** LOGIQUE DE LA FONCTION ft_check_duplicate()
**
** Role: detecter un doublon dans un tableau de strings.
** Fonction utilitaire.
**
** Exemple complet avec l'evolution des variables :
**   tab = ["1", "2", "1", NULL], start_index = 0
**   i = 0, j = 1 compare 1 et 2
**   j = 2 compare 1 et 1
**   ft_l_atoi donne deux fois 1
**   retourne 1 car un doublon est trouve
*/
int	ft_check_duplicate(char **tab, int start_index)
{
	int		i;
	int		j;

	i = start_index;
	while (tab[i])
	{
		j = i + 1;
		while (tab[j])
		{
			if (ft_l_atoi(tab[i]) == ft_l_atoi(tab[j]))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
