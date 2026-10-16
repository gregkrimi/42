/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_player_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** is_spawn — true for the four spawn-orientation characters.
*/
static int	is_spawn(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

/*
** set_player_dir — set the camera direction and plane from the spawn char.
**   The plane is perpendicular to dir; its 0.66 length gives a ~66 deg FOV.
**
**   static: place_player just below is its only caller, so it does not belong
**   in the header's public surface.
*/
static void	set_player_dir(t_player *p, char c)
{
	p->dirx = 0;
	p->diry = 0;
	p->planex = 0;
	p->planey = 0;
	if (c == 'N')
	{
		p->diry = -1;
		p->planex = 0.66;
	}
	else if (c == 'S')
	{
		p->diry = 1;
		p->planex = -0.66;
	}
	else if (c == 'E')
	{
		p->dirx = 1;
		p->planey = 0.66;
	}
	else if (c == 'W')
	{
		p->dirx = -1;
		p->planey = -0.66;
	}
}

/*
** place_player — record the spawn cell's centre as the player position, set
**   the facing from the spawn char, then overwrite the char with '0' so the
**   raycaster treats the spawn cell as ordinary floor.
*/
static void	place_player(t_game *game, int i, int j)
{
	game->player.posx = j + 0.5;
	game->player.posy = i + 0.5;
	set_player_dir(&game->player, game->map.grid[i][j]);
	game->map.grid[i][j] = CH_EMPTY;
}

/*
** find_player — scan for spawn characters: there must be exactly one. On the
**   single match, set up the player and clear the cell. Returns 0 if exactly
**   one player was found, -1 otherwise.
*/
int	find_player(t_game *game)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	i = -1;
	while (++i < game->map.height)
	{
		j = -1;
		while (game->map.grid[i][++j])
		{
			if (is_spawn(game->map.grid[i][j]))
			{
				count++;
				place_player(game, i, j);
			}
		}
	}
	if (count == 1)
		return (0);
	return (-1);
}
