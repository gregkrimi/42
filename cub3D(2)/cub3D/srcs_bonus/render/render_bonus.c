/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** put_pixel — write one pixel into an image's raw buffer at (x,y). Bounds-
**   checked: off-image writes are silently skipped (rays/strips can compute
**   coordinates just outside the frame). offset = y*line_len + x*(bpp/8).
*/
void	put_pixel(t_img *img, int x, int y, int color)
{
	if (x < 0 || x >= img->w || y < 0 || y >= img->h)
		return ;
	*(unsigned int *)(img->addr + y * img->line_len + x * (img->bpp / 8))
		= color;
}

/*
** draw_background — fill the frame with the ceiling color on the top half and
**   the floor color on the bottom half. Wall strips are drawn over the middle
**   afterwards, so only the visible floor/ceiling remain.
*/
static void	draw_background(t_game *game)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < WIN_H)
	{
		if (y < WIN_H / 2)
			color = game->cfg.ceil_color;
		else
			color = game->cfg.floor_color;
		x = 0;
		while (x < WIN_W)
		{
			put_pixel(&game->frame, x, y, color);
			x++;
		}
		y++;
	}
}

/*
** render_frame — draw one full frame: paint floor/ceiling, cast one ray per
**   screen column (each draws its textured wall strip), overlay the minimap,
**   then blit the finished frame to the window in a single call. Used as the
**   per-tick loop hook so doors and mouse-look update the view continuously.
*/
int	render_frame(t_game *game)
{
	int	x;

	draw_background(game);
	x = 0;
	while (x < WIN_W)
	{
		cast_column(game, x);
		x++;
	}
	draw_minimap(game);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
