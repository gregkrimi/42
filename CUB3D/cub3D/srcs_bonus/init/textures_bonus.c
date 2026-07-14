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

/*
** load_one — load a single texture from its .xpm path into an mlx image and
**   grab its pixel memory + dimensions. Returns 0 on success, -1 if the file
**   is missing / not a valid xpm.
*/
static int	load_one(t_game *game, int idx)
{
	t_img	*tex;

	tex = &game->tex[idx];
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

/*
** load_textures — load all five textures: the four wall faces (NO/SO/WE/EA)
**   and the door (DO). Any failure stops immediately and returns -1; free_game
**   later destroys whatever did load.
*/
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
