#include "so_long.h"

/*
** remove_newline
** --------------
** get_next_line renvoie souvent des lignes avec '\n' a la fin.
** Cette fonction coupe ce '\n' pour garder une ligne de map propre.
**
** Exemple:
** "11101\n" devient "11101"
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
** Ajoute une nouvelle ligne dans le tableau dynamique g->map.
** On alloue un nouveau tableau, on recopie les anciens pointeurs,
** on ajoute la nouvelle ligne, puis on free l'ancien tableau.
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
** append_loaded_line
** ------------------
** Traite une ligne lue depuis le fichier:
** - retire le '\n'
** - l'ajoute dans la map
** - met a jour la hauteur
**
** Cette fonction est locale (static) car elle sert seulement a load_map.
*/
static int	append_loaded_line(t_game *g, char *line, int fd)
{
	char	**new_map;

	remove_newline(line);
	new_map = push_line(g->map, line, g->height);
	if (!new_map)
	{
		ft_printf("Error\nMemory allocation failed while loading map\n");
		free(line);
		close(fd);
		return (1);
	}
	g->map = new_map;
	g->height++;
	return (0);
}

/*
** load_map
** --------
** Lit le fichier .ber complet et construit g->map.
** A la fin:
** - g->height contient le nombre de lignes
** - g->width contient la largeur de la 1ere ligne
**
** Retour:
** - 0 si tout s'est bien passe
** - 1 en cas d'erreur (open, malloc, map vide)
*/
int	load_map(t_game *g, char *path)
{
	int		fd;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (ft_printf("Error\nCannot open map file\n"), 1);
	line = get_next_line(fd);
	while (line)
	{
		if (append_loaded_line(g, line, fd) != 0)
			return (1);
		line = get_next_line(fd);
	}
	close(fd);
	if (g->height == 0)
		return (ft_printf("Error\nMap is empty\n"), 1);
	g->width = ft_strlen(g->map[0]);
	return (0);
}
