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

/*
** Only these four are needed: libft (our own string/list helpers), mlx (the
** graphics library), math.h (sin/cos/fabs/floor) and fcntl.h (open's O_RDONLY).
** <errno.h> and <string.h> used to be included here and nothing referenced
** them — the project never touches errno, and every string routine it calls is
** an ft_ one. <string.h> in particular only invited a libc call the subject's
** allowed-function list does not permit.
*/
# include "libft.h"
# include <mlx.h>
# include <math.h>
# include <fcntl.h>

/*
** ============================================================================
**  cub3D — a Wolfenstein-style raycaster.
**
**  The program reads a .cub scene file (wall textures, floor/ceiling colors,
**  and a 2D grid map), then renders a first-person 3D view of that maze using
**  raycasting: for each vertical column of the screen, cast one ray from the
**  player into the map, find the first wall it hits (DDA), and draw a textured
**  vertical strip whose height is inversely proportional to the wall distance.
** ============================================================================
*/

/* ----- Window & rendering constants -------------------------------------- */
# define WIN_W 1280
# define WIN_H 720
# define WIN_TITLE "cub3D"

/* Movement (cells) and rotation (radians) per key event — each press or
** auto-repeat. The render loop draws; it never moves the player. */
# define MOVE_SPEED 0.07
# define ROT_SPEED 0.045

/* Texture face indices (also the order textures are stored in game->tex[]). */
# define TEX_NO 0
# define TEX_SO 1
# define TEX_WE 2
# define TEX_EA 3

/* X11 key codes (Linux miniLibX). */
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_Z 122
# define KEY_Q 113
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

/* X11 event types / masks. */
# define EVT_KEY_PRESS 2
# define EVT_DESTROY 17
# define MASK_KEY_PRESS 1
# define MASK_STRUCTURE 131072

/* ----- Map cell characters ----------------------------------------------- */
# define CH_EMPTY '0'
# define CH_WALL '1'
# define CH_SPACE ' '

/*
** Limits the .xpm pre-check (init/xpm_check.c) accepts before handing a
** texture to MiniLibX: side length in pixels, palette size, characters per
** pixel, file size in bytes.
*/
# define XPM_MAX_SIDE 4096
# define XPM_MAX_COLORS 65536
# define XPM_MAX_CPP 4
# define XPM_MAX_BYTES 268435456

/*
** t_img — an mlx image plus the metadata needed to write its pixels directly.
**   Used both for the frame buffer (what we draw and blit) and for each loaded
**   wall texture. addr is the raw pixel memory; w/h are the image dimensions.
*/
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

/*
** t_player — the camera. pos is the player's position in map coordinates
**   (floating point: integer part = cell, fraction = position within it).
**   dir is the unit vector the player faces; plane is the camera plane
**   (perpendicular to dir), whose length sets the field of view (~66 deg).
*/
typedef struct s_player
{
	double	posx;
	double	posy;
	double	dirx;
	double	diry;
	double	planex;
	double	planey;
}	t_player;

/*
** t_map — the parsed grid. grid is an array of `height` strings; rows may have
**   different lengths (ragged), and spaces are valid cells. width is the
**   longest row. Cell access must bounds-check against each row's own length,
**   which row_len[i] holds: measured once in finalize_map, because the ray
**   march checks a bound on every step, and an ft_strlen there made each frame
**   cost O(row length) per step — a 300x300 map rendered at 2 to 4 fps.
*/
typedef struct s_map
{
	char	**grid;
	int		*row_len;
	int		width;
	int		height;
}	t_map;

/*
** t_config — everything parsed from the scene file's element lines: the four
**   texture paths (indexed by TEX_*), the floor/ceiling colors (packed
**   0x00RRGGBB), and "seen" flags so we can detect missing or duplicate
**   elements during parsing.
*/
typedef struct s_config
{
	char	*tex_path[4];
	int		floor_color;
	int		ceil_color;
	int		tex_set[4];
	int		floor_set;
	int		ceil_set;
}	t_config;

/*
** t_ray — scratch state for casting one ray (one screen column). Holds the
**   ray direction, the current map cell, the DDA step bookkeeping, and the
**   resulting wall distance / hit side / strip extents. Recomputed per column.
*/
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

/*
** t_game — the whole program state, threaded through every function.
**   scene_bytes is the scene file's size and read_bytes what the parser
**   actually received; parse_scene refuses the scene if they differ.
*/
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

/* ----- parse/ ------------------------------------------------------------- */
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

/* ----- init/ -------------------------------------------------------------- */
int		init_game(t_game *game);
int		load_textures(t_game *game);
int		xpm_is_valid(char *path);
char	*xpm_read_file(char *path);
char	*xpm_next_string(char *buf, int *pos);

/* ----- render/ ------------------------------------------------------------ */
int		render_frame(t_game *game);
int		is_wall(t_game *game, int mapx, int mapy);
void	cast_column(t_game *game, int x);
void	draw_column(t_game *game, int x, t_ray *ray);
void	put_pixel(t_img *img, int x, int y, int color);

/* ----- events/ ------------------------------------------------------------ */
int		on_key_press(int key, t_game *game);
int		on_destroy(t_game *game);

/* ----- cleanup/ ----------------------------------------------------------- */
int		error_exit(t_game *game, char *msg);
void	free_game(t_game *game);
void	free_split(char **arr);

#endif
