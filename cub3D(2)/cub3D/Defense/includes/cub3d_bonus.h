/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "libft.h"
# include <mlx.h>
# include <math.h>
# include <fcntl.h>

# define WIN_W 1280
# define WIN_H 720
# define WIN_TITLE "cub3D (bonus)"

# define MOVE_SPEED 0.105
# define ROT_SPEED 0.045

# define MOUSE_SENS 0.000375

# define MINI_TILE 10
# define MINI_RADIUS 6
# define MINI_MARGIN 12
# define MINI_FLOOR 0x222222
# define MINI_WALL 0xAAAAAA
# define MINI_DOOR 0xC8A24A
# define MINI_PLAYER 0xFF3030
# define MINI_BG 0x000000

# define TEX_NO 0
# define TEX_SO 1
# define TEX_WE 2
# define TEX_EA 3
# define TEX_DOOR 4
# define TEX_DOOR_OPEN 5
# define TEX_COUNT 6

# define DOOR_ALPHA 0xFF00FF
# define DOOR_LAYERS 16

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_Z 122
# define KEY_Q 113
# define KEY_E 101
# define KEY_SPACE 32
# define KEY_M 109
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

# define EVT_KEY_PRESS 2
# define EVT_MOTION 6
# define EVT_DESTROY 17
# define MASK_KEY_PRESS 1
# define MASK_POINTER 64
# define MASK_STRUCTURE 131072

# define CH_EMPTY '0'
# define CH_WALL '1'
# define CH_SPACE ' '

# define XPM_MAX_SIDE 4096
# define XPM_MAX_COLORS 65536
# define XPM_MAX_CPP 4
# define XPM_MAX_BYTES 268435456
# define CH_DOOR 'D'
# define CH_DOOR_OPEN 'd'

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
	char	*tex_path[TEX_COUNT];
	int		floor_color;
	int		ceil_color;
	int		tex_set[TEX_COUNT];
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
	int		dcount;
	int		dsides[DOOR_LAYERS];
	double	ddists[DOOR_LAYERS];
	int		dside;
	double	ddist;
}	t_ray;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		frame;
	t_img		tex[TEX_COUNT];
	t_player	player;
	t_map		map;
	t_config	cfg;
	int			mouse_on;
	int			mouse_x;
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
int		tex_pixel(t_img *tex, int x, int y);
void	draw_minimap(t_game *game);
void	record_door(t_game *game, t_ray *ray);
void	draw_door_overlay(t_game *game, int x, t_ray *ray);
void	set_strip(t_ray *ray, double dist);

int		on_key_press(int key, t_game *game);
int		on_mouse_move(int x, int y, t_game *game);
void	toggle_mouse(t_game *game);
int		on_destroy(t_game *game);
void	rotate_player(t_player *p, double angle);
void	toggle_door(t_game *game);

int		error_exit(t_game *game, char *msg);
void	free_game(t_game *game);
void	free_split(char **arr);

#endif
