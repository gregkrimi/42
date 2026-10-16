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

/*
** record_door — called for each cell the DDA marches through. The FIRST open
**   door crossed (and only the first) is remembered: its hit side and the
**   perpendicular distance to its entry face, so its see-through frame can be
**   overlaid later at the correct depth. The ray keeps going to the solid wall
**   behind, which is what the player sees through the open doorway.
*/
void	record_door(t_game *game, t_ray *r)
{
	if (r->dhit)
		return ;
	if (r->mapy < 0 || r->mapy >= game->map.height)
		return ;
	if (r->mapx < 0 || r->mapx >= (int)ft_strlen(game->map.grid[r->mapy]))
		return ;
	if (game->map.grid[r->mapy][r->mapx] != CH_DOOR_OPEN)
		return ;
	r->dhit = 1;
	r->dside = r->side;
	if (r->side == 0)
		r->ddist = r->sidedistx - r->deltadistx;
	else
		r->ddist = r->sidedisty - r->deltadisty;
}

/*
** door_strip — the open door's on-screen vertical extent, from its (nearer)
**   distance. Reuses the ray's lineheight/drawstart/drawend fields, which the
**   wall pass no longer needs by the time the overlay is drawn.
*/
static void	door_strip(t_ray *r)
{
	if (r->ddist < 1e-6)
		r->ddist = 1e-6;
	r->lineheight = (int)fmax(1.0, WIN_H / r->ddist);
	r->drawstart = -r->lineheight / 2 + WIN_H / 2;
	if (r->drawstart < 0)
		r->drawstart = 0;
	r->drawend = r->lineheight / 2 + WIN_H / 2;
	if (r->drawend >= WIN_H)
		r->drawend = WIN_H - 1;
}

/*
** door_texx — the open-door texture column to sample, from where the ray
**   crossed the door cell. Same geometry as the wall's wall_texx but using the
**   door's distance and side; mirrored on two faces so it reads consistently.
*/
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

/*
** door_texy — the texture row for the current screen row, advancing the
**   running texture position by one step per pixel (texHeight/lineHeight).
*/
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

/*
** draw_door_overlay — paint the open-door frame for column x ON TOP of the
**   already-drawn wall behind it. Texels equal to DOOR_ALPHA are skipped, so
**   the room shows through the opening while the solid frame/leaf is drawn.
*/
void	draw_door_overlay(t_game *game, int x, t_ray *r)
{
	t_img	*tex;
	int		texx;
	int		y;
	int		color;
	double	pos;

	tex = &game->tex[TEX_DOOR_OPEN];
	door_strip(r);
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
