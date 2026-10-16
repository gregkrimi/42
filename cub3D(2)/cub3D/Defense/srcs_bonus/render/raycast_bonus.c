/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	is_wall(t_game *game, int mapx, int mapy)
{
	char	c;

	if (mapy < 0 || mapy >= game->map.height)
		return (1);
	if (mapx < 0 || mapx >= game->map.row_len[mapy])
		return (1);
	c = game->map.grid[mapy][mapx];
	return (c != CH_EMPTY && c != CH_DOOR_OPEN);
}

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

static void	run_dda(t_game *g, t_ray *r)
{
	int	hit;

	hit = 0;
	r->dcount = 0;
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
		record_door(g, r);
		if (is_wall(g, r->mapx, r->mapy))
			hit = 1;
	}
}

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
	set_strip(&r, r.perpwalldist);
	draw_column(game, x, &r);
	while (r.dcount > 0)
	{
		r.dcount--;
		r.dside = r.dsides[r.dcount];
		r.ddist = r.ddists[r.dcount];
		draw_door_overlay(game, x, &r);
	}
}
