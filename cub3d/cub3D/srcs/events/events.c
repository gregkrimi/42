/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/13 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** on_destroy — the clean-exit path (red cross or ESC): release everything and
**   end the process with status 0. Matches the mlx hook signature (returns int).
*/
int	on_destroy(t_game *game)
{
	free_game(game);
	exit(0);
	return (0);
}

/*
** move_player — try to move the player by (mvx,mvy), one axis at a time so the
**   player slides along walls instead of sticking. Each axis only moves if the
**   destination cell isn't a wall (basic collision: can't enter a wall cell).
*/
void	move_player(t_game *game, double mvx, double mvy)
{
	double	nx;
	double	ny;

	nx = game->player.posx + mvx;
	ny = game->player.posy + mvy;
	if (!is_wall(game, (int)nx, (int)game->player.posy))
		game->player.posx = nx;
	if (!is_wall(game, (int)game->player.posx, (int)ny))
		game->player.posy = ny;
}

/*
** rotate_player — rotate the direction and camera-plane vectors by `a` radians
**   (2D rotation matrix). Rotating both keeps the FOV consistent as you turn.
*/
void	rotate_player(t_player *p, double a)
{
	double	old_dirx;
	double	old_planex;

	old_dirx = p->dirx;
	p->dirx = p->dirx * cos(a) - p->diry * sin(a);
	p->diry = old_dirx * sin(a) + p->diry * cos(a);
	old_planex = p->planex;
	p->planex = p->planex * cos(a) - p->planey * sin(a);
	p->planey = old_planex * sin(a) + p->planey * cos(a);
}

/*
** apply_move — translate a movement key into a direction vector. W/S go along
**   the facing direction; A/D strafe perpendicular to it (left = (diry,-dirx),
**   right = (-diry,dirx)). All scaled by MOVE_SPEED.
*/
static void	apply_move(t_game *g, int key)
{
	t_player	*p;

	p = &g->player;
	if (key == KEY_W)
		move_player(g, p->dirx * MOVE_SPEED, p->diry * MOVE_SPEED);
	else if (key == KEY_S)
		move_player(g, -p->dirx * MOVE_SPEED, -p->diry * MOVE_SPEED);
	else if (key == KEY_A)
		move_player(g, p->diry * MOVE_SPEED, -p->dirx * MOVE_SPEED);
	else if (key == KEY_D)
		move_player(g, -p->diry * MOVE_SPEED, p->dirx * MOVE_SPEED);
}

/*
** on_key_press — the keyboard hook. ESC quits; W/A/S/D move; left/right arrows
**   rotate. After any movement or rotation it redraws the frame so the view
**   updates immediately.
*/
int	on_key_press(int key, t_game *game)
{
	if (key == KEY_ESC)
		return (on_destroy(game));
	if (key == KEY_LEFT)
		rotate_player(&game->player, -ROT_SPEED);
	else if (key == KEY_RIGHT)
		rotate_player(&game->player, ROT_SPEED);
	else
		apply_move(game, key);
	render_frame(game);
	return (0);
}
