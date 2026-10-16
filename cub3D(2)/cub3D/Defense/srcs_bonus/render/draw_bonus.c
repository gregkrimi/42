/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	is_door(char c)
{
	return (c == CH_DOOR);
}

int	tex_pixel(t_img *tex, int x, int y)
{
	int	offset;

	if (x < 0 || x >= tex->w || y < 0 || y >= tex->h)
		return (0);
	offset = y * tex->line_len + x * (tex->bpp / 8);
	return (*(unsigned int *)(tex->addr + offset));
}

static t_img	*pick_texture(t_game *game, t_ray *r)
{
	if (is_door(game->map.grid[r->mapy][r->mapx]))
		return (&game->tex[TEX_DOOR]);
	if (r->side == 0)
	{
		if (r->raydirx > 0)
			return (&game->tex[TEX_WE]);
		return (&game->tex[TEX_EA]);
	}
	if (r->raydiry > 0)
		return (&game->tex[TEX_NO]);
	return (&game->tex[TEX_SO]);
}

static int	wall_texx(t_game *game, t_ray *r, t_img *tex)
{
	double	wallx;
	int		texx;

	if (r->side == 0)
		wallx = game->player.posy + r->perpwalldist * r->raydiry;
	else
		wallx = game->player.posx + r->perpwalldist * r->raydirx;
	wallx -= floor(wallx);
	texx = (int)(wallx * tex->w);
	if (r->side == 0 && r->raydirx > 0)
		texx = tex->w - texx - 1;
	if (r->side == 1 && r->raydiry < 0)
		texx = tex->w - texx - 1;
	return (texx);
}

void	draw_column(t_game *game, int x, t_ray *r)
{
	t_img	*tex;
	int		texx;
	int		texy;
	int		y;
	double	pos;

	tex = pick_texture(game, r);
	texx = wall_texx(game, r, tex);
	pos = (r->drawstart - WIN_H / 2.0 + r->lineheight / 2.0)
		* ((double)tex->h / r->lineheight);
	y = r->drawstart;
	while (y <= r->drawend)
	{
		texy = (int)pos;
		if (texy < 0)
			texy = 0;
		if (texy >= tex->h)
			texy = tex->h - 1;
		pos += (double)tex->h / r->lineheight;
		put_pixel(&game->frame, x, y, tex_pixel(tex, texx, texy));
		y++;
	}
}
