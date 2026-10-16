/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	on_destroy(t_game *game)
{
	free_game(game);
	exit(0);
	return (0);
}

static void	move_player(t_game *game, double mvx, double mvy)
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

static void	apply_move(t_game *g, int key)
{
	t_player	*p;

	p = &g->player;
	if (key == KEY_W || key == KEY_Z)
		move_player(g, p->dirx * MOVE_SPEED, p->diry * MOVE_SPEED);
	else if (key == KEY_S)
		move_player(g, -p->dirx * MOVE_SPEED, -p->diry * MOVE_SPEED);
	else if (key == KEY_A || key == KEY_Q)
		move_player(g, p->diry * MOVE_SPEED, -p->dirx * MOVE_SPEED);
	else if (key == KEY_D)
		move_player(g, -p->diry * MOVE_SPEED, p->dirx * MOVE_SPEED);
}

int	on_key_press(int key, t_game *game)
{
	if (key == KEY_ESC)
		return (on_destroy(game));
	if (key == KEY_LEFT)
		rotate_player(&game->player, -ROT_SPEED);
	else if (key == KEY_RIGHT)
		rotate_player(&game->player, ROT_SPEED);
	else if (key == KEY_SPACE || key == KEY_E)
		toggle_door(game);
	else if (key == KEY_M)
		toggle_mouse(game);
	else
		apply_move(game, key);
	return (0);
}
