#include "so_long.h"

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
	while(line != NULL)
	{
		write(1, line, ft_strlen(line));
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}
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
	free (map);
	return (new_map);
}
int	load_map(t_game *g, char *path)
{
	int		fd;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return  (1);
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
int	check_walls(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->width)
	{
		if (g->map[0][i] != '1')
			return (1);
		i++;
	}
	i = 0;
	while (i < g->width)
	{
		if (g->map[g->height - 1][i] != '1')
			return (1);
		i++;
	}
	i = 0;
	while (i < g->height)
	{
		if (g->map[i][0] != '1')
			return (1);
		i++;
	}
	i = 0;
	while (i < g->height)
	{
		if (g->map[i][g->width - 1] != '1')
			return (1);
		i++;
	}
	return (0);
}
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
int	check_elements(t_game *g)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			if (is_valid_char(g->map[i][j]) == 0)
				return (1);
			if (g->map[i][j] == 'P')
			{
				g->nb_p += 1;
				g->player_x = j;
				g->player_y = i;
			}
			if (g->map[i][j] == 'E')
				g->nb_e += 1;
			if (g->map[i][j] == 'C')
				g->nb_c += 1;
			j++;
		}
		i++;
	}
	if (g->nb_p != 1)
		return (1);
	if (g->nb_e != 1)
		return (1);
	if (g->nb_c < 1)
		return (1);
	return (0);
}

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
			return(NULL);
		}
		i++;
	}
	return (cpy);
}

int walkable(char c)
{
    if (c == '0' || c == 'C' || c == 'E' || c == 'P')
        return (1);
    return (0);
}

void flood(char **cpy, int w, int h, int x, int y)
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


int	check_path(t_game *g)
{
	char	**cpy;
	int		i;
	int		j;

	cpy = copy_map(g);
	if (!cpy)
		return(1);
	flood(cpy, g->width, g->height, g->player_x, g->player_y);
	print_map_copy(cpy, g->height); // a delete affichage
	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			if (g->map[i][j] == 'C' && cpy[i][j] != 'V')
			{
				free_copy(cpy, g->height);
				return (1);
			}
			if (g->map[i][j] == 'E' && cpy[i][j] != 'V')
			{
				free_copy(cpy, g->height);
				return (1);
			}
			j++;
		}
		i++;
	}
	free_copy(cpy, g->height);
	return (0);
}
void	print_map_copy(char **map, int h)
{
	int	i;

	i = 0;
	while (i < h)
	{
		ft_printf("%s\n", map[i]);
		i++;
	}
	ft_printf("\n\n");
}
// exit kill the program // return kill only the function or the program in the return is in the main
int	close_game(t_game *g)
{
	if (g->img_wall) mlx_destroy_image(g->mlx, g->img_wall);
	if (g->img_floor) mlx_destroy_image(g->mlx, g->img_floor);
	if (g->img_player) mlx_destroy_image(g->mlx, g->img_player);
	if (g->img_collect) mlx_destroy_image(g->mlx, g->img_collect);
	if (g->img_exit) mlx_destroy_image(g->mlx, g->img_exit);
	if (g->win != NULL)
		mlx_destroy_window(g->mlx, g->win);
	#ifdef __linux__
		if(g->mlx != NULL)
			mlx_destroy_display(g->mlx);
	#endif
	if (g->mlx != NULL)
		free(g->mlx);
	free_map(g);
	exit(0);
}


// 17 = fermeture de fenetre , croix rouge
// 2 =  key pressed      1L << 0 =  du clavier     donc au final key pressed du clavier
int	start_mlx(t_game *g)
{
	g->mlx = mlx_init();
	if (g->mlx == NULL)
		return (1);
	g->win = mlx_new_window(g->mlx, g->width * TILE, g->height * TILE, "so_long");
	if (g->win == NULL)
		return (1);
	load_img(g);
	render_map(g);
	mlx_hook(g->win, 17, 0, close_game, g);
	mlx_hook(g->win, 2, 1L << 0, handle_key, g);
	mlx_loop(g->mlx);
	return (0);
}
void	load_img(t_game *g)
{
	g->img_w = 0;
	g->img_h = 0;

	g->img_wall = mlx_xpm_file_to_image(g->mlx, "assets/wall.xpm", &g->img_w, &g->img_h);
	g->img_floor = mlx_xpm_file_to_image(g->mlx, "assets/floor.xpm", &g->img_w, &g->img_h);
	g->img_player = mlx_xpm_file_to_image(g->mlx, "assets/player.xpm", &g->img_w, &g->img_h);
	g->img_collect = mlx_xpm_file_to_image(g->mlx, "assets/collect.xpm", &g->img_w, &g->img_h);
	g->img_exit = mlx_xpm_file_to_image(g->mlx, "assets/exit.xpm", &g->img_w, &g->img_h);

	if (!g->img_wall || !g->img_floor || !g->img_player || !g->img_collect || !g->img_exit)
	{
    	ft_printf("Error\nXPM load failed\n");
    	close_game(g);
	}
}
