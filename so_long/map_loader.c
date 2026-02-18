/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_loader.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/18 14:26:11 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/18 15:25:22 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** remove_newline
** --------------
** get_next_line often returns lines with '\n' at the end.
** This function removes that '\n' to keep a clean map line.
**
** Example:
** "11101\n" becomes "11101"
*/
void	remove_newline(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == '\n')
		{
			s[i] = '\0';
			return ;
		}
		i++;
	}
}

/*
** push_line
** ---------
** Adds a new line into the dynamic g->map array.
** Allocate a new array, copy the old pointers,
** add the new line, then free the old array.
** count + 2: +1 for the new line, +1 for the NULL terminator.
**
** Steps:
** - copy existing line pointers into the new array
** - append the new line at index count
** - NULL-terminate the array
** - free the old array container (lines are kept)
*/
char	**push_line(char **map, char *line, int count)
{
	char	**new_map;
	int		i;

	new_map = malloc(sizeof(char *) * (count + 2));
	if (!new_map)
		return (NULL);
	i = 0;
	while (i < count)
	{
		new_map[i] = map[i];
		i++;
	}
	new_map[count] = line;
	new_map[count + 1] = NULL;
	free(map);
	return (new_map);
}

/*
** append_loaded_line
** ------------------
** Processes a line read from the file:
** - remove the '\n' (from get next line)
** - add it to the map
** - update the height
*/
int	append_loaded_line(t_game *g, char *line, int fd)
{
	char	**new_map;

	remove_newline(line);
	new_map = push_line(g->map, line, g->height);
	if (!new_map)
	{
		ft_printf("Error\nMemory allocation failed while loading map\n");
		free(line);
		close(fd);
		return (1);
	}
	g->map = new_map;
	g->height++;
	return (0);
}

/*
** load_map
** --------
** Reads the full .ber file and builds g->map.
** At the end:
** - g->height has the number of lines
** - g->width has the width of the first line
**
** Return:
** - 0 on success
** - 1 on error (open, malloc, empty map)
*/
int	load_map(t_game *g, char *path)
{
	int		fd;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (ft_printf("Error\nCannot open map file\n"), 1);
	line = get_next_line(fd);
	while (line)
	{
		if (append_loaded_line(g, line, fd) != 0)
			return (1);
		line = get_next_line(fd);
	}
	close(fd);
	if (g->height == 0)
		return (ft_printf("Error\nMap is empty\n"), 1);
	g->width = ft_strlen(g->map[0]);
	return (0);
}
