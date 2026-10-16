/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/13 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/13 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "libft.h"
# include <mlx.h>
# include <math.h>
# include <fcntl.h>

# define WIN_W 1280
# define WIN_H 720
# define WIN_TITLE "cub3D"

# define MOVE_SPEED 0.07
# define ROT_SPEED 0.045

# define TEX_NO 0
# define TEX_SO 1
# define TEX_WE 2
# define TEX_EA 3

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_Z 122
# define KEY_Q 113
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

# define EVT_KEY_PRESS 2
# define EVT_DESTROY 17
# define MASK_KEY_PRESS 1
# define MASK_STRUCTURE 131072

# define CH_EMPTY '0'
# define CH_WALL '1'
# define CH_SPACE ' '

# define XPM_MAX_SIDE 4096
# define XPM_MAX_COLORS 65536
# define XPM_MAX_CPP 4
# define XPM_MAX_BYTES 268435456

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		w;
	int		h;
}	t_img;

typedef struct s_player
{
	double	posx;
	double	posy;
	double	dirx;
	double	diry;
	double	planex;
	double	planey;
}	t_player;

typedef struct s_map
{
	char	**grid;
	int		*row_len;
	int		width;
	int		height;
}	t_map;

typedef struct s_config
{
	char	*tex_path[4];
	int		floor_color;
	int		ceil_color;
	int		tex_set[4];
	int		floor_set;
	int		ceil_set;
}	t_config;

typedef struct s_ray
{
	double	camerax;
	double	raydirx;
	double	raydiry;
	int		mapx;
	int		mapy;
	double	sidedistx;
	double	sidedisty;
	double	deltadistx;
	double	deltadisty;
	double	perpwalldist;
	int		stepx;
	int		stepy;
	int		side;
	int		lineheight;
	int		drawstart;
	int		drawend;
}	t_ray;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		frame;
	t_img		tex[4];
	t_player	player;
	t_map		map;
	t_config	cfg;
	long		scene_bytes;
	long		read_bytes;
}	t_game;

int		parse_scene(t_game *game, char *path);
char	*scene_line(t_game *game, int fd);
int		parse_element(t_game *game, char *line);
int		parse_color(t_config *cfg, char *line);
int		all_elements_set(t_config *cfg);
int		read_map(t_game *game, int fd, char *first_line);
int		validate_map(t_game *game);
int		find_player(t_game *game);
int		is_element_line(char *line);
int		line_is_blank(char *line);
void	drain_fd(int fd);

int		init_game(t_game *game);
int		load_textures(t_game *game);
int		xpm_is_valid(char *path);
char	*xpm_read_file(char *path);
char	*xpm_next_string(char *buf, int *pos);

int		render_frame(t_game *game);
int		is_wall(t_game *game, int mapx, int mapy);
void	cast_column(t_game *game, int x);
void	draw_column(t_game *game, int x, t_ray *ray);
void	put_pixel(t_img *img, int x, int y, int color);

int		on_key_press(int key, t_game *game);
int		on_destroy(t_game *game);

int		error_exit(t_game *game, char *msg);
void	free_game(t_game *game);
void	free_split(char **arr);

#endif
