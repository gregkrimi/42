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
