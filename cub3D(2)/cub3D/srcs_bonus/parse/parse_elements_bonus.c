/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** tex_index — map a texture identifier (after leading whitespace) to its
**   TEX_* slot, or -1 if the line isn't a texture element. The bonus adds the
**   "DO" (closed) and "OD" (open) door textures to the four wall textures.
*/
static int	tex_index(char *line)
{
	while (*line == ' ' || *line == '\t')
		line++;
	if (!ft_strncmp(line, "NO", 2))
		return (TEX_NO);
	if (!ft_strncmp(line, "SO", 2))
		return (TEX_SO);
	if (!ft_strncmp(line, "WE", 2))
		return (TEX_WE);
	if (!ft_strncmp(line, "EA", 2))
		return (TEX_EA);
	if (!ft_strncmp(line, "DO", 2))
		return (TEX_DOOR);
	if (!ft_strncmp(line, "OD", 2))
		return (TEX_DOOR_OPEN);
	return (-1);
}

/*
** extract_path — return a freshly allocated copy of the path that follows the
**   2-char identifier: skip leading whitespace, the identifier, and the
**   separating whitespace, then trim trailing whitespace/newline. NULL if the
**   path is empty or allocation fails.
*/
static char	*extract_path(char *line)
{
	int	len;

	while (*line == ' ' || *line == '\t')
		line++;
	line += 2;
	while (*line == ' ' || *line == '\t')
		line++;
	len = ft_strlen(line);
	while (len > 0 && (line[len - 1] == ' ' || line[len - 1] == '\t'
			|| line[len - 1] == '\n'))
		len--;
	if (len == 0)
		return (NULL);
	return (ft_substr(line, 0, len));
}

/*
** parse_texture — store the path for a NO/SO/WE/EA/DO/OD line. Rejects a
**   duplicate identifier and an empty/invalid path. Returns 0 on success, -1
**   otherwise.
*/
static int	parse_texture(t_config *cfg, char *line)
{
	int	idx;

	idx = tex_index(line);
	if (idx < 0 || cfg->tex_set[idx])
		return (-1);
	cfg->tex_path[idx] = extract_path(line);
	if (!cfg->tex_path[idx])
		return (-1);
	cfg->tex_set[idx] = 1;
	return (0);
}

/*
** parse_element — dispatch one element line to the texture or color parser.
**   (is_element_line already guaranteed it is one of the elements.)
*/
int	parse_element(t_game *game, char *line)
{
	char	*p;

	p = line;
	while (*p == ' ' || *p == '\t')
		p++;
	if (*p == 'F' || *p == 'C')
		return (parse_color(&game->cfg, line));
	return (parse_texture(&game->cfg, line));
}

/*
** all_elements_set — true only when all four wall textures, both door textures
**   (closed DO + open OD), and both colors have been parsed; the gate that must
**   pass before the map may be read.
*/
int	all_elements_set(t_config *cfg)
{
	return (cfg->tex_set[TEX_NO] && cfg->tex_set[TEX_SO]
		&& cfg->tex_set[TEX_WE] && cfg->tex_set[TEX_EA]
		&& cfg->tex_set[TEX_DOOR] && cfg->tex_set[TEX_DOOR_OPEN]
		&& cfg->floor_set && cfg->ceil_set);
}
