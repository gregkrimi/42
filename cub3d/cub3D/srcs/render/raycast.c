/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/13 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** is_wall — true if map cell (mapx,mapy) blocks a ray (or the player). Out of
**   bounds, past a (ragged) row's end, or any non-'0' cell counts as a wall, so
**   a ray always terminates and the player can't leave the map.
*/
int	is_wall(t_game *game, int mapx, int mapy)
{
	if (mapy < 0 || mapy >= game->map.height)
		return (1);
	if (mapx < 0 || mapx >= (int)ft_strlen(game->map.grid[mapy]))
		return (1);
	return (game->map.grid[mapy][mapx] != CH_EMPTY);
}

/*
** init_ray — set up the ray for screen column x: its camera-plane offset and
**   direction, the starting map cell, the per-axis distances between grid lines
**   (deltadist), the step direction, and the distance to the first grid line
**   on each axis (sidedist). This is the DDA initialization.
*/
static void	init_steps(t_game *g, t_ray *r)
{
	if (r->raydirx < 0)
	{
		r->stepx = -1;
		r->sidedistx = (g->player.posx - r->mapx) * r->deltadistx;
	}
	else
	{
		r->stepx = 1;
		r->sidedistx = (r->mapx + 1.0 - g->player.posx) * r->deltadistx;
	}
	if (r->raydiry < 0)
	{
		r->stepy = -1;
		r->sidedisty = (g->player.posy - r->mapy) * r->deltadisty;
	}
	else
	{
		r->stepy = 1;
		r->sidedisty = (r->mapy + 1.0 - g->player.posy) * r->deltadisty;
	}
}

static void	init_ray(t_game *g, t_ray *r, int x)
{
	r->camerax = 2.0 * x / WIN_W - 1;
	r->raydirx = g->player.dirx + g->player.planex * r->camerax;
	r->raydiry = g->player.diry + g->player.planey * r->camerax;
	r->mapx = (int)g->player.posx;
	r->mapy = (int)g->player.posy;
	r->deltadistx = fabs(1.0 / r->raydirx);
	r->deltadisty = fabs(1.0 / r->raydiry);
	init_steps(g, r);
}

/*
** run_dda — march the ray cell by cell. Each step advances along whichever
**   axis has the nearer next grid line, records which side was crossed (0 =
**   x-line/vertical wall, 1 = y-line/horizontal wall), and stops on a wall.
*/
static void	run_dda(t_game *g, t_ray *r)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (r->sidedistx < r->sidedisty)
		{
			r->sidedistx += r->deltadistx;
			r->mapx += r->stepx;
			r->side = 0;
		}
		else
		{
			r->sidedisty += r->deltadisty;
			r->mapy += r->stepy;
			r->side = 1;
		}
		if (is_wall(g, r->mapx, r->mapy))
			hit = 1;
	}
}

/*
** cast_column — full per-column raycast: init, march (DDA), then turn the hit
**   into a perpendicular wall distance (no fisheye), a strip height, and the
**   clamped top/bottom screen rows, and hand off to draw_column to texture it.
*/
void	cast_column(t_game *game, int x)
{
	t_ray	r;

	init_ray(game, &r, x);
	run_dda(game, &r);
	if (r.side == 0)
		r.perpwalldist = r.sidedistx - r.deltadistx;
	else
		r.perpwalldist = r.sidedisty - r.deltadisty;
	if (r.perpwalldist < 1e-6)
		r.perpwalldist = 1e-6;
	r.lineheight = (int)fmax(1.0, WIN_H / r.perpwalldist);
	r.drawstart = -r.lineheight / 2 + WIN_H / 2;
	if (r.drawstart < 0)
		r.drawstart = 0;
	r.drawend = r.lineheight / 2 + WIN_H / 2;
	if (r.drawend >= WIN_H)
		r.drawend = WIN_H - 1;
	draw_column(game, x, &r);
}
