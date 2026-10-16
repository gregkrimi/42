/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	free_config(t_config *cfg)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		free(cfg->tex_path[i]);
		cfg->tex_path[i] = NULL;
		i++;
	}
}

static void	free_images(t_game *game)
{
	int	i;

	if (game->frame.ptr)
		mlx_destroy_image(game->mlx, game->frame.ptr);
	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->tex[i].ptr)
			mlx_destroy_image(game->mlx, game->tex[i].ptr);
		i++;
	}
}

void	free_game(t_game *game)
{
	if (!game)
		return ;
	free_split(game->map.grid);
	game->map.grid = NULL;
	free(game->map.row_len);
	game->map.row_len = NULL;
	free_config(&game->cfg);
	if (game->mlx)
	{
		free_images(game);
		if (game->win)
			mlx_destroy_window(game->mlx, game->win);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}
