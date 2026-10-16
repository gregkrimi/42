/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	in_player_cell(t_game *game, int cx, int cy)
{
	return (cx == (int)game->player.posx && cy == (int)game->player.posy);
}

void	toggle_door(t_game *game)
{
	int	tx;
	int	ty;

	tx = (int)(game->player.posx + game->player.dirx);
	ty = (int)(game->player.posy + game->player.diry);
	if (ty < 0 || ty >= game->map.height)
		return ;
	if (tx < 0 || tx >= game->map.row_len[ty])
		return ;
	if (game->map.grid[ty][tx] == CH_DOOR)
		game->map.grid[ty][tx] = CH_DOOR_OPEN;
	else if (game->map.grid[ty][tx] == CH_DOOR_OPEN
		&& !in_player_cell(game, tx, ty))
		game->map.grid[ty][tx] = CH_DOOR;
}
