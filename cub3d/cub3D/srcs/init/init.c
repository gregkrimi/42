/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/13 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** init_frame — create the off-screen frame buffer we draw into each tick and
**   grab its raw pixel memory. Returns 0 on success, -1 if the image couldn't
**   be created.
*/
static int	init_frame(t_game *game)
{
	game->frame.ptr = mlx_new_image(game->mlx, WIN_W, WIN_H);
	if (!game->frame.ptr)
		return (-1);
	game->frame.addr = mlx_get_data_addr(game->frame.ptr, &game->frame.bpp,
			&game->frame.line_len, &game->frame.endian);
	game->frame.w = WIN_W;
	game->frame.h = WIN_H;
	return (0);
}

/*
** init_game — connect to mlx, open the window, and create the frame buffer.
**   Called after the scene is parsed (so the map/player already exist).
**   Returns 0 on success, -1 on any mlx failure (the caller then error_exits).
*/
int	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (-1);
	game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, WIN_TITLE);
	if (!game->win)
		return (-1);
	if (init_frame(game))
		return (-1);
	return (0);
}
