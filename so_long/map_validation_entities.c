/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_entities.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:38:27 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 14:38:28 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** is_valid_char
** -------------
** Checks if a map character is in the allowed set.
** Valid chars:
** '0' floor, '1' wall, 'P' player, 'E' exit, 'C' collectible
**
** Returns 1 if valid, otherwise 0.
*/
int	is_valid_char(char c)
{
	if (c == '0')
		return (1);
	if (c == '1')
		return (1);
	if (c == 'P')
		return (1);
	if (c == 'E')
		return (1);
	if (c == 'C')
		return (1);
	return (0);
}

/*
** scan_map
** --------
** Walks the entire map and updates the game counters:
** - number of players (P)
** - number of exits (E)
** - number of collectibles (C)
**
** Uses update_counts() to:
** - verify each character is valid
** - increment the corresponding counters
** - record the player position
**
** Return:
** - 1 on error (invalid character or update_counts fails)
** - 0 if everything is OK
*/
int	scan_map(t_game *g)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			if (update_counts(g, i, j) != 0)
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

/*
** update_counts
** -------------
** Analyzes a map cell at position (i, j).
** - Verifies that the character is valid
** - Updates counters nb_p / nb_e / nb_c
** - If it is the player 'P', also stores its position (player_x, player_y)
**
** Return:
** - 1 if character is invalid
** - 0 if OK
*/
int	update_counts(t_game *g, int i, int j)
{
	char	c;

	c = g->map[i][j];
	if (is_valid_char(c) == 0)
	{
		ft_printf("Error\nInvalid character in map\n");
		return (1);
	}
	if (c == 'P')
	{
		g->nb_p += 1;
		g->player_x = j;
		g->player_y = i;
	}
	else if (c == 'E')
		g->nb_e += 1;
	else if (c == 'C')
		g->nb_c += 1;
	return (0);
}

/*
** check_counts
** ------------
** Checks that the map meets the subject constraints:
** - exactly 1 player (P)
** - exactly 1 exit (E)
** - at least 1 collectible (C)
**
** Prints an explicit error message if a condition is not met.
**
** Return:
** - 1 on error
** - 0 if OK
*/
int	check_counts(t_game *g)
{
	if (g->nb_p != 1)
	{
		ft_printf("Error\nOnly 1 Player Please !\n");
		return (1);
	}
	if (g->nb_e != 1)
	{
		ft_printf("Error\nOnly 1 Exit Please !\n");
		return (1);
	}
	if (g->nb_c < 1)
	{
		ft_printf("Error\n 1 or more Collectible Please !\n");
		return (1);
	}
	return (0);
}

/*
** free_copy
** ---------
** Frees a copied map (char **).
**
** Parameters:
** cpy = array of lines (char **)
** h   = number of lines to free (useful for partial allocation)
**
** - Free each line from 0 to h-1
** - Then free the cpy array itself
*/
void	free_copy(char **cpy, int h)
{
	int	i;

	if (cpy == NULL)
		return ;
	i = 0;
	while (i < h)
	{
		free(cpy[i]);
		i++;
	}
	free(cpy);
}
