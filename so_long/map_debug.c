/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_debug.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:25:57 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 14:25:58 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** print_map_file
** --------------
** Opens the map file and prints its raw contents to stdout.
** Mainly for debug: check that the file is read correctly.
**
** - Open the file read-only (O_RDONLY)
** - Read line by line with get_next_line
** - Write each line as-is then free it
** - Close the file at the end
*/
void	print_map_file(char *path)
{
	int		fd;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		ft_putstr_fd("Error\nCannot open file\n", 2);
		return ;
	}
	line = get_next_line(fd);
	while (line != NULL)
	{
		write(1, line, ft_strlen(line));
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}

/*
** print_map
** ---------
** Prints the loaded map (g->map) line by line, then prints
** its dimensions (width, height).
** Useful for debug after load_map.
*/
void	print_map(t_game *g)
{
	int	i;

	i = 0;
	while (i < g->height)
	{
		ft_printf("%s\n", g->map[i]);
		i++;
	}
	ft_printf("width=%d height=%d\n", g->width, g->height);
}
