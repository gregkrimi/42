/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	cell_color(t_game *game, int cx, int cy)
{
	char	c;

	if (cy < 0 || cy >= game->map.height)
		return (MINI_BG);
	if (cx < 0 || cx >= game->map.row_len[cy])
		return (MINI_BG);
	c = game->map.grid[cy][cx];
	if (c == CH_WALL)
		return (MINI_WALL);
	if (c == CH_DOOR)
		return (MINI_DOOR);
	if (c == CH_SPACE)
		return (MINI_BG);
	return (MINI_FLOOR);
}

static void	fill_tile(t_game *game, int sx, int sy, int color)
{
	int	i;
	int	j;

	j = 0;
	while (j < MINI_TILE - 1)
	{
		i = 0;
		while (i < MINI_TILE - 1)
		{
			put_pixel(&game->frame, sx + i, sy + j, color);
			i++;
		}
		j++;
	}
}

static void	draw_cells(t_game *game)
{
	int	dx;
	int	dy;
	int	pcx;
	int	pcy;

	pcx = (int)game->player.posx;
	pcy = (int)game->player.posy;
	dy = -MINI_RADIUS;
	while (dy <= MINI_RADIUS)
	{
		dx = -MINI_RADIUS;
		while (dx <= MINI_RADIUS)
		{
			fill_tile(game, MINI_MARGIN + (dx + MINI_RADIUS) * MINI_TILE,
				MINI_MARGIN + (dy + MINI_RADIUS) * MINI_TILE,
				cell_color(game, pcx + dx, pcy + dy));
			dx++;
		}
		dy++;
	}
}

static void	draw_player(t_game *game)
{
	int	px;
	int	py;
	int	k;

	px = MINI_MARGIN + (int)((MINI_RADIUS + game->player.posx
				- (int)game->player.posx) * MINI_TILE);
	py = MINI_MARGIN + (int)((MINI_RADIUS + game->player.posy
				- (int)game->player.posy) * MINI_TILE);
	k = -2;
	while (k <= 2)
	{
		put_pixel(&game->frame, px + k, py, MINI_PLAYER);
		put_pixel(&game->frame, px, py + k, MINI_PLAYER);
		k++;
	}
	k = 0;
	while (k < MINI_TILE * 2)
	{
		put_pixel(&game->frame, px + (int)(game->player.dirx * k),
			py + (int)(game->player.diry * k), MINI_PLAYER);
		k++;
	}
}

void	draw_minimap(t_game *game)
{
	draw_cells(game);
	draw_player(game);
}
