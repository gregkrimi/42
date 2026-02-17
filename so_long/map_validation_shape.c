#include "so_long.h"

/*
** free_map
** --------
** Libère la map stockée dans g->map.
** - Free chaque ligne (char *)
** - Puis free le tableau de pointeurs (char **)
**
** Suppose que g->height correspond au nombre de lignes allouées.
*/
void	free_map(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->height)
	{
		free(g->map[i]);
		i++;
	}
	free(g->map);
}

/*
** check_rectangle
** --------------
** Vérifie que la map est rectangulaire :
** toutes les lignes doivent avoir exactement g->width caractères.
**
** Retour :
** - 1 si la map n'est pas rectangulaire (et affiche une erreur)
** - 0 si OK
*/
int	check_rectangle(t_game *g)
{
	int	i;
	int	len;

	i = 0;
	while (i < g->height)
	{
		len = ft_strlen(g->map[i]);
		if (len != g->width)
		{
			ft_printf("Error\nMap is not rectangular\n");
			return (1);
		}
		i++;
	}
	return (0);
}

/*
** check_row
** ---------
** Vérifie qu'une ligne complète est composée uniquement de murs ('1').
** Utilisé pour tester la première et la dernière ligne de la map.
**
** row   = ligne à vérifier
** width = nombre de caractères à vérifier
**
** Retour :
** - 1 si une case n'est pas '1'
** - 0 si tout est '1'
*/
int	check_row(char *row, int width)
{
	int	i;

	i = 0;
	while (i < width)
	{
		if (row[i] != '1')
			return (1);
		i++;
	}
	return (0);
}

/*
** check_cols
** ----------
** Vérifie que les bords gauche et droit de la map sont des murs ('1')
** pour chaque ligne.
**
** Retour :
** - 1 si un mur manque sur une des colonnes (gauche/droite)
** - 0 si OK
*/
int	check_cols(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->height)
	{
		if (g->map[i][0] != '1')
			return (1);
		if (g->map[i][g->width - 1] != '1')
			return (1);
		i++;
	}
	return (0);
}

/*
** check_walls
** -----------
** Vérifie que la map est bien fermée par des murs :
** - première ligne : tous '1'
** - dernière ligne : tous '1'
** - première et dernière colonne : '1' partout
**
** Retour :
** - 1 si la map n'est pas fermée
** - 0 si OK
*/
int	check_walls(t_game *g)
{
	if (check_row(g->map[0], g->width)
		|| check_row(g->map[g->height - 1], g->width)
		|| check_cols(g))
	{
		ft_printf("Error\nMap is not enclosed by walls\n");
		return (1);
	}
	return (0);
}
