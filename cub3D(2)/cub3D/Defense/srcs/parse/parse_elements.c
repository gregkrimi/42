/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/13 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
	return (-1);
}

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

int	all_elements_set(t_config *cfg)
{
	return (cfg->tex_set[0] && cfg->tex_set[1] && cfg->tex_set[2]
		&& cfg->tex_set[3] && cfg->floor_set && cfg->ceil_set);
}
