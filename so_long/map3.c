#include "so_long.h"

/*
** print_map_file
** --------------
** Ouvre le fichier de map et affiche son contenu brut sur la sortie standard.
** Sert surtout pour debug : vérifier que le fichier est bien lu.
**
** - Ouvre le fichier en lecture (O_RDONLY)
** - Lit ligne par ligne avec get_next_line
** - Écrit chaque ligne telle quelle puis la free
** - Ferme le fichier à la fin
*/
void	print_map_file(char *path)
{
	int		fd;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		ft_putstr_fd("Error\nCannot open file\n", 2);
		return ;
	}
	line = get_next_line(fd);
	while (line != NULL)
	{
		write(1, line, ft_strlen(line));
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}

/*
** remove_newline
** --------------
** Supprime le '\n' final d'une ligne (si présent) en le remplaçant par '\0'.
** Utile car get_next_line renvoie généralement une ligne terminée par '\n'.
**
** Exemple :
** "11101\n" -> "11101\0"
*/
void	remove_newline(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == '\n')
		{
			s[i] = '\0';
			return ;
		}
		i++;
	}
}

/*
** push_line
** ---------
** Ajoute une ligne à la map (tableau dynamique de char *).
**
** - Alloue un nouveau tableau (count + 2) :
**   * count lignes existantes
**   * +1 nouvelle ligne
**   * +1 NULL de fin
** - Copie les anciens pointeurs (sans dupliquer les strings)
** - Place la nouvelle ligne à l'index count
** - Met le NULL de terminaison
** - Free l'ancien tableau (mais PAS les lignes)
**
** Retourne le nouveau tableau, ou NULL si malloc échoue.
*/
char	**push_line(char **map, char *line, int count)
{
	char	**new_map;
	int		i;

	new_map = malloc(sizeof(char *) * (count + 2));
	if (!new_map)
		return (NULL);
	i = 0;
	while (i < count)
	{
		new_map[i] = map[i];
		i++;
	}
	new_map[count] = line;
	new_map[count + 1] = NULL;
	free(map);
	return (new_map);
}

/*
** load_map
** --------
** Charge une map depuis un fichier et la stocke dans g->map.
**
** Fonctionnement :
** - Ouvre le fichier
** - Lit chaque ligne avec get_next_line
** - Enlève le '\n' de fin (remove_newline)
** - Ajoute la ligne dans g->map via push_line
** - Incrémente g->height à chaque ligne ajoutée
** - Ferme le fichier
** - Définit g->width à partir de la première ligne (si la map n'est pas vide)
**
** Retour :
** - 0 si OK
** - 1 si erreur (open échoue ou allocation échoue)
*/
int	load_map(t_game *g, char *path)
{
	int		fd;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		remove_newline(line);
		g->map = push_line(g->map, line, g->height);
		if (!g->map)
			return (1);
		g->height++;
		line = get_next_line(fd);
	}
	close(fd);
	if (g->height > 0)
		g->width = ft_strlen(g->map[0]);
	return (0);
}

/*
** print_map
** ---------
** Affiche la map chargée (g->map) ligne par ligne, puis affiche
** ses dimensions (width, height).
** Utile pour debug après load_map.
*/
void	print_map(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->height)
	{
		ft_printf("%s\n", g->map[i]);
		i++;
	}
	ft_printf("width=%d height=%d\n", g->width, g->height);
}
