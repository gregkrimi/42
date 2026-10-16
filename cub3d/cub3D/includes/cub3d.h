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
# include <errno.h>
# include <string.h>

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

/* Movement (cells per frame) and rotation (radians per frame) speeds. */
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
**   longest row. Cell access must bounds-check against each row's own length.
*/
typedef struct s_map
{
	char	**grid;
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
}	t_game;

/* ----- parse/ ------------------------------------------------------------- */
int		parse_scene(t_game *game, char *path);
int		parse_element(t_game *game, char *line);
int		parse_texture(t_config *cfg, char *line);
int		parse_color(t_config *cfg, char *line);
int		all_elements_set(t_config *cfg);
int		read_map(t_game *game, int fd, char *first_line);
int		validate_map(t_game *game);
int		find_player(t_game *game);
void	set_player_dir(t_player *p, char c);
int		is_element_line(char *line);
int		line_is_blank(char *line);
void	drain_fd(int fd);

/* ----- init/ -------------------------------------------------------------- */
int		init_game(t_game *game);
int		load_textures(t_game *game);

/* ----- render/ ------------------------------------------------------------ */
int		render_frame(t_game *game);
int		is_wall(t_game *game, int mapx, int mapy);
void	cast_column(t_game *game, int x);
void	draw_column(t_game *game, int x, t_ray *ray);
void	put_pixel(t_img *img, int x, int y, int color);
int		tex_pixel(t_img *tex, int x, int y);

/* ----- events/ ------------------------------------------------------------ */
int		on_key_press(int key, t_game *game);
int		on_destroy(t_game *game);
void	move_player(t_game *game, double mvx, double mvy);
void	rotate_player(t_player *p, double angle);

/* ----- cleanup/ ----------------------------------------------------------- */
int		error_exit(t_game *game, char *msg);
void	free_game(t_game *game);
void	free_split(char **arr);

#endif
