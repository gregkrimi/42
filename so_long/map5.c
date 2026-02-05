#include "so_long.h"

/*
** copy_map
** ----------
** Crée une copie (deep copy) de la map du jeu.
** - Alloue un tableau de chaînes (char **)
** - Duplique chaque ligne avec ft_strdup
**
** Utile pour faire des tests (ex: flood fill) sans modifier g->map.
** Retourne NULL si une allocation échoue (et libère ce qui a déjà été alloué).
*/
char	**copy_map(t_game *g)
{
	char	**cpy;
	int		i;

	cpy = (char **)malloc(sizeof(char *) * g->height);
	if (cpy == NULL)
		return (NULL);
	i = 0;
	while (i < g->height)
	{
		cpy[i] = ft_strdup(g->map[i]);
		if (cpy[i] == NULL)
		{
			free_copy(cpy, i);
			return (NULL);
		}
		i++;
	}
	return (cpy);
}

/*
** walkable
** ----------
** Indique si une case est "marchable" pour le flood fill.
** Ici, on autorise :
** - '0' sol
** - 'C' collectible
** - 'E' sortie
** - 'P' joueur
** Retourne 1 si walkable, sinon 0.
*/
int	walkable(char c)
{
	if (c == '0' || c == 'C' || c == 'E' || c == 'P')
		return (1);
	return (0);
}

/*
** flood
** ----------
** Algorithme de flood fill (DFS récursif) sur une copie de map.
**
** Marque toutes les cases accessibles depuis (x, y) avec 'V' (visited).
** Le flood s'arrête si :
** - on sort des limites
** - la case est déjà visitée ('V')
** - la case n'est pas walkable (mur, etc.)
**
** Paramètres :
** cpy = map copiée à modifier
** w/h = largeur/hauteur de la map
** x/y = position de départ / position courante
*/
void	flood(char **cpy, int w, int h, int x, int y)
{
	if (x < 0 || y < 0 || x >= w || y >= h)
		return;
	if (cpy[y][x] == 'V')
		return;
	if (walkable(cpy[y][x]) == 0)
		return;
	cpy[y][x] = 'V';
	flood(cpy, w, h, x + 1, y);
	flood(cpy, w, h, x - 1, y);
	flood(cpy, w, h, x, y + 1);
	flood(cpy, w, h, x, y - 1);
}

/*
** is_unreachable_target
** ----------
** Vérifie si une case "cible" (collectible ou exit) est inaccessible
** après le flood fill.
**
** - Si g->map[i][j] est 'C' ou 'E' et que cpy[i][j] n'est pas 'V',
**   alors la cible n'a pas été atteinte → inaccessible.
**
** Retourne 1 si inaccessible, sinon 0.
*/
int	is_unreachable_target(t_game *g, char **cpy, int i, int j)
{
	if (g->map[i][j] == 'C' && cpy[i][j] != 'V')
		return (1);
	if (g->map[i][j] == 'E' && cpy[i][j] != 'V')
		return (1);
	return (0);
}

/*
** check_targets_reachable
** ----------
** Parcourt toute la map et vérifie que toutes les cibles sont atteignables
** (tous les 'C' et le 'E').
**
** Suppose que flood() a déjà été appelé et que cpy contient les 'V'.
**
** Retour :
** - 1 si au moins une cible est inaccessible
** - 0 si tout est atteignable
*/
int	check_targets_reachable(t_game *g, char **cpy)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			if (is_unreachable_target(g, cpy, i, j) == 1)
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
