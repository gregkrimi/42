/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	has_cub_ext(char *path)
{
	char	*name;
	int		len;

	name = path;
	while (*path)
	{
		if (*path == '/')
			name = path + 1;
		path++;
	}
	len = ft_strlen(name);
	if (len < 5)
		return (0);
	return (ft_strncmp(name + len - 4, ".cub", 4) == 0);
}

static void	hook_events(t_game *game)
{
	mlx_hook(game->win, EVT_KEY_PRESS, MASK_KEY_PRESS, on_key_press, game);
	mlx_hook(game->win, EVT_MOTION, MASK_POINTER, on_mouse_move, game);
	mlx_hook(game->win, EVT_DESTROY, MASK_STRUCTURE, on_destroy, game);
	mlx_loop_hook(game->mlx, render_frame, game);
}

int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	if (argc != 2)
		return (error_exit(&game, "usage: ./cub3D_bonus <scene.cub>"));
	if (!has_cub_ext(argv[1]))
		return (error_exit(&game, "scene file must end in .cub"));
	parse_scene(&game, argv[1]);
	if (init_game(&game))
		return (error_exit(&game, "mlx initialization failed"));
	if (load_textures(&game))
		return (error_exit(&game, "could not load a texture"));
	hook_events(&game);
	mlx_loop(game.mlx);
	return (0);
}
