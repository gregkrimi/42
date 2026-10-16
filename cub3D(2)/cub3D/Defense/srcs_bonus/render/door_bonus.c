/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	record_door(t_game *game, t_ray *r)
{
	if (r->dcount >= DOOR_LAYERS)
		return ;
	if (r->mapy < 0 || r->mapy >= game->map.height)
		return ;
	if (r->mapx < 0 || r->mapx >= game->map.row_len[r->mapy])
		return ;
	if (game->map.grid[r->mapy][r->mapx] != CH_DOOR_OPEN)
		return ;
	r->dsides[r->dcount] = r->side;
	if (r->side == 0)
		r->ddists[r->dcount] = r->sidedistx - r->deltadistx;
	else
		r->ddists[r->dcount] = r->sidedisty - r->deltadisty;
	r->dcount++;
}

void	set_strip(t_ray *r, double dist)
{
	if (dist < 1e-6)
		dist = 1e-6;
	r->lineheight = (int)(WIN_H / dist);
	if (r->lineheight < 1)
		r->lineheight = 1;
	r->drawstart = -r->lineheight / 2 + WIN_H / 2;
	if (r->drawstart < 0)
		r->drawstart = 0;
	r->drawend = r->lineheight / 2 + WIN_H / 2;
	if (r->drawend >= WIN_H)
		r->drawend = WIN_H - 1;
}

static int	door_texx(t_game *game, t_ray *r, t_img *tex)
{
	double	wallx;
	int		texx;

	if (r->dside == 0)
		wallx = game->player.posy + r->ddist * r->raydiry;
	else
		wallx = game->player.posx + r->ddist * r->raydirx;
	wallx -= floor(wallx);
	texx = (int)(wallx * tex->w);
	if (r->dside == 0 && r->raydirx > 0)
		texx = tex->w - texx - 1;
	if (r->dside == 1 && r->raydiry < 0)
		texx = tex->w - texx - 1;
	return (texx);
}

static int	door_texy(t_img *tex, double *pos, t_ray *r)
{
	int	texy;

	texy = (int)*pos;
	if (texy < 0)
		texy = 0;
	if (texy >= tex->h)
		texy = tex->h - 1;
	*pos += (double)tex->h / r->lineheight;
	return (texy);
}

void	draw_door_overlay(t_game *game, int x, t_ray *r)
{
	t_img	*tex;
	int		texx;
	int		y;
	int		color;
	double	pos;

	tex = &game->tex[TEX_DOOR_OPEN];
	set_strip(r, r->ddist);
	texx = door_texx(game, r, tex);
	pos = (r->drawstart - WIN_H / 2.0 + r->lineheight / 2.0)
		* ((double)tex->h / r->lineheight);
	y = r->drawstart;
	while (y <= r->drawend)
	{
		color = tex_pixel(tex, texx, door_texy(tex, &pos, r));
		if (color != DOOR_ALPHA)
			put_pixel(&game->frame, x, y, color);
		y++;
	}
}
