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

/*
** in_player_cell — true if map cell (cx,cy) is the one the player stands in.
**   Used to refuse closing a door on top of the player.
*/
static int	in_player_cell(t_game *game, int cx, int cy)
{
	return (cx == (int)game->player.posx && cy == (int)game->player.posy);
}

/*
** toggle_door — open or close the door directly in front of the player. The
**   target is the cell one unit ahead along the facing direction (dir is a
**   unit vector). A closed door 'D' opens to 'd' (walkable); an open door 'd'
**   closes back to 'D', unless the player is standing in it. Off-map targets
**   and non-door cells are ignored.
*/
void	toggle_door(t_game *game)
{
	int	tx;
	int	ty;

	tx = (int)(game->player.posx + game->player.dirx);
	ty = (int)(game->player.posy + game->player.diry);
	if (ty < 0 || ty >= game->map.height)
		return ;
	if (tx < 0 || tx >= (int)ft_strlen(game->map.grid[ty]))
		return ;
	if (game->map.grid[ty][tx] == CH_DOOR)
		game->map.grid[ty][tx] = CH_DOOR_OPEN;
	else if (game->map.grid[ty][tx] == CH_DOOR_OPEN
		&& !in_player_cell(game, tx, ty))
		game->map.grid[ty][tx] = CH_DOOR;
}
