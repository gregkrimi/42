/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_shape.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:38:54 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 14:38:55 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** free_map
** --------
** Frees the map stored in g->map.
** - Free each line (char *)
** - Then free the array of pointers (char **)
**
** Assumes g->height matches the number of allocated lines.
*/
void	free_map(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->height)
	{
		free(g->map[i]);
		i++;
	}
	free(g->map);
}

/*
** check_rectangle
** --------------
** Checks that the map is rectangular:
** all lines must have exactly g->width characters.
**
** Return:
** - 1 if the map is not rectangular (and prints an error)
** - 0 if OK
*/
int	check_rectangle(t_game *g)
{
	int	i;
	int	len;

	i = 0;
	while (i < g->height)
	{
		len = ft_strlen(g->map[i]);
		if (len != g->width)
		{
			ft_printf("Error\nMap is not rectangular\n");
			return (1);
		}
		i++;
	}
	return (0);
}

/*
** check_row
** ---------
** Checks that a full row contains only walls ('1').
** Used to test the first and last line of the map.
**
** row   = row to check
** width = number of characters to check
**
** Return:
** - 1 if a cell is not '1'
** - 0 if all are '1'
*/
int	check_row(char *row, int width)
{
	int	i;

	i = 0;
	while (i < width)
	{
		if (row[i] != '1')
			return (1);
		i++;
	}
	return (0);
}

/*
** check_cols
** ----------
** Checks that the left and right borders of the map are walls ('1')
** for each row.
**
** Return:
** - 1 if a wall is missing on one of the columns (left/right)
** - 0 if OK
*/
int	check_cols(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->height)
	{
		if (g->map[i][0] != '1')
			return (1);
		if (g->map[i][g->width - 1] != '1')
			return (1);
		i++;
	}
	return (0);
}

/*
** check_walls
** -----------
** Checks that the map is enclosed by walls:
** - first row: all '1'
** - last row: all '1'
** - first and last column: '1' everywhere
**
** Return:
** - 1 if the map is not enclosed
** - 0 if OK
*/
int	check_walls(t_game *g)
{
	if (check_row(g->map[0], g->width) || check_row(g->map[g->height - 1],
			g->width) || check_cols(g))
	{
		ft_printf("Error\nMap is not enclosed by walls\n");
		return (1);
	}
	return (0);
}
