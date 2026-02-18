/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_render.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:36:14 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 14:37:01 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** draw_moves
** ----------
** Displays the current move counter in the window using MLX text.
** It builds a small "Moves: N" string and draws it at a fixed position.
*/
static void	draw_moves(t_game *g)
{
	char	*num;
	char	*label;

	num = ft_itoa(g->moves);
	if (!num)
		return ;
	label = ft_strjoin("Moves: ", num);
	free(num);
	if (!label)
		return ;
	mlx_string_put(g->mlx, g->win, 8, 16, 0x00FFFFFF, label);
	free(label);
}

/*
** get_color
** ----------
** Maps a map character to a color (MLX hex format).
** '1' = wall (red)
** '0' = floor (black)
** 'P' = player (blue)
** 'C' = collectible (yellow)
** 'E' = exit (green)
** Returns white if character is unknown (safety / debug)
*/
int	get_color(char c)
{
	if (c == '1')
		return (0x00FF0000);
	if (c == '0')
		return (0x00000000);
	if (c == 'P')
		return (0x000000FF);
	if (c == 'C')
		return (0x00FFFF00);
	if (c == 'E')
		return (0x0000FF00);
	return (0x00FFFFFF);
}

/*
** draw_tile
** ----------
** Draws a square (tile) of size TILE x TILE pixels
** at grid position (tx, ty).
** Each pixel is colored with the given color.
**
** tx, ty = tile coordinates (not pixels)
** color  = MLX hex color
*/
void	draw_tile(t_game *g, int tx, int ty, int color)
{
	int	x;
	int	y;

	y = 0;
	while (y < TILE)
	{
		x = 0;
		while (x < TILE)
		{
			mlx_pixel_put(g->mlx, g->win, tx * TILE + x, ty * TILE + y, color);
			x++;
		}
		y++;
	}
}

/*
** render_map
** ----------
** Walks the whole 2D map and draws the matching images:
** - floor for each tile
** - wall if '1'
** - collectible if 'C'
** - exit if 'E'
**
** Then draws the player on top at the current position.
**
** This function is called to "refresh" the full screen.
*/
void	render_map(t_game *g)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			put_img(g, g->img_floor, j, i);
			if (g->map[i][j] == '1')
				put_img(g, g->img_wall, j, i);
			else if (g->map[i][j] == 'C')
				put_img(g, g->img_collect, j, i);
			else if (g->map[i][j] == 'E')
				put_img(g, g->img_exit, j, i);
			j++;
		}
		i++;
	}
	put_img(g, g->img_player, g->player_x, g->player_y);
	draw_moves(g);
}

/*
** put_img
** ----------
** Draws an MLX image in the window.
** Converts tile coordinates (x, y)
** to pixel coordinates (x * TILE, y * TILE).
**
** Small helper to avoid repeating mlx_put_image_to_window everywhere.
*/
void	put_img(t_game *g, void *img, int x, int y)
{
	mlx_put_image_to_window(g->mlx, g->win, img, x * TILE, y * TILE);
}
