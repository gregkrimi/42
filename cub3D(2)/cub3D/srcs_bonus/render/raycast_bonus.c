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

/*
** is_wall — true if map cell (mapx,mapy) blocks a ray (or the player).
**
**   Exactly TWO characters are passable: empty floor '0' and an OPEN door 'd'.
**   Everything else blocks — out of bounds, past a (ragged) row's end, a wall
**   '1', a closed door 'D', and a SPACE ' '. So a ray always terminates and the
**   player can never leave the map or walk through a shut door.
**
**   Testing what is passable, rather than listing what blocks, is deliberate
**   and matches the mandatory build. Listing the blockers (`c == CH_WALL ||
**   c == CH_DOOR`) quietly made a space passable, and spaces are legal map
**   characters. validate_map then did not enclose door cells, so a door next
**   to a space passed validation, and opening it let the player walk out of
**   the sealed map into the void. Doors are enclosed like floor since
**   2026-09-28, and whitelisting the two passable characters closes that off
**   by construction as well.
*/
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

/*
** init_steps — set up the DDA step direction and the distance to the first
**   grid line on each axis (sidedist) from the ray direction and start cell.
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

/*
** init_ray — set up the ray for screen column x: its camera-plane offset and
**   direction, the starting map cell, the per-axis distances between grid
**   lines (deltadist), and the DDA step bookkeeping.
*/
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
**   x-line/vertical wall, 1 = y-line/horizontal wall), and stops on a wall or
**   closed door. Each cell is also offered to record_door, which captures the
**   first OPEN door crossed so its see-through frame can be overlaid later.
*/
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

/*
** cast_column — full per-column raycast: init, march (DDA), then turn the hit
**   into a perpendicular wall distance (no fisheye), a strip height, and the
**   clamped top/bottom screen rows, and hand off to draw_column to texture it.
**   Then the open doors the ray crossed are overlaid, farthest first, so a
**   nearer frame is painted over a farther one.
**
**   Two clamps guard the division that produces lineheight:
**     - perpwalldist is pinned to at least 1e-6. At or below zero (floating-
**       point noise when the player sits exactly on a grid line) the height
**       would be negative or infinite; but a TINY positive distance is just as
**       bad, because WIN_H / 3e-7 already exceeds INT_MAX and converting an
**       out-of-range double to int is undefined behaviour. And it is not
**       theoretical: collision has no margin, so a straight walk can stop a
**       hair inside the floor (a W spawn at column 53, 500 steps of 0.105,
**       stops 5.2e-13 from the wall). The cast came out INT_MIN, was clamped
**       to a height of 1, and the wall VANISHED. set_strip applies the
**       same floor to doors.
**     - lineheight < 1 happens the other way round, when the wall is further
**       than WIN_H cells away: the cast truncates to ZERO, and draw_column
**       divides the texture height by lineheight — +inf, then 0 * inf = NaN,
**       and converting a NaN to int is undefined behaviour. One cell of
**       minimum height is the correct picture of a wall that far away.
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
