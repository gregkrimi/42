/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:25:10 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 14:25:30 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** has_ber_extension
** ------------------
** Checks that the argument file ends with ".ber".
** Accepts a simple name ("test.ber") or a path ("maps/test.ber").
** Rejects ".ber" alone by requiring at least one character before extension.
*/
static int	has_ber_extension(const char *path)
{
	const char	*name;
	size_t		len;

	if (!path || path[0] == '\0')
		return (0);
	name = ft_strrchr(path, '/');
	if (name != NULL)
		name++;
	else
		name = path;
	len = ft_strlen(name);
	if (len <= 4)
		return (0);
	if (ft_strncmp(name + len - 4, ".ber", 4) == 0)
		return (1);
	return (0);
}

/*
** init_game
** ----------
** Initializes the whole t_game struct to 0 / NULL.
** Avoids undefined values and segfaults on free.
*/
void	init_game(t_game *g)
{
	g->map = NULL;
	g->width = 0;
	g->height = 0;
	g->player_x = 0;
	g->player_y = 0;
	g->nb_c = 0;
	g->nb_e = 0;
	g->nb_p = 0;
	g->moves = 0;
	g->mlx = NULL;
	g->win = NULL;
	g->img_wall = NULL;
	g->img_floor = NULL;
	g->img_player = NULL;
	g->img_collect = NULL;
	g->img_exit = NULL;
}

/*
** validate_map
** -------------
** Loads the map and checks:
** - rectangle
** - enclosed walls
** - valid characters + counters
** - valid path (flood fill)
**
** Returns 1 on error, 0 if OK.
*/
int	validate_map(t_game *g, char *path)
{
	if (load_map(g, path) != 0)
		return (1);
	if (check_rectangle(g) != 0 || check_walls(g) != 0)
		return (1);
	if (scan_map(g) != 0 || check_counts(g) != 0)
		return (1);
	if (check_path(g) != 0)
		return (1);
	g->map[g->player_y][g->player_x] = '0';
	return (0);
}

/*
** start_game
** -----------
** Starts MLX and begins the game.
** Handles initialization errors.
*/
int	start_game(t_game *g)
{
	if (start_mlx(g) != 0)
	{
		ft_printf("Error\nMLX init failed\n");
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	g;

	if (argc != 2)
		return (ft_putstr_fd("Usage: ./so_long <map.ber>\n", 2), 1);
	if (has_ber_extension(argv[1]) == 0)
		return (ft_printf("Error\nMap file must have .ber extension\n"), 1);
	init_game(&g);
	if (validate_map(&g, argv[1]) != 0)
		return (free_map(&g), 1);
	if (start_game(&g) != 0)
		return (free_map(&g), 1);
	free_map(&g);
	return (0);
}
