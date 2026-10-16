/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/13 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** has_cub_ext — true if the scene file's NAME ends in ".cub" and has at least
**   one character before the extension. The subject requires a .cub file.
**
**   The length test has to run on the basename, not the whole path. Testing the
**   full string lets a directory prefix pad the length, so "maps/.cub" passes
**   (9 chars) while the identical file spelled ".cub" is refused (4 chars) —
**   the same file accepted or rejected depending on how it is written. Walking
**   to the last '/' first makes the two agree, and both are refused: a name
**   that is nothing but the extension is not a scene file.
*/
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

/*
** main — the whole flow:
**   1. exactly one argument, ending in .cub;
**   2. parse the scene (textures, colors, map, player) — exits on any error;
**   3. init mlx + window + frame, load the wall textures;
**   4. install the key and window-close hooks, and render_frame as the loop
**      hook — it draws every frame, the first one included;
**   5. enter the mlx event loop (which only returns via a clean exit hook).
** The game struct is zeroed first so every pointer is NULL for safe teardown.
*/
int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	if (argc != 2)
		return (error_exit(&game, "usage: ./cub3D <scene.cub>"));
	if (!has_cub_ext(argv[1]))
		return (error_exit(&game, "scene file must end in .cub"));
	parse_scene(&game, argv[1]);
	if (init_game(&game))
		return (error_exit(&game, "mlx initialization failed"));
	if (load_textures(&game))
		return (error_exit(&game, "could not load a wall texture"));
	mlx_hook(game.win, EVT_KEY_PRESS, MASK_KEY_PRESS, on_key_press, &game);
	mlx_hook(game.win, EVT_DESTROY, MASK_STRUCTURE, on_destroy, &game);
	mlx_loop_hook(game.mlx, render_frame, &game);
	mlx_loop(game.mlx);
	return (0);
}
