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

/*
** on_mouse_move — the motion hook for mouse-look, FPS style. The cursor is
**   hidden (see init) and pinned to the window centre: rotation is driven by
**   the TRAVELLED distance since the last event (x - mouse_x), then the cursor
**   is warped straight back to the centre and mouse_x reset to match. Because
**   it is recentred on every motion the cursor never reaches a window edge, so
**   turning never stalls. A travel larger than a quarter-window is treated as a
**   stale-event/warp artifact and ignored, killing the occasional edge jump.
**   The warp itself fires a zero-travel event, so there is no feedback loop.
**   The vertical coordinate is unused (no vertical look in a raycaster).
*/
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
