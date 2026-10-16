/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** free_config — release the parsed texture paths (four walls + two doors).
**   Called as part of teardown; the paths are heap strings duped during
**   element parsing.
*/
static void	free_config(t_config *cfg)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		free(cfg->tex_path[i]);
		cfg->tex_path[i] = NULL;
		i++;
	}
}

/*
** free_images — destroy the frame buffer and the six textures (four walls +
**   two door states) via mlx. Each is guarded: an image is only destroyed if
**   it was actually created (ptr != NULL), so this is safe even if init/parse
**   failed partway.
*/
static void	free_images(t_game *game)
{
	int	i;

	if (game->frame.ptr)
		mlx_destroy_image(game->mlx, game->frame.ptr);
	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->tex[i].ptr)
			mlx_destroy_image(game->mlx, game->tex[i].ptr);
		i++;
	}
}

/*
** free_game — release EVERYTHING the game owns, in the right order: the map
**   grid and its row lengths, the parsed config strings, the mlx images, then
**   the window and the display connection, and finally the mlx handle itself.
**   Every step is NULL-guarded so this works as the single teardown path
**   whether called after a clean exit or after a mid-init failure.
*/
void	free_game(t_game *game)
{
	if (!game)
		return ;
	free_split(game->map.grid);
	game->map.grid = NULL;
	free(game->map.row_len);
	game->map.row_len = NULL;
	free_config(&game->cfg);
	if (game->mlx)
	{
		free_images(game);
		if (game->win)
			mlx_destroy_window(game->mlx, game->win);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}
