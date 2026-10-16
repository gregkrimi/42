/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	on_mouse_move(int x, int y, t_game *game)
{
	int	dx;

	(void)y;
	if (!game->mouse_on)
		return (0);
	dx = x - game->mouse_x;
	game->mouse_x = x;
	if (dx > WIN_W / 4 || dx < -WIN_W / 4)
		return (0);
	if (dx != 0)
	{
		rotate_player(&game->player, dx * MOUSE_SENS);
		mlx_mouse_move(game->mlx, game->win, WIN_W / 2, WIN_H / 2);
		game->mouse_x = WIN_W / 2;
	}
	return (0);
}

void	toggle_mouse(t_game *game)
{
	game->mouse_on = !game->mouse_on;
	if (!game->mouse_on)
	{
		mlx_mouse_show(game->mlx, game->win);
		return ;
	}
	mlx_mouse_hide(game->mlx, game->win);
	mlx_mouse_move(game->mlx, game->win, WIN_W / 2, WIN_H / 2);
	game->mouse_x = WIN_W / 2;
}
