#include "so_long.h"



/*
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
*/




int	check_path(t_game *g)
{
	char	**cpy;
	int		ret;

	cpy = copy_map(g);
	if (!cpy)
		return (1);
	flood(cpy, g->width, g->height, g->player_x, g->player_y);
	ret = check_targets_reachable(g, cpy);
	free_copy(cpy, g->height);
	return (ret);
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
