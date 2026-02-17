#include "so_long.h"

/*
** is_valid_char
** -------------
** Vérifie si un caractère de la map fait partie des caractères autorisés.
** Caractères valides :
** '0' sol, '1' mur, 'P' joueur, 'E' sortie, 'C' collectible
**
** Retourne 1 si valide, sinon 0.
*/
int	is_valid_char(char c)
{
	if (c == '0')
		return (1);
	if (c == '1')
		return (1);
	if (c == 'P')
		return (1);
	if (c == 'E')
		return (1);
	if (c == 'C')
		return (1);
	return (0);
}

/*
** scan_map
** --------
** Parcourt toute la map et met à jour les compteurs du jeu :
** - nombre de joueurs (P)
** - nombre de sorties (E)
** - nombre de collectibles (C)
**
** Utilise update_counts() pour :
** - vérifier que chaque caractère est valide
** - incrémenter les compteurs correspondants
** - enregistrer la position du joueur
**
** Retour :
** - 1 si erreur (caractère invalide ou update_counts échoue)
** - 0 si tout est OK
*/
int	scan_map(t_game *g)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			if (update_counts(g, i, j) != 0)
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

/*
** update_counts
** -------------
** Analyse une case de la map à la position (i, j).
** - Vérifie si le caractère est valide
** - Met à jour les compteurs nb_p / nb_e / nb_c
** - Si c'est le joueur 'P', enregistre aussi sa position (player_x, player_y)
**
** Retour :
** - 1 si caractère invalide
** - 0 si OK
*/
int	update_counts(t_game *g, int i, int j)
{
	char	c;

	c = g->map[i][j];
	if (is_valid_char(c) == 0)
	{
		ft_printf("Error\nInvalid character in map\n");
		return (1);
	}
	if (c == 'P')
	{
		g->nb_p += 1;
		g->player_x = j;
		g->player_y = i;
	}
	else if (c == 'E')
		g->nb_e += 1;
	else if (c == 'C')
		g->nb_c += 1;
	return (0);
}

/*
** check_counts
** ------------
** Vérifie que la map respecte les contraintes du sujet :
** - exactement 1 joueur (P)
** - exactement 1 sortie (E)
** - au moins 1 collectible (C)
**
** Affiche un message d'erreur explicite si une condition n'est pas respectée.
**
** Retour :
** - 1 si erreur
** - 0 si OK
*/
int	check_counts(t_game *g)
{
	if (g->nb_p != 1)
	{
		ft_printf("Error\nOnly 1 Player Please !\n");
		return (1);
	}
	if (g->nb_e != 1)
	{
		ft_printf("Error\nOnly 1 Exit Please !\n");
		return (1);
	}
	if (g->nb_c < 1)
	{
		ft_printf("Error\n 1 or more Collectible Please !\n");
		return (1);
	}
	return (0);
}

/*
** free_copy
** ---------
** Libère une map copiée (char **).
**
** Paramètres :
** cpy = tableau de lignes (char **)
** h   = nombre de lignes à libérer (utile si allocation partielle)
**
** - Libère chaque ligne de 0 à h-1
** - Puis libère le tableau cpy lui-même
*/
void	free_copy(char **cpy, int h)
{
	int	i;

	if (cpy == NULL)
		return ;
	i = 0;
	while (i < h)
	{
		free(cpy[i]);
		i++;
	}
	free(cpy);
}
