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
**  cub3D (bonus) — the mandatory Wolfenstein-style raycaster plus the bonus
**  features: wall collisions (already in mandatory), a top-down minimap,
**  doors that open and close, and mouse-look rotation.
**
**  The bonus scene format extends the mandatory one with two texture elements,
**  "DO" (closed door) and "OD" (open door frame, see-through where it is
**  DOOR_ALPHA), and a seventh map character, 'D', marking a (closed) door cell.
**  Internally an opened door becomes 'd' so the raycaster and collision both
**  treat it as walkable floor.
** ============================================================================
*/

/* ----- Window & rendering constants -------------------------------------- */
# define WIN_W 1280
# define WIN_H 720
# define WIN_TITLE "cub3D (bonus)"

/* Movement (cells) and rotation (radians) per key event — each press or
** auto-repeat. The render loop draws; it never moves the player. */
# define MOVE_SPEED 0.105
# define ROT_SPEED 0.045

/* Mouse-look sensitivity: radians of rotation per pixel of motion. */
# define MOUSE_SENS 0.000375

/* ----- Minimap (top-left overlay) ---------------------------------------- */
/* Side of one map cell in pixels, and how many cells show around the player. */
# define MINI_TILE 10
# define MINI_RADIUS 6
# define MINI_MARGIN 12
# define MINI_FLOOR 0x222222
# define MINI_WALL 0xAAAAAA
# define MINI_DOOR 0xC8A24A
# define MINI_PLAYER 0xFF3030
# define MINI_BG 0x000000

/* Texture face indices (also the order textures are stored in game->tex[]). */
# define TEX_NO 0
# define TEX_SO 1
# define TEX_WE 2
# define TEX_EA 3
# define TEX_DOOR 4
# define TEX_DOOR_OPEN 5
# define TEX_COUNT 6

/* Sentinel colour in the open-door texture: these texels are NOT drawn, so the
** room behind the open doorway shows through the opening. */
# define DOOR_ALPHA 0xFF00FF
# define DOOR_LAYERS 16

/* X11 key codes (Linux miniLibX). */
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

/* X11 event types / masks. */
# define EVT_KEY_PRESS 2
# define EVT_MOTION 6
# define EVT_DESTROY 17
# define MASK_KEY_PRESS 1
# define MASK_POINTER 64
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
# define CH_DOOR 'D'
# define CH_DOOR_OPEN 'd'

/*
** t_img — an mlx image plus the metadata needed to write its pixels directly.
**   Used both for the frame buffer (what we draw and blit) and for each loaded
**   wall/door texture. addr is the raw pixel memory; w/h are the dimensions.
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
** t_config — everything parsed from the scene file's element lines: the six
**   texture paths (indexed by TEX_*, both door states included), the
**   floor/ceiling colors (packed 0x00RRGGBB), and "seen" flags so we can
**   detect missing or duplicate elements during parsing.
*/
typedef struct s_config
{
	char	*tex_path[TEX_COUNT];
	int		floor_color;
	int		ceil_color;
	int		tex_set[TEX_COUNT];
	int		floor_set;
	int		ceil_set;
}	t_config;

/*
** t_ray — scratch state for casting one ray (one screen column). Holds the
**   ray direction, the current map cell, the DDA step bookkeeping, and the
**   resulting wall distance / hit side / strip extents. dsides/ddists list,
**   nearest first, the OPEN doors the ray crossed before the solid wall (up to
**   DOOR_LAYERS, dcount of them), so each see-through frame can be overlaid at
**   its own distance, farthest first. dside/ddist hold the one being drawn.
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
	int		dcount;
	int		dsides[DOOR_LAYERS];
	double	ddists[DOOR_LAYERS];
	int		dside;
	double	ddist;
}	t_ray;

/*
** t_game — the whole program state, threaded through every function. mouse_on
**   tracks whether mouse-look is active — M toggles it, and off frees the
**   cursor so the window frame and its close button can be reached. mouse_x
**   is the cursor column reported by the previous motion event, so each event
**   rotates by the travelled delta (x - mouse_x) — always in the direction the
**   mouse actually moved. scene_bytes is the scene file's size and
**   read_bytes what the parser actually received; parse_scene refuses the
**   scene if they differ.
*/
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
int		tex_pixel(t_img *tex, int x, int y);
void	draw_minimap(t_game *game);
void	record_door(t_game *game, t_ray *ray);
void	draw_door_overlay(t_game *game, int x, t_ray *ray);
void	set_strip(t_ray *ray, double dist);

/* ----- events/ ------------------------------------------------------------ */
int		on_key_press(int key, t_game *game);
int		on_mouse_move(int x, int y, t_game *game);
void	toggle_mouse(t_game *game);
int		on_destroy(t_game *game);
void	rotate_player(t_player *p, double angle);
void	toggle_door(t_game *game);

/* ----- cleanup/ ----------------------------------------------------------- */
int		error_exit(t_game *game, char *msg);
void	free_game(t_game *game);
void	free_split(char **arr);

#endif
