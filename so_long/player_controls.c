/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_controls.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:39:24 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 14:39:46 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** try_move
** ----------
** Tries to move the player by an offset (dx, dy).
**
** Steps:
** 1. Compute the new position (nx, ny)
** 2. If wall ('1') -> cancel the move
** 3. If collectible ('C') -> pick it up (nb_c--)
** 4. Update the player position
** 5. Increment the moves counter
** 6. Redraw the map
** 7. If on the exit ('E') AND all collectibles are taken -> win
**
** dx, dy = movement direction:
** (-1,0) left | (1,0) right | (0,-1) up | (0,1) down
*/
void	try_move(t_game *g, int dx, int dy)
{
	int	nx;
	int	ny;

	nx = g->player_x + dx;
	ny = g->player_y + dy;
	if (g->map[ny][nx] == '1')
		return ;
	if (g->map[ny][nx] == 'C')
	{
		g->nb_c -= 1;
		g->map[ny][nx] = '0';
	}
	g->player_x = nx;
	g->player_y = ny;
	g->moves += 1;
	ft_printf("Moves: %d\n", g->moves);
	render_map(g);
	if (g->map[ny][nx] == 'E' && g->nb_c == 0)
	{
		ft_printf("YOU WIN\n");
		close_game(g);
	}
}

/*
** handle_key
** ----------
** Handles keyboard input.
** Maps each key to a direction or to closing the game.
**
** ESC -> quit the game
** W/Z or Up Arrow    -> up
** S   or Down Arrow  -> down
** A/Q or Left Arrow  -> left
** D   or Right Arrow -> right
**
** Calls try_move() with the correct movement.
*/
int	handle_key(int keycode, t_game *g)
{
	if (keycode == 65307)
		close_game(g);
	if (keycode == 119 || keycode == 122 || keycode == 65362)
		try_move(g, 0, -1);
	if (keycode == 115 || keycode == 65364)
		try_move(g, 0, 1);
	if (keycode == 97 || keycode == 113 || keycode == 65361)
		try_move(g, -1, 0);
	if (keycode == 100 || keycode == 65363)
		try_move(g, 1, 0);
	return (0);
}
