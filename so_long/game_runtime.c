/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_runtime.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:21:50 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 14:21:51 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** check_path
** ----------
** Checks that all map objectives are reachable from the player.
**
** Method:
** - Copy the map (copy_map) so we do not modify g->map
** - Run a flood fill from the player position
** - Then verify that all 'C' and the 'E' were visited ('V')
** - Free the copy before returning the result
**
** Return:
** - 1 on error (malloc/copy) OR if at least one target is unreachable
** - 0 if everything is reachable
*/
int	check_path(t_game *g)
{
	char	**cpy;
	int		ret;
	t_flood	f;

	cpy = copy_map(g);
	if (!cpy)
	{
		ft_printf("Error\nMemory allocation failed\n");
		return (1);
	}
	f.cpy = cpy;
	f.w = g->width;
	f.h = g->height;
	flood(&f, g->player_x, g->player_y);
	ret = check_targets_reachable(g, cpy);
	if (ret != 0)
		ft_printf("Error\nNo valid path to all collectibles and exit\n");
	free_copy(cpy, g->height);
	return (ret);
}

/*
** print_map_copy
** -------------
** Prints a map (char **) line by line.
** Mainly for debug, for example to see the map after flood fill.
**
** map = array of lines
** h   = number of lines to print
*/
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

/*
** close_game
** ----------
** Cleanly closes the game and frees all MLX resources + the map.
**
** - Destroys images if they exist
** - Destroys the window
** - Destroys the MLX display (mlx_destroy_display)
** - Frees the mlx pointer
** - Frees the map (free_map)
** - Exits the program with exit(0)
**
** Note: exit() stops the whole program (not just the function).
*/
int	close_game(t_game *g)
{
	if (g->img_wall)
		mlx_destroy_image(g->mlx, g->img_wall);
	if (g->img_floor)
		mlx_destroy_image(g->mlx, g->img_floor);
	if (g->img_player)
		mlx_destroy_image(g->mlx, g->img_player);
	if (g->img_collect)
		mlx_destroy_image(g->mlx, g->img_collect);
	if (g->img_exit)
		mlx_destroy_image(g->mlx, g->img_exit);
	if (g->win != NULL)
		mlx_destroy_window(g->mlx, g->win);
	if (g->mlx != NULL)
		mlx_destroy_display(g->mlx);
	if (g->mlx != NULL)
		free(g->mlx);
	free_map(g);
	exit(0);
}

/*
** start_mlx
** ---------
** Initializes MLX and starts the main game loop.
**
** Steps:
** - Initialize the MLX connection (mlx_init)
** - Create the window (mlx_new_window) using width/height in tiles
** - Load XPM images (load_img)
** - Draw the map once (render_map)
** - Add hooks:
**   * event 17: window close (red cross) -> close_game
**   * event 2 : key press -> handle_key
** - Start the infinite MLX loop (mlx_loop)
**
** Return:
** - 1 if an init fails
** - 0 otherwise (in practice, mlx_loop does not return while the game runs)
*/
int	start_mlx(t_game *g)
{
	g->mlx = mlx_init();
	if (g->mlx == NULL)
		return (1);
	g->win = mlx_new_window(g->mlx, g->width * TILE, g->height * TILE,
			"so_long");
	if (g->win == NULL)
		return (1);
	load_img(g);
	render_map(g);
	mlx_hook(g->win, 17, 0, close_game, g);
	mlx_hook(g->win, 2, 1L << 0, handle_key, g);
	mlx_loop(g->mlx);
	return (0);
}

/*
** load_img
** --------
** Loads all XPM images needed by the game (wall, floor, player, etc.)
** and stores them in the t_game struct.
**
** - Uses mlx_xpm_file_to_image
** - Also gets the image size into img_w / img_h
** - If any image is missing (NULL): print error and quit via close_game
*/
void	load_img(t_game *g)
{
	g->img_w = 0;
	g->img_h = 0;
	g->img_wall = mlx_xpm_file_to_image(g->mlx, "assets/wall.xpm", &g->img_w,
			&g->img_h);
	g->img_floor = mlx_xpm_file_to_image(g->mlx, "assets/floor.xpm", &g->img_w,
			&g->img_h);
	g->img_player = mlx_xpm_file_to_image(g->mlx, "assets/player.xpm",
			&g->img_w, &g->img_h);
	g->img_collect = mlx_xpm_file_to_image(g->mlx, "assets/collect.xpm",
			&g->img_w, &g->img_h);
	g->img_exit = mlx_xpm_file_to_image(g->mlx, "assets/exit.xpm", &g->img_w,
			&g->img_h);
	if (!g->img_wall || !g->img_floor || !g->img_player || !g->img_collect
		|| !g->img_exit)
	{
		ft_printf("Error\nXPM load failed\n");
		close_game(g);
	}
}
