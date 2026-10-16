/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	load_one(t_game *game, int idx)
{
	t_img	*tex;

	tex = &game->tex[idx];
	if (!xpm_is_valid(game->cfg.tex_path[idx]))
		return (-1);
	tex->ptr = mlx_xpm_file_to_image(game->mlx, game->cfg.tex_path[idx],
			&tex->w, &tex->h);
	if (!tex->ptr)
		return (-1);
	tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp, &tex->line_len,
			&tex->endian);
	if (!tex->addr)
		return (-1);
	return (0);
}

int	load_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (load_one(game, i))
			return (-1);
		i++;
	}
	return (0);
}
