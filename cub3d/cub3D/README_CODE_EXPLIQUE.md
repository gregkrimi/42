# README_CODE_EXPLIQUE — cub3D, code puis explication

Ce livre couvre le code applicatif réel : Makefile, deux headers, 36 sources et 125 fonctions. Chaque fonction originale précède immédiatement son explication. Les bannières/commentaires 42 sont omis car ils ne sont pas exécutables. Les dépendances embarquées `libft/` et `minilibx/` sont expliquées à leurs points d’appel, sans reproduire leur implémentation tierce.

## Table des matières

1. Concepts C
2. Makefile
3. Headers et structures
4. Sources obligatoires
5. Sources bonus
6. Mémoire, erreurs, exécution et couverture

# 1. Concepts C

Un pointeur contient une adresse; `p->m` déréférence puis accède à un membre, tandis que `objet.m` part d’un objet direct. Un `char **` est ici un tableau de lignes ou un paramètre permettant de changer un pointeur appelant. Les locales vivent sur la pile; les blocs de `malloc`/libft/GNL vivent sur le tas jusqu’à `free`. Une fonction `static` reste visible dans son fichier. Un cast `(int)posx` transforme une position continue en indice. Un callback est un pointeur de fonction gardé par MLX. Un fd est l’entier rendu par `open`. Les décalages de bits rangent R, G et B dans un entier.

# 2. Fichier : Makefile

```makefile
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::     #
#    Makefile                                           :+:      :+:    :+:     #
#                                                     +:+ +:+         +:+       #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+          #
#                                                 +#+#+#+#+#+   +#+             #
#    Created: 2026/06/13 00:00:00 by nlouis-a          #+#    #+#               #
#    Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr         #
#                                                                              #
# **************************************************************************** #

# =============================================================================
#  cub3D Makefile
# =============================================================================
#
#  Two binaries from the same libft + minilibx:
#    cub3D        — mandatory raycaster        (srcs/,        `make`)
#    cub3D_bonus  — minimap/doors/mouse-look   (srcs_bonus/,  `make bonus`)
#
#  Object files mirror the source tree under build/ (e.g. srcs/render/draw.c
#  -> build/srcs/render/draw.o), so `make clean` is one `rm -rf build`. Header
#  dependencies are tracked automatically with -MMD -MP: each .o gets a sibling
#  .d listing the headers it included, so touching cub3d.h recompiles only the
#  files that use it.
#
#  Terminal output is kept clean: every recipe line is `@`-silenced and prints
#  its own coloured "[cub3D] ..." status line instead of echoing the full
#  compiler command. Recursive sub-makes use --no-print-directory.
# =============================================================================

NAME		= cub3D
NAME_BONUS	= cub3D_bonus

# ----- toolchain -------------------------------------------------------------
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
DEPFLAGS	= -MMD -MP

# ----- libraries -------------------------------------------------------------
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a
MLX_DIR		= minilibx
MLX			= $(MLX_DIR)/libmlx.a
MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

INCLUDES	= -Iincludes -I$(LIBFT_DIR) -I$(MLX_DIR)

# ----- build tree ------------------------------------------------------------
BUILD_DIR	= build

# ----- mandatory sources -----------------------------------------------------
SRCS		= srcs/main.c \
			  srcs/init/init.c \
			  srcs/render/render.c \
			  srcs/render/raycast.c \
			  srcs/render/draw.c \
			  srcs/init/textures.c \
			  srcs/parse/parse.c \
			  srcs/parse/parse_elements.c \
			  srcs/parse/parse_color.c \
			  srcs/parse/parse_map.c \
			  srcs/parse/parse_validate.c \
			  srcs/parse/parse_player.c \
			  srcs/parse/parse_utils.c \
			  srcs/events/events.c \
			  srcs/cleanup/cleanup.c \
			  srcs/cleanup/error.c

# ----- bonus sources ---------------------------------------------------------
SRCS_BONUS	= srcs_bonus/main_bonus.c \
			  srcs_bonus/init/init_bonus.c \
			  srcs_bonus/init/textures_bonus.c \
			  srcs_bonus/render/render_bonus.c \
			  srcs_bonus/render/raycast_bonus.c \
			  srcs_bonus/render/draw_bonus.c \
			  srcs_bonus/render/door_bonus.c \
			  srcs_bonus/render/minimap_bonus.c \
			  srcs_bonus/parse/parse_bonus.c \
			  srcs_bonus/parse/parse_elements_bonus.c \
			  srcs_bonus/parse/parse_color_bonus.c \
			  srcs_bonus/parse/parse_map_bonus.c \
			  srcs_bonus/parse/parse_validate_bonus.c \
			  srcs_bonus/parse/parse_player_bonus.c \
			  srcs_bonus/parse/parse_utils_bonus.c \
			  srcs_bonus/events/events_bonus.c \
			  srcs_bonus/events/mouse_bonus.c \
			  srcs_bonus/events/doors_bonus.c \
			  srcs_bonus/cleanup/cleanup_bonus.c \
			  srcs_bonus/cleanup/error_bonus.c

# ----- derived lists ---------------------------------------------------------
OBJS		= $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS		= $(OBJS:.o=.d)
OBJS_BONUS	= $(SRCS_BONUS:%.c=$(BUILD_DIR)/%.o)
DEPS_BONUS	= $(OBJS_BONUS:.o=.d)

# ----- coloured status output ------------------------------------------------
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
CYAN		= \033[0;36m
RESET		= \033[0m

# ----- rules -----------------------------------------------------------------
all: $(NAME)

bonus: $(NAME_BONUS)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)
	@printf "$(GREEN)[cub3D]$(RESET) $(NAME) ready\n"

$(NAME_BONUS): $(LIBFT) $(MLX) $(OBJS_BONUS)
	@$(CC) $(CFLAGS) $(OBJS_BONUS) $(LIBFT) $(MLX_FLAGS) -o $(NAME_BONUS)
	@printf "$(GREEN)[cub3D]$(RESET) $(NAME_BONUS) (bonus) ready\n"

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

$(MLX):
	@$(MAKE) -C $(MLX_DIR) --no-print-directory >/dev/null 2>&1

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@printf "$(CYAN)[cub3D]$(RESET) compiling %s\n" "$<"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@rm -rf $(BUILD_DIR)
	@printf "$(YELLOW)[cub3D]$(RESET) build artifacts removed\n"

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@rm -f $(NAME) $(NAME_BONUS)
	@printf "$(YELLOW)[cub3D]$(RESET) $(NAME) + $(NAME_BONUS) removed\n"

re: fclean all

norm:
	@output=$$(norminette srcs srcs_bonus includes 2>&1); \
	echo "$$output" | grep -v "^Setting locale" || true; \
	if echo "$$output" | grep -qE "^Error|: Error!"; then \
		printf "$(YELLOW)[cub3D]$(RESET) norm errors found\n"; \
		exit 1; \
	else \
		printf "$(GREEN)[cub3D]$(RESET) norm clean\n"; \
	fi

-include $(DEPS)
-include $(DEPS_BONUS)

.PHONY: all bonus clean fclean re norm
```

## Explication détaillée

`NAME/NAME_BONUS` nomment les exécutables; `CC/CFLAGS` imposent cc et les avertissements stricts; `SRCS/OBJS` listent sources puis objets; `INCLUDES` donne les headers; `LIBFT/MLX_FLAGS` construisent et lient libft, MLX, X11, Xext et libm. La règle `%.o: %.c` compile chaque source sous `build/`. `all`, `bonus`, `clean`, `fclean`, `re`, `norm` sont des cibles; `.PHONY` indique qu’elles ne représentent pas des fichiers. Exemple de lien : `cc -Wall -Wextra -Werror build/srcs/...o libft/libft.a -Lminilibx -lmlx -lXext -lX11 -lm -o cub3D`.

# 3. Headers

## Code original : includes/cub3d.h

```c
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
```

## Explication

Le garde empêche la double inclusion. Les macros fixent fenêtre, vitesses, indices, touches, événements et caractères. `t_img` possède handle/buffer/métadonnées; `t_player` position/direction/plan; `t_map` les lignes irrégulières; `t_config` chemins/couleurs/drapeaux; `t_ray` le DDA d’une colonne; `t_game` agrège et possède l’état. Les prototypes relient les dossiers.

## Code original : includes/cub3d_bonus.h

```c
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
# include <errno.h>
# include <string.h>

/*
** ============================================================================
**  cub3D (bonus) — the mandatory Wolfenstein-style raycaster plus the bonus
**  features: wall collisions (already in mandatory), a top-down minimap,
**  doors that open and close, and mouse-look rotation.
**
**  The bonus scene format extends the mandatory one with a fifth texture
**  element, "DO", giving the door texture, and a fifth map character, 'D',
**  marking a (closed) door cell. Internally an opened door becomes 'd' so the
**  raycaster and collision both treat it as walkable floor.
** ============================================================================
*/

/* ----- Window & rendering constants -------------------------------------- */
# define WIN_W 1280
# define WIN_H 720
# define WIN_TITLE "cub3D (bonus)"

/* Movement (cells per frame) and rotation (radians per frame) speeds. */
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

/* X11 key codes (Linux miniLibX). */
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_E 101
# define KEY_SPACE 32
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
**   longest row. Cell access must bounds-check against each row's own length.
*/
typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

/*
** t_config — everything parsed from the scene file's element lines: the five
**   texture paths (indexed by TEX_*, including the door), the floor/ceiling
**   colors (packed 0x00RRGGBB), and "seen" flags so we can detect missing or
**   duplicate elements during parsing.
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
**   resulting wall distance / hit side / strip extents. dhit/dside/ddist record
**   the first OPEN door the ray crossed before the solid wall, so its
**   see-through texture can be overlaid at the right distance. Per column.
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
	int		dhit;
	int		dside;
	double	ddist;
}	t_ray;

/*
** t_game — the whole program state, threaded through every function. mouse_on
**   tracks whether mouse-look is active; mouse_x is the cursor column reported
**   by the previous motion event, so each event rotates by the travelled delta
**   (x - mouse_x) — always in the direction the mouse actually moved.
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
int		is_door(char c);
void	cast_column(t_game *game, int x);
void	draw_column(t_game *game, int x, t_ray *ray);
void	put_pixel(t_img *img, int x, int y, int color);
int		tex_pixel(t_img *tex, int x, int y);
void	draw_minimap(t_game *game);
void	record_door(t_game *game, t_ray *ray);
void	draw_door_overlay(t_game *game, int x, t_ray *ray);

/* ----- events/ ------------------------------------------------------------ */
int		on_key_press(int key, t_game *game);
int		on_mouse_move(int x, int y, t_game *game);
int		on_destroy(t_game *game);
void	move_player(t_game *game, double mvx, double mvy);
void	rotate_player(t_player *p, double angle);
void	toggle_door(t_game *game);

/* ----- cleanup/ ----------------------------------------------------------- */
int		error_exit(t_game *game, char *msg);
void	free_game(t_game *game);
void	free_split(char **arr);

#endif
```

## Explication

Le bonus ajoute six textures, D/d, transparence magenta, mini-carte, souris, trois champs de porte dans `t_ray` et deux champs souris dans `t_game`. Les structures identiques sont redéclarées car les exécutables sont séparés.

| Membre | Initialisé par | Lu/modifié par | Propriété |
|---|---|---|---|
| image ptr/addr | MLX | rendu/texture | destroy image |
| player pos/dir/plane | find_player | mouvement/rayons | inclus dans game |
| map.grid | read_map | validation/collision | free_split |
| cfg paths | parse_texture | load_textures | free_config |
| ray DDA/projection | init_ray/cast_column | draw_column | pile d’une colonne |
| mlx/win/frame/tex | init/load | boucle/nettoyage | game |

# 4. Sources obligatoires

# Fichier : srcs/main.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 2 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `has_cub_ext` (ligne 19)

```c
static int	has_cub_ext(char *path)
{
	int	len;

	len = ft_strlen(path);
	if (len < 5)
		return (0);
	return (ft_strncmp(path + len - 4, ".cub", 4) == 0);
}
```

### Rôle général

Cette fonction vérifie que le chemin possède un nom suivi du suffixe `.cub`.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *path` : chaîne C.

### Explication ligne par ligne

- `static int	has_cub_ext(char *path)` : déclare portée, retour, nom et paramètres.
- `int	len;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `len = ft_strlen(path);` : calcule la droite et range le résultat dans la cible gauche.
- `if (len < 5)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (ft_strncmp(path + len - 4, ".cub", 4) == 0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`, `ft_strncmp`. Appelée par `main` dans `srcs/main.c`.

### À retenir

La fonction `has_cub_ext` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `main` (ligne 38)

```c
int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	if (argc != 2)
		return (error_exit(&game, "usage: ./cub3D <scene.cub>"));
	if (!has_cub_ext(argv[1]))
		return (error_exit(&game, "scene file must end in .cub"));
	parse_scene(&game, argv[1]);
	if (init_game(&game))
		return (error_exit(&game, "mlx initialization failed"));
	if (load_textures(&game))
		return (error_exit(&game, "could not load a wall texture"));
	mlx_hook(game.win, EVT_KEY_PRESS, MASK_KEY_PRESS, on_key_press, &game);
	mlx_hook(game.win, EVT_DESTROY, MASK_STRUCTURE, on_destroy, &game);
	mlx_loop_hook(game.mlx, render_frame, &game);
	mlx_loop(game.mlx);
	return (0);
}
```

### Rôle général

Cette fonction ordonne la vie complète du processus.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `int argc` : entier servant d’indice, code, taille ou fd.
- `char **argv` : double pointeur/tableau de chaînes.

### Explication ligne par ligne

- `int	main(int argc, char **argv)` : déclare portée, retour, nom et paramètres.
- `t_game	game;` : déclare une variable locale de type `t_game`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `ft_bzero(&game, sizeof(t_game));` : appelle la fonction indiquée avec ces arguments.
- `if (argc != 2)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(&game, "usage: ./cub3D <scene.cub>"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!has_cub_ext(argv[1]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(&game, "scene file must end in .cub"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `parse_scene(&game, argv[1]);` : appelle la fonction indiquée avec ces arguments.
- `if (init_game(&game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(&game, "mlx initialization failed"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (load_textures(&game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(&game, "could not load a wall texture"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `mlx_hook(game.win, EVT_KEY_PRESS, MASK_KEY_PRESS, on_key_press, &game);` : appelle la fonction indiquée avec ces arguments.
- `mlx_hook(game.win, EVT_DESTROY, MASK_STRUCTURE, on_destroy, &game);` : appelle la fonction indiquée avec ces arguments.
- `mlx_loop_hook(game.mlx, render_frame, &game);` : appelle la fonction indiquée avec ces arguments.
- `mlx_loop(game.mlx);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_bzero`, `error_exit`, `has_cub_ext`, `parse_scene`, `init_game`, `load_textures`, `mlx_hook`, `mlx_loop_hook`, `mlx_loop`. Aucun appelant applicatif : point d’entrée ou fonction conservée pour MLX.

### À retenir

ordonne la vie complète du processus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/init/init.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 2 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `init_frame` (ligne 20)

```c
static int	init_frame(t_game *game)
{
	game->frame.ptr = mlx_new_image(game->mlx, WIN_W, WIN_H);
	if (!game->frame.ptr)
		return (-1);
	game->frame.addr = mlx_get_data_addr(game->frame.ptr, &game->frame.bpp,
			&game->frame.line_len, &game->frame.endian);
	game->frame.w = WIN_W;
	game->frame.h = WIN_H;
	return (0);
}
```

### Rôle général

Cette fonction crée le framebuffer et récupère ses métadonnées de pixels.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static int	init_frame(t_game *game)` : déclare portée, retour, nom et paramètres.
- `game->frame.ptr = mlx_new_image(game->mlx, WIN_W, WIN_H);` : calcule la droite et range le résultat dans la cible gauche.
- `if (!game->frame.ptr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `game->frame.addr = mlx_get_data_addr(game->frame.ptr, &game->frame.bpp,` : calcule la droite et range le résultat dans la cible gauche.
- `&game->frame.line_len, &game->frame.endian);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `game->frame.w = WIN_W;` : calcule la droite et range le résultat dans la cible gauche.
- `game->frame.h = WIN_H;` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `mlx_new_image`, `mlx_get_data_addr`. Appelée par `init_game` dans `srcs/init/init.c`.

### À retenir

La fonction `init_frame` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `init_game` (ligne 37)

```c
int	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (-1);
	game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, WIN_TITLE);
	if (!game->win)
		return (-1);
	if (init_frame(game))
		return (-1);
	return (0);
}
```

### Rôle général

Cette fonction crée le contexte, la fenêtre et l’image.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	init_game(t_game *game)` : déclare portée, retour, nom et paramètres.
- `game->mlx = mlx_init();` : calcule la droite et range le résultat dans la cible gauche.
- `if (!game->mlx)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, WIN_TITLE);` : calcule la droite et range le résultat dans la cible gauche.
- `if (!game->win)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (init_frame(game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `mlx_init`, `mlx_new_window`, `init_frame`. Appelée par `main` dans `srcs/main.c`.

### À retenir

crée le contexte, la fenêtre et l’image. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/init/textures.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 2 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `load_one` (ligne 20)

```c
static int	load_one(t_game *game, int idx)
{
	t_img	*tex;

	tex = &game->tex[idx];
	tex->ptr = mlx_xpm_file_to_image(game->mlx, game->cfg.tex_path[idx],
			&tex->w, &tex->h);
	if (!tex->ptr)
		return (-1);
	tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp, &tex->line_len,
			&tex->endian);
	if (!tex->addr)
		return (-1);
	return (0);
}
```

### Rôle général

Cette fonction charge une texture XPM dans la case demandée.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int idx` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	load_one(t_game *game, int idx)` : déclare portée, retour, nom et paramètres.
- `t_img	*tex;` : déclare un pointeur local de base `t_img`; il doit recevoir une adresse valide avant d’être déréférencé.
- `tex = &game->tex[idx];` : calcule la droite et range le résultat dans la cible gauche.
- `tex->ptr = mlx_xpm_file_to_image(game->mlx, game->cfg.tex_path[idx],` : calcule la droite et range le résultat dans la cible gauche.
- `&tex->w, &tex->h);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `if (!tex->ptr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp, &tex->line_len,` : calcule la droite et range le résultat dans la cible gauche.
- `&tex->endian);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `if (!tex->addr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `mlx_xpm_file_to_image`, `mlx_get_data_addr`. Appelée par `load_textures` dans `srcs/init/textures.c`.

### À retenir

La fonction `load_one` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `load_textures` (ligne 40)

```c
int	load_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (load_one(game, i))
			return (-1);
		i++;
	}
	return (0);
}
```

### Rôle général

Cette fonction charge toutes les textures XPM.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	load_textures(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < 4)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (load_one(game, i))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `load_one`. Appelée par `main` dans `srcs/main.c`.

### À retenir

charge toutes les textures XPM. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/parse/parse.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 2 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `handle_elements` (ligne 23)

```c
static int	handle_elements(t_game *game, int fd, char **map_first)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (line_is_blank(line))
			free(line);
		else if (!is_element_line(line))
			return (*map_first = line, 0);
		else if (parse_element(game, line))
			return (free(line), -1);
		else
			free(line);
		line = get_next_line(fd);
	}
	*map_first = NULL;
	return (0);
}
```

### Rôle général

Cette fonction lit la configuration jusqu’au début de carte.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int fd` : entier servant d’indice, code, taille ou fd.
- `char **map_first` : double pointeur/tableau de chaînes.

### Explication ligne par ligne

- `static int	handle_elements(t_game *game, int fd, char **map_first)` : déclare portée, retour, nom et paramètres.
- `char	*line;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.
- `while (line)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (line_is_blank(line))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `free(line);` : libère une allocation qui ne doit plus être utilisée.
- `else if (!is_element_line(line))` : teste cette alternative si les précédentes ont échoué.
- `return (*map_first = line, 0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `else if (parse_element(game, line))` : teste cette alternative si les précédentes ont échoué.
- `return (free(line), -1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `else` : traite le cas restant.
- `free(line);` : libère une allocation qui ne doit plus être utilisée.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.
- `*map_first = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `get_next_line`, `line_is_blank`, `free`, `is_element_line`, `parse_element`. Appelée par `parse_scene` dans `srcs/parse/parse.c`.

### À retenir

lit la configuration jusqu’au début de carte. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_scene` (ligne 50)

```c
int	parse_scene(t_game *game, char *path)
{
	int		fd;
	char	*first;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (error_exit(game, "cannot open scene file"));
	if (handle_elements(game, fd, &first))
		return (drain_fd(fd), close(fd),
			error_exit(game, "invalid or duplicate element"));
	if (!all_elements_set(&game->cfg) || !first)
	{
		free(first);
		drain_fd(fd);
		close(fd);
		return (error_exit(game, "missing element or empty map"));
	}
	if (read_map(game, fd, first))
		return (drain_fd(fd), close(fd),
			error_exit(game, "could not read map"));
	close(fd);
	if (validate_map(game))
		return (error_exit(game, "map is not closed or has bad characters"));
	if (find_player(game))
		return (error_exit(game, "map must contain exactly one player"));
	return (0);
}
```

### Rôle général

Cette fonction ouvre, analyse et valide la scène.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `char *path` : chaîne C.

### Explication ligne par ligne

- `int	parse_scene(t_game *game, char *path)` : déclare portée, retour, nom et paramètres.
- `int		fd;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `char	*first;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `fd = open(path, O_RDONLY);` : calcule la droite et range le résultat dans la cible gauche.
- `if (fd < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(game, "cannot open scene file"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (handle_elements(game, fd, &first))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (drain_fd(fd), close(fd),` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `error_exit(game, "invalid or duplicate element"));` : appelle la fonction indiquée avec ces arguments.
- `if (!all_elements_set(&game->cfg) || !first)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `free(first);` : libère une allocation qui ne doit plus être utilisée.
- `drain_fd(fd);` : appelle la fonction indiquée avec ces arguments.
- `close(fd);` : appelle la fonction indiquée avec ces arguments.
- `return (error_exit(game, "missing element or empty map"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (read_map(game, fd, first))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (drain_fd(fd), close(fd),` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `error_exit(game, "could not read map"));` : appelle la fonction indiquée avec ces arguments.
- `close(fd);` : appelle la fonction indiquée avec ces arguments.
- `if (validate_map(game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(game, "map is not closed or has bad characters"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (find_player(game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(game, "map must contain exactly one player"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `open`, `error_exit`, `handle_elements`, `drain_fd`, `close`, `all_elements_set`, `free`, `read_map`, `validate_map`, `find_player`. Appelée par `main` dans `srcs/main.c`.

### À retenir

ouvre, analyse et valide la scène. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/parse/parse_elements.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 5 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `tex_index` (ligne 19)

```c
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
```

### Rôle général

Cette fonction convertit l’identifiant de texture en constante d’indice.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *line` : chaîne C.

### Explication ligne par ligne

- `static int	tex_index(char *line)` : déclare portée, retour, nom et paramètres.
- `while (*line == ' ' || *line == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `if (!ft_strncmp(line, "NO", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_NO);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!ft_strncmp(line, "SO", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_SO);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!ft_strncmp(line, "WE", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_WE);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!ft_strncmp(line, "EA", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_EA);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strncmp`. Appelée par `parse_texture` dans `srcs/parse/parse_elements.c`.

### À retenir

La fonction `tex_index` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `extract_path` (ligne 40)

```c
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
```

### Rôle général

Cette fonction alloue le chemin situé après l’identifiant, sans les blancs finaux.

### Prototype, paramètres et retour

Retour `char *` : adresse ou NULL.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `static char	*extract_path(char *line)` : déclare portée, retour, nom et paramètres.
- `int	len;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `while (*line == ' ' || *line == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `line += 2;` : avance le pointeur de deux caractères pour sauter l’identifiant de texture.
- `while (*line == ' ' || *line == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `len = ft_strlen(line);` : calcule la droite et range le résultat dans la cible gauche.
- `while (len > 0 && (line[len - 1] == ' ' || line[len - 1] == '\t'` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `|| line[len - 1] == '\n'))` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `len--;` : fait avancer/reculer le compteur d’une unité.
- `if (len == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (NULL);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (ft_substr(line, 0, len));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`, `ft_substr`. Appelée par `parse_texture` dans `srcs/parse/parse_elements.c`.

### À retenir

La fonction `extract_path` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_texture` (ligne 62)

```c
int	parse_texture(t_config *cfg, char *line)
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
```

### Rôle général

Cette fonction associe un chemin alloué à son indice et pose le drapeau de présence.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_config *cfg` : adresse de la configuration.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	parse_texture(t_config *cfg, char *line)` : déclare portée, retour, nom et paramètres.
- `int	idx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `idx = tex_index(line);` : calcule la droite et range le résultat dans la cible gauche.
- `if (idx < 0 || cfg->tex_set[idx])` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `cfg->tex_path[idx] = extract_path(line);` : calcule la droite et range le résultat dans la cible gauche.
- `if (!cfg->tex_path[idx])` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `cfg->tex_set[idx] = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `tex_index`, `extract_path`. Appelée par `parse_element` dans `srcs/parse/parse_elements.c`.

### À retenir

La fonction `parse_texture` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_element` (ligne 80)

```c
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
```

### Rôle général

Cette fonction dirige une ligne reconnue vers le parseur de couleur ou de texture.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	parse_element(t_game *game, char *line)` : déclare portée, retour, nom et paramètres.
- `char	*p;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `p = line;` : calcule la droite et range le résultat dans la cible gauche.
- `while (*p == ' ' || *p == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `p++;` : fait avancer/reculer le compteur d’une unité.
- `if (*p == 'F' || *p == 'C')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (parse_color(&game->cfg, line));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (parse_texture(&game->cfg, line));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `parse_color`, `parse_texture`. Appelée par `handle_elements` dans `srcs/parse/parse.c`.

### À retenir

La fonction `parse_element` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `all_elements_set` (ligne 96)

```c
int	all_elements_set(t_config *cfg)
{
	return (cfg->tex_set[0] && cfg->tex_set[1] && cfg->tex_set[2]
		&& cfg->tex_set[3] && cfg->floor_set && cfg->ceil_set);
}
```

### Rôle général

Cette fonction retourne vrai seulement lorsque tous les éléments requis ont été rencontrés.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_config *cfg` : adresse de la configuration.

### Explication ligne par ligne

- `int	all_elements_set(t_config *cfg)` : déclare portée, retour, nom et paramètres.
- `return (cfg->tex_set[0] && cfg->tex_set[1] && cfg->tex_set[2]` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `&& cfg->tex_set[3] && cfg->floor_set && cfg->ceil_set);` : continue l’expression ou le contrôle commencé à la ligne précédente.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `parse_scene` dans `srcs/parse/parse.c`.

### À retenir

La fonction `all_elements_set` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/parse/parse_color.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 3 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `byte_value` (ligne 20)

```c
static int	byte_value(char *s)
{
	int	value;
	int	digits;

	while (*s == ' ' || *s == '\t' || *s == '\n')
		s++;
	value = 0;
	digits = 0;
	while (*s >= '0' && *s <= '9')
	{
		value = value * 10 + (*s - '0');
		if (value > 255)
			return (-1);
		digits++;
		s++;
	}
	while (*s == ' ' || *s == '\t' || *s == '\n')
		s++;
	if (digits == 0 || *s != '\0')
		return (-1);
	return (value);
}
```

### Rôle général

Cette fonction analyse une composante décimale RGB et refuse toute valeur hors de 0 à 255.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *s` : chaîne C.

### Explication ligne par ligne

- `static int	byte_value(char *s)` : déclare portée, retour, nom et paramètres.
- `int	value;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	digits;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `while (*s == ' ' || *s == '\t' || *s == '\n')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `s++;` : fait avancer/reculer le compteur d’une unité.
- `value = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `digits = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (*s >= '0' && *s <= '9')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `value = value * 10 + (*s - '0');` : calcule la droite et range le résultat dans la cible gauche.
- `if (value > 255)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `digits++;` : fait avancer/reculer le compteur d’une unité.
- `s++;` : fait avancer/reculer le compteur d’une unité.
- `while (*s == ' ' || *s == '\t' || *s == '\n')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `s++;` : fait avancer/reculer le compteur d’une unité.
- `if (digits == 0 || *s != '\0')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (value);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `parse_rgb` dans `srcs/parse/parse_color.c`.

### À retenir

La fonction `byte_value` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_rgb` (ligne 49)

```c
static int	parse_rgb(char *s, int *color)
{
	char	**parts;
	int		rgb[3];
	int		i;

	parts = ft_split(s, ',');
	if (!parts)
		return (-1);
	i = 0;
	while (parts[i] && i < 3)
	{
		rgb[i] = byte_value(parts[i]);
		if (rgb[i] < 0)
			return (free_split(parts), -1);
		i++;
	}
	if (i != 3 || parts[3])
		return (free_split(parts), -1);
	free_split(parts);
	*color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	return (0);
}
```

### Rôle général

Cette fonction valide trois composantes et construit 0xRRGGBB.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *s` : chaîne C.
- `int *color` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	parse_rgb(char *s, int *color)` : déclare portée, retour, nom et paramètres.
- `char	**parts;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `int		rgb[3];` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `parts = ft_split(s, ',');` : obtient une allocation sur le tas, à contrôler puis libérer.
- `if (!parts)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (parts[i] && i < 3)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `rgb[i] = byte_value(parts[i]);` : calcule la droite et range le résultat dans la cible gauche.
- `if (rgb[i] < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (free_split(parts), -1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `if (i != 3 || parts[3])` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (free_split(parts), -1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `free_split(parts);` : appelle la fonction indiquée avec ces arguments.
- `*color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_split`, `byte_value`, `free_split`. Appelée par `parse_color` dans `srcs/parse/parse_color.c`.

### À retenir

valide trois composantes et construit 0xRRGGBB. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_color` (ligne 79)

```c
int	parse_color(t_config *cfg, char *line)
{
	int	is_floor;

	while (*line == ' ' || *line == '\t')
		line++;
	is_floor = (*line == 'F');
	line++;
	if ((is_floor && cfg->floor_set) || (!is_floor && cfg->ceil_set))
		return (-1);
	if (is_floor && parse_rgb(line, &cfg->floor_color) == 0)
		return (cfg->floor_set = 1, 0);
	if (!is_floor && parse_rgb(line, &cfg->ceil_color) == 0)
		return (cfg->ceil_set = 1, 0);
	return (-1);
}
```

### Rôle général

Cette fonction analyse F ou C, refuse le doublon et stocke la couleur empaquetée.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_config *cfg` : adresse de la configuration.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	parse_color(t_config *cfg, char *line)` : déclare portée, retour, nom et paramètres.
- `int	is_floor;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `while (*line == ' ' || *line == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `is_floor = (*line == 'F');` : calcule la droite et range le résultat dans la cible gauche.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `if ((is_floor && cfg->floor_set) || (!is_floor && cfg->ceil_set))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (is_floor && parse_rgb(line, &cfg->floor_color) == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (cfg->floor_set = 1, 0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!is_floor && parse_rgb(line, &cfg->ceil_color) == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (cfg->ceil_set = 1, 0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `parse_rgb`. Appelée par `parse_element` dans `srcs/parse/parse_elements.c`.

### À retenir

La fonction `parse_color` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/parse/parse_map.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 4 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `strip_newline` (ligne 20)

```c
static char	*strip_newline(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		len--;
	return (ft_substr(line, 0, len));
}
```

### Rôle général

Cette fonction alloue une copie de ligne sans son newline final mais avec ses espaces.

### Prototype, paramètres et retour

Retour `char *` : adresse ou NULL.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `static char	*strip_newline(char *line)` : déclare portée, retour, nom et paramètres.
- `int	len;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `len = ft_strlen(line);` : calcule la droite et range le résultat dans la cible gauche.
- `if (len > 0 && line[len - 1] == '\n')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `len--;` : fait avancer/reculer le compteur d’une unité.
- `return (ft_substr(line, 0, len));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`, `ft_substr`. Appelée par `read_map` dans `srcs/parse/parse_map.c`.

### À retenir

La fonction `strip_newline` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `add_row` (ligne 36)

```c
static int	add_row(t_map *map, char *row)
{
	char	**new;
	int		i;

	new = malloc(sizeof(char *) * (map->height + 2));
	if (!new)
		return (-1);
	i = 0;
	while (i < map->height)
	{
		new[i] = map->grid[i];
		i++;
	}
	new[i] = row;
	new[i + 1] = NULL;
	free(map->grid);
	map->grid = new;
	map->height++;
	return (0);
}
```

### Rôle général

Cette fonction agrandit le tableau de lignes, transfère les pointeurs existants et ajoute la nouvelle ligne.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_map *map` : adresse de la grille.
- `char *row` : chaîne C.

### Explication ligne par ligne

- `static int	add_row(t_map *map, char *row)` : déclare portée, retour, nom et paramètres.
- `char	**new;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `int		i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `new = malloc(sizeof(char *) * (map->height + 2));` : obtient une allocation sur le tas, à contrôler puis libérer.
- `if (!new)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < map->height)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `new[i] = map->grid[i];` : calcule la droite et range le résultat dans la cible gauche.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `new[i] = row;` : calcule la droite et range le résultat dans la cible gauche.
- `new[i + 1] = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `free(map->grid);` : libère une allocation qui ne doit plus être utilisée.
- `map->grid = new;` : calcule la droite et range le résultat dans la cible gauche.
- `map->height++;` : fait avancer/reculer le compteur d’une unité.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `malloc`, `free`. Appelée par `read_map` dans `srcs/parse/parse_map.c`.

### À retenir

La fonction `add_row` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `finalize_map` (ligne 64)

```c
static void	finalize_map(t_map *map)
{
	int	i;
	int	len;

	while (map->height > 0 && line_is_blank(map->grid[map->height - 1]))
	{
		free(map->grid[map->height - 1]);
		map->height--;
		map->grid[map->height] = NULL;
	}
	map->width = 0;
	i = 0;
	while (i < map->height)
	{
		len = ft_strlen(map->grid[i]);
		if (len > map->width)
			map->width = len;
		i++;
	}
}
```

### Rôle général

Cette fonction supprime les lignes blanches finales et calcule la largeur maximale.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_map *map` : adresse de la grille.

### Explication ligne par ligne

- `static void	finalize_map(t_map *map)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	len;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `while (map->height > 0 && line_is_blank(map->grid[map->height - 1]))` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `free(map->grid[map->height - 1]);` : libère une allocation qui ne doit plus être utilisée.
- `map->height--;` : fait avancer/reculer le compteur d’une unité.
- `map->grid[map->height] = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `map->width = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < map->height)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `len = ft_strlen(map->grid[i]);` : calcule la droite et range le résultat dans la cible gauche.
- `if (len > map->width)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `map->width = len;` : calcule la droite et range le résultat dans la cible gauche.
- `i++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `line_is_blank`, `free`, `ft_strlen`. Appelée par `read_map` dans `srcs/parse/parse_map.c`.

### À retenir

La fonction `finalize_map` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `read_map` (ligne 92)

```c
int	read_map(t_game *game, int fd, char *first_line)
{
	char	*line;
	char	*row;

	line = first_line;
	while (line)
	{
		row = strip_newline(line);
		free(line);
		if (!row || add_row(&game->map, row))
			return (free(row), -1);
		line = get_next_line(fd);
	}
	finalize_map(&game->map);
	if (game->map.height == 0)
		return (-1);
	return (0);
}
```

### Rôle général

Cette fonction construit le tableau dynamique des lignes.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int fd` : entier servant d’indice, code, taille ou fd.
- `char *first_line` : chaîne C.

### Explication ligne par ligne

- `int	read_map(t_game *game, int fd, char *first_line)` : déclare portée, retour, nom et paramètres.
- `char	*line;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `char	*row;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `line = first_line;` : calcule la droite et range le résultat dans la cible gauche.
- `while (line)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `row = strip_newline(line);` : calcule la droite et range le résultat dans la cible gauche.
- `free(line);` : libère une allocation qui ne doit plus être utilisée.
- `if (!row || add_row(&game->map, row))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (free(row), -1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.
- `finalize_map(&game->map);` : appelle la fonction indiquée avec ces arguments.
- `if (game->map.height == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `strip_newline`, `free`, `add_row`, `get_next_line`, `finalize_map`. Appelée par `parse_scene` dans `srcs/parse/parse.c`.

### À retenir

construit le tableau dynamique des lignes. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/parse/parse_validate.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 4 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `is_player` (ligne 18)

```c
static int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}
```

### Rôle général

Cette fonction retourne vrai pour N, S, E ou W.

### Prototype, paramètres et retour

Retour `int` : entier de statut, booléen ou valeur selon le contexte.
- `char c` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	is_player(char c)` : déclare portée, retour, nom et paramètres.
- `return (c == 'N' || c == 'S' || c == 'E' || c == 'W');` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `check_cell` dans `srcs/parse/parse_validate.c`.

### À retenir

La fonction `is_player` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `leaky` (ligne 28)

```c
static int	leaky(t_map *map, int i, int j)
{
	if (i < 0 || i >= map->height)
		return (1);
	if (j < 0 || j >= (int)ft_strlen(map->grid[i]))
		return (1);
	if (map->grid[i][j] == ' ')
		return (1);
	return (0);
}
```

### Rôle général

Cette fonction retourne vrai pour un voisin hors limites, au-delà d’une ligne ou égal à un espace.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_map *map` : adresse de la grille.
- `int i` : entier servant d’indice, code, taille ou fd.
- `int j` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	leaky(t_map *map, int i, int j)` : déclare portée, retour, nom et paramètres.
- `if (i < 0 || i >= map->height)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (j < 0 || j >= (int)ft_strlen(map->grid[i]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (map->grid[i][j] == ' ')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`. Appelée par `check_cell` dans `srcs/parse/parse_validate.c`.

### À retenir

La fonction `leaky` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `check_cell` (ligne 44)

```c
static int	check_cell(t_map *map, int i, int j)
{
	char	c;

	c = map->grid[i][j];
	if (c != CH_EMPTY && c != CH_WALL && c != CH_SPACE && !is_player(c))
		return (-1);
	if ((c == CH_EMPTY || is_player(c)) && (leaky(map, i - 1, j)
			|| leaky(map, i + 1, j) || leaky(map, i, j - 1)
			|| leaky(map, i, j + 1)))
		return (-1);
	return (0);
}
```

### Rôle général

Cette fonction refuse un caractère interdit ou une case marchable ouverte sur le vide.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_map *map` : adresse de la grille.
- `int i` : entier servant d’indice, code, taille ou fd.
- `int j` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	check_cell(t_map *map, int i, int j)` : déclare portée, retour, nom et paramètres.
- `char	c;` : déclare une variable locale de type `char`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `c = map->grid[i][j];` : calcule la droite et range le résultat dans la cible gauche.
- `if (c != CH_EMPTY && c != CH_WALL && c != CH_SPACE && !is_player(c))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if ((c == CH_EMPTY || is_player(c)) && (leaky(map, i - 1, j)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `|| leaky(map, i + 1, j) || leaky(map, i, j - 1)` : appelle la fonction indiquée avec ces arguments.
- `|| leaky(map, i, j + 1)))` : appelle la fonction indiquée avec ces arguments.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `is_player`, `leaky`. Appelée par `validate_map` dans `srcs/parse/parse_validate.c`.

### À retenir

La fonction `check_cell` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `validate_map` (ligne 63)

```c
int	validate_map(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (game->map.grid[i][j])
		{
			if (check_cell(&game->map, i, j))
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}
```

### Rôle général

Cette fonction contrôle caractères et fermeture.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	validate_map(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	j;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < game->map.height)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `j = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (game->map.grid[i][j])` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (check_cell(&game->map, i, j))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `j++;` : fait avancer/reculer le compteur d’une unité.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `check_cell`. Appelée par `parse_scene` dans `srcs/parse/parse.c`.

### À retenir

contrôle caractères et fermeture. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/parse/parse_player.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 4 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `is_spawn` (ligne 18)

```c
static int	is_spawn(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}
```

### Rôle général

Cette fonction retourne vrai pour N, S, E ou W.

### Prototype, paramètres et retour

Retour `int` : entier de statut, booléen ou valeur selon le contexte.
- `char c` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	is_spawn(char c)` : déclare portée, retour, nom et paramètres.
- `return (c == 'N' || c == 'S' || c == 'E' || c == 'W');` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `find_player` dans `srcs/parse/parse_player.c`.

### À retenir

La fonction `is_spawn` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `set_player_dir` (ligne 27)

```c
void	set_player_dir(t_player *p, char c)
{
	p->dirx = 0;
	p->diry = 0;
	p->planex = 0;
	p->planey = 0;
	if (c == 'N')
	{
		p->diry = -1;
		p->planex = 0.66;
	}
	else if (c == 'S')
	{
		p->diry = 1;
		p->planex = -0.66;
	}
	else if (c == 'E')
	{
		p->dirx = 1;
		p->planey = 0.66;
	}
	else if (c == 'W')
	{
		p->dirx = -1;
		p->planey = -0.66;
	}
}
```

### Rôle général

Cette fonction associe à N/S/E/W une direction unitaire et un plan perpendiculaire de longueur 0.66.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_player *p` : adresse de la caméra.
- `char c` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `void	set_player_dir(t_player *p, char c)` : déclare portée, retour, nom et paramètres.
- `p->dirx = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `p->diry = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planex = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planey = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `if (c == 'N')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `p->diry = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planex = 0.66;` : calcule la droite et range le résultat dans la cible gauche.
- `else if (c == 'S')` : teste cette alternative si les précédentes ont échoué.
- `p->diry = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planex = -0.66;` : calcule la droite et range le résultat dans la cible gauche.
- `else if (c == 'E')` : teste cette alternative si les précédentes ont échoué.
- `p->dirx = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planey = 0.66;` : calcule la droite et range le résultat dans la cible gauche.
- `else if (c == 'W')` : teste cette alternative si les précédentes ont échoué.
- `p->dirx = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planey = -0.66;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `place_player` dans `srcs/parse/parse_player.c`.

### À retenir

La fonction `set_player_dir` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `place_player` (ligne 60)

```c
static void	place_player(t_game *game, int i, int j)
{
	game->player.posx = j + 0.5;
	game->player.posy = i + 0.5;
	set_player_dir(&game->player, game->map.grid[i][j]);
	game->map.grid[i][j] = CH_EMPTY;
}
```

### Rôle général

Cette fonction place le joueur au centre, initialise sa caméra et transforme le spawn en sol.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `int i` : entier servant d’indice, code, taille ou fd.
- `int j` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static void	place_player(t_game *game, int i, int j)` : déclare portée, retour, nom et paramètres.
- `game->player.posx = j + 0.5;` : calcule la droite et range le résultat dans la cible gauche.
- `game->player.posy = i + 0.5;` : calcule la droite et range le résultat dans la cible gauche.
- `set_player_dir(&game->player, game->map.grid[i][j]);` : appelle la fonction indiquée avec ces arguments.
- `game->map.grid[i][j] = CH_EMPTY;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `set_player_dir`. Appelée par `find_player` dans `srcs/parse/parse_player.c`.

### À retenir

La fonction `place_player` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `find_player` (ligne 73)

```c
int	find_player(t_game *game)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	i = -1;
	while (++i < game->map.height)
	{
		j = -1;
		while (game->map.grid[i][++j])
		{
			if (is_spawn(game->map.grid[i][j]))
			{
				count++;
				place_player(game, i, j);
			}
		}
	}
	if (count == 1)
		return (0);
	return (-1);
}
```

### Rôle général

Cette fonction exige un spawn et initialise la caméra.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	find_player(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	j;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	count;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `count = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `i = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `while (++i < game->map.height)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `j = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `while (game->map.grid[i][++j])` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (is_spawn(game->map.grid[i][j]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `count++;` : fait avancer/reculer le compteur d’une unité.
- `place_player(game, i, j);` : appelle la fonction indiquée avec ces arguments.
- `if (count == 1)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `is_spawn`, `place_player`. Appelée par `parse_scene` dans `srcs/parse/parse.c`.

### À retenir

exige un spawn et initialise la caméra. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/parse/parse_utils.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 5 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `line_is_blank` (ligne 20)

```c
int	line_is_blank(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}
```

### Rôle général

Cette fonction retourne vrai si la ligne ne contient que des espaces, tabulations ou newline.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	line_is_blank(char *line)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (line[i])` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `handle_elements` dans `srcs/parse/parse.c`, `finalize_map` dans `srcs/parse/parse_map.c`.

### À retenir

La fonction `line_is_blank` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `skip_ws` (ligne 37)

```c
static char	*skip_ws(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}
```

### Rôle général

Cette fonction renvoie l’adresse du premier caractère qui n’est ni espace ni tabulation.

### Prototype, paramètres et retour

Retour `char *` : adresse ou NULL.
- `char *s` : chaîne C.

### Explication ligne par ligne

- `static char	*skip_ws(char *s)` : déclare portée, retour, nom et paramètres.
- `while (*s == ' ' || *s == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `s++;` : fait avancer/reculer le compteur d’une unité.
- `return (s);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `match_id` dans `srcs/parse/parse_utils.c`.

### À retenir

La fonction `skip_ws` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `match_id` (ligne 49)

```c
static int	match_id(char *s, char *id)
{
	size_t	len;

	s = skip_ws(s);
	len = ft_strlen(id);
	if (ft_strncmp(s, id, len) != 0)
		return (0);
	if (s[len] == ' ' || s[len] == '\t')
		return (1);
	return (0);
}
```

### Rôle général

Cette fonction vérifie un identifiant après les blancs et exige un séparateur.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *s` : chaîne C.
- `char *id` : chaîne C.

### Explication ligne par ligne

- `static int	match_id(char *s, char *id)` : déclare portée, retour, nom et paramètres.
- `size_t	len;` : déclare une variable locale de type `size_t`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `s = skip_ws(s);` : calcule la droite et range le résultat dans la cible gauche.
- `len = ft_strlen(id);` : calcule la droite et range le résultat dans la cible gauche.
- `if (ft_strncmp(s, id, len) != 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (s[len] == ' ' || s[len] == '\t')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `skip_ws`, `ft_strlen`, `ft_strncmp`. Appelée par `is_element_line` dans `srcs/parse/parse_utils.c`.

### À retenir

La fonction `match_id` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `is_element_line` (ligne 67)

```c
int	is_element_line(char *line)
{
	if (match_id(line, "NO") || match_id(line, "SO"))
		return (1);
	if (match_id(line, "WE") || match_id(line, "EA"))
		return (1);
	if (match_id(line, "F") || match_id(line, "C"))
		return (1);
	return (0);
}
```

### Rôle général

Cette fonction reconnaît une ligne NO/SO/WE/EA/F/C, plus DO/OD dans le bonus.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	is_element_line(char *line)` : déclare portée, retour, nom et paramètres.
- `if (match_id(line, "NO") || match_id(line, "SO"))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (match_id(line, "WE") || match_id(line, "EA"))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (match_id(line, "F") || match_id(line, "C"))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `match_id`. Appelée par `handle_elements` dans `srcs/parse/parse.c`.

### À retenir

La fonction `is_element_line` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `drain_fd` (ligne 84)

```c
void	drain_fd(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}
```

### Rôle général

Cette fonction consomme et libère les lignes restantes jusqu’à EOF pour vider le stash GNL.

### Prototype, paramètres et retour

Retour `void` : effets de bord sans valeur.
- `int fd` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `void	drain_fd(int fd)` : déclare portée, retour, nom et paramètres.
- `char	*line;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.
- `while (line)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `free(line);` : libère une allocation qui ne doit plus être utilisée.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `get_next_line`, `free`. Appelée par `parse_scene` dans `srcs/parse/parse.c`.

### À retenir

La fonction `drain_fd` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/events/events.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 5 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `on_destroy` (ligne 19)

```c
int	on_destroy(t_game *game)
{
	free_game(game);
	exit(0);
	return (0);
}
```

### Rôle général

Cette fonction nettoie tout l’état puis termine le processus avec le statut 0.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	on_destroy(t_game *game)` : déclare portée, retour, nom et paramètres.
- `free_game(game);` : appelle la fonction indiquée avec ces arguments.
- `exit(0);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `free_game`, `exit`. Appelée par `on_key_press` dans `srcs/events/events.c`.

### À retenir

La fonction `on_destroy` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `move_player` (ligne 31)

```c
void	move_player(t_game *game, double mvx, double mvy)
{
	double	nx;
	double	ny;

	nx = game->player.posx + mvx;
	ny = game->player.posy + mvy;
	if (!is_wall(game, (int)nx, (int)game->player.posy))
		game->player.posx = nx;
	if (!is_wall(game, (int)game->player.posx, (int)ny))
		game->player.posy = ny;
}
```

### Rôle général

Cette fonction déplace axe par axe avec collision.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `double mvx` : valeur flottante conservant les fractions.
- `double mvy` : valeur flottante conservant les fractions.

### Explication ligne par ligne

- `void	move_player(t_game *game, double mvx, double mvy)` : déclare portée, retour, nom et paramètres.
- `double	nx;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `double	ny;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `nx = game->player.posx + mvx;` : calcule la droite et range le résultat dans la cible gauche.
- `ny = game->player.posy + mvy;` : calcule la droite et range le résultat dans la cible gauche.
- `if (!is_wall(game, (int)nx, (int)game->player.posy))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `game->player.posx = nx;` : calcule la droite et range le résultat dans la cible gauche.
- `if (!is_wall(game, (int)game->player.posx, (int)ny))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `game->player.posy = ny;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `is_wall`. Appelée par `apply_move` dans `srcs/events/events.c`.

### À retenir

déplace axe par axe avec collision. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `rotate_player` (ligne 48)

```c
void	rotate_player(t_player *p, double a)
{
	double	old_dirx;
	double	old_planex;

	old_dirx = p->dirx;
	p->dirx = p->dirx * cos(a) - p->diry * sin(a);
	p->diry = old_dirx * sin(a) + p->diry * cos(a);
	old_planex = p->planex;
	p->planex = p->planex * cos(a) - p->planey * sin(a);
	p->planey = old_planex * sin(a) + p->planey * cos(a);
}
```

### Rôle général

Cette fonction tourne direction et plan avec sin/cos.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_player *p` : adresse de la caméra.
- `double a` : valeur flottante conservant les fractions.

### Explication ligne par ligne

- `void	rotate_player(t_player *p, double a)` : déclare portée, retour, nom et paramètres.
- `double	old_dirx;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `double	old_planex;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `old_dirx = p->dirx;` : calcule la droite et range le résultat dans la cible gauche.
- `p->dirx = p->dirx * cos(a) - p->diry * sin(a);` : calcule la droite et range le résultat dans la cible gauche.
- `p->diry = old_dirx * sin(a) + p->diry * cos(a);` : calcule la droite et range le résultat dans la cible gauche.
- `old_planex = p->planex;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planex = p->planex * cos(a) - p->planey * sin(a);` : calcule la droite et range le résultat dans la cible gauche.
- `p->planey = old_planex * sin(a) + p->planey * cos(a);` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `cos`, `sin`. Appelée par `on_key_press` dans `srcs/events/events.c`.

### À retenir

tourne direction et plan avec sin/cos. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `apply_move` (ligne 66)

```c
static void	apply_move(t_game *g, int key)
{
	t_player	*p;

	p = &g->player;
	if (key == KEY_W)
		move_player(g, p->dirx * MOVE_SPEED, p->diry * MOVE_SPEED);
	else if (key == KEY_S)
		move_player(g, -p->dirx * MOVE_SPEED, -p->diry * MOVE_SPEED);
	else if (key == KEY_A)
		move_player(g, p->diry * MOVE_SPEED, -p->dirx * MOVE_SPEED);
	else if (key == KEY_D)
		move_player(g, -p->diry * MOVE_SPEED, p->dirx * MOVE_SPEED);
}
```

### Rôle général

Cette fonction convertit W/A/S/D en un vecteur avant, arrière ou latéral.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *g` : adresse de l’état partagé.
- `int key` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static void	apply_move(t_game *g, int key)` : déclare portée, retour, nom et paramètres.
- `t_player	*p;` : déclare un pointeur local de base `t_player`; il doit recevoir une adresse valide avant d’être déréférencé.
- `p = &g->player;` : calcule la droite et range le résultat dans la cible gauche.
- `if (key == KEY_W)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `move_player(g, p->dirx * MOVE_SPEED, p->diry * MOVE_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_S)` : teste cette alternative si les précédentes ont échoué.
- `move_player(g, -p->dirx * MOVE_SPEED, -p->diry * MOVE_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_A)` : teste cette alternative si les précédentes ont échoué.
- `move_player(g, p->diry * MOVE_SPEED, -p->dirx * MOVE_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_D)` : teste cette alternative si les précédentes ont échoué.
- `move_player(g, -p->diry * MOVE_SPEED, p->dirx * MOVE_SPEED);` : appelle la fonction indiquée avec ces arguments.

### Liens, mémoire et risques

Appelle `move_player`. Appelée par `on_key_press` dans `srcs/events/events.c`.

### À retenir

La fonction `apply_move` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `on_key_press` (ligne 86)

```c
int	on_key_press(int key, t_game *game)
{
	if (key == KEY_ESC)
		return (on_destroy(game));
	if (key == KEY_LEFT)
		rotate_player(&game->player, -ROT_SPEED);
	else if (key == KEY_RIGHT)
		rotate_player(&game->player, ROT_SPEED);
	else
		apply_move(game, key);
	render_frame(game);
	return (0);
}
```

### Rôle général

Cette fonction distribue une pression clavier.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `int key` : entier servant d’indice, code, taille ou fd.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	on_key_press(int key, t_game *game)` : déclare portée, retour, nom et paramètres.
- `if (key == KEY_ESC)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (on_destroy(game));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (key == KEY_LEFT)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `rotate_player(&game->player, -ROT_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_RIGHT)` : teste cette alternative si les précédentes ont échoué.
- `rotate_player(&game->player, ROT_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else` : traite le cas restant.
- `apply_move(game, key);` : appelle la fonction indiquée avec ces arguments.
- `render_frame(game);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `on_destroy`, `rotate_player`, `apply_move`, `render_frame`. Aucun appelant applicatif : point d’entrée ou fonction conservée pour MLX.

### À retenir

distribue une pression clavier. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/render/render.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 3 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `put_pixel` (ligne 20)

```c
void	put_pixel(t_img *img, int x, int y, int color)
{
	if (x < 0 || x >= img->w || y < 0 || y >= img->h)
		return ;
	*(unsigned int *)(img->addr + y * img->line_len + x * (img->bpp / 8))
		= color;
}
```

### Rôle général

Cette fonction écrit un pixel avec contrôle des limites.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_img *img` : adresse d’une image.
- `int x` : entier servant d’indice, code, taille ou fd.
- `int y` : entier servant d’indice, code, taille ou fd.
- `int color` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `void	put_pixel(t_img *img, int x, int y, int color)` : déclare portée, retour, nom et paramètres.
- `if (x < 0 || x >= img->w || y < 0 || y >= img->h)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `*(unsigned int *)(img->addr + y * img->line_len + x * (img->bpp / 8))` : calcule l’adresse du pixel, la caste en pointeur 32 bits puis la déréférence comme destination.
- `= color;` : écrit effectivement la couleur dans les quatre octets du pixel visé.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `draw_background` dans `srcs/render/render.c`, `draw_column` dans `srcs/render/draw.c`.

### À retenir

écrit un pixel avec contrôle des limites. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `draw_background` (ligne 33)

```c
static void	draw_background(t_game *game)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < WIN_H)
	{
		if (y < WIN_H / 2)
			color = game->cfg.ceil_color;
		else
			color = game->cfg.floor_color;
		x = 0;
		while (x < WIN_W)
		{
			put_pixel(&game->frame, x, y, color);
			x++;
		}
		y++;
	}
}
```

### Rôle général

Cette fonction remplit le haut avec le plafond et le bas avec le sol.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static void	draw_background(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	x;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	y;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	color;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `y = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (y < WIN_H)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (y < WIN_H / 2)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `color = game->cfg.ceil_color;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `color = game->cfg.floor_color;` : calcule la droite et range le résultat dans la cible gauche.
- `x = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (x < WIN_W)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `put_pixel(&game->frame, x, y, color);` : appelle la fonction indiquée avec ces arguments.
- `x++;` : fait avancer/reculer le compteur d’une unité.
- `y++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `put_pixel`. Appelée par `render_frame` dans `srcs/render/render.c`.

### À retenir

La fonction `draw_background` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `render_frame` (ligne 61)

```c
int	render_frame(t_game *game)
{
	int	x;

	draw_background(game);
	x = 0;
	while (x < WIN_W)
	{
		cast_column(game, x);
		x++;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
```

### Rôle général

Cette fonction construit puis affiche une image complète.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	render_frame(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	x;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `draw_background(game);` : appelle la fonction indiquée avec ces arguments.
- `x = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (x < WIN_W)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `cast_column(game, x);` : appelle la fonction indiquée avec ces arguments.
- `x++;` : fait avancer/reculer le compteur d’une unité.
- `mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `draw_background`, `cast_column`, `mlx_put_image_to_window`. Appelée par `on_key_press` dans `srcs/events/events.c`.

### À retenir

construit puis affiche une image complète. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/render/raycast.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 5 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `is_wall` (ligne 20)

```c
int	is_wall(t_game *game, int mapx, int mapy)
{
	if (mapy < 0 || mapy >= game->map.height)
		return (1);
	if (mapx < 0 || mapx >= (int)ft_strlen(game->map.grid[mapy]))
		return (1);
	return (game->map.grid[mapy][mapx] != CH_EMPTY);
}
```

### Rôle général

Cette fonction traite comme obstacle les murs et limites, ainsi que les portes fermées dans le bonus.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int mapx` : entier servant d’indice, code, taille ou fd.
- `int mapy` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `int	is_wall(t_game *game, int mapx, int mapy)` : déclare portée, retour, nom et paramètres.
- `if (mapy < 0 || mapy >= game->map.height)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (mapx < 0 || mapx >= (int)ft_strlen(game->map.grid[mapy]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (game->map.grid[mapy][mapx] != CH_EMPTY);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`. Appelée par `move_player` dans `srcs/events/events.c`, `run_dda` dans `srcs/render/raycast.c`.

### À retenir

La fonction `is_wall` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `init_steps` (ligne 35)

```c
static void	init_steps(t_game *g, t_ray *r)
{
	if (r->raydirx < 0)
	{
		r->stepx = -1;
		r->sidedistx = (g->player.posx - r->mapx) * r->deltadistx;
	}
	else
	{
		r->stepx = 1;
		r->sidedistx = (r->mapx + 1.0 - g->player.posx) * r->deltadistx;
	}
	if (r->raydiry < 0)
	{
		r->stepy = -1;
		r->sidedisty = (g->player.posy - r->mapy) * r->deltadisty;
	}
	else
	{
		r->stepy = 1;
		r->sidedisty = (r->mapy + 1.0 - g->player.posy) * r->deltadisty;
	}
}
```

### Rôle général

Cette fonction prépare pas et distances DDA.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *g` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `static void	init_steps(t_game *g, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `if (r->raydirx < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->stepx = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->sidedistx = (g->player.posx - r->mapx) * r->deltadistx;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r->stepx = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->sidedistx = (r->mapx + 1.0 - g->player.posx) * r->deltadistx;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->raydiry < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->stepy = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->sidedisty = (g->player.posy - r->mapy) * r->deltadisty;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r->stepy = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->sidedisty = (r->mapy + 1.0 - g->player.posy) * r->deltadisty;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `init_ray` dans `srcs/render/raycast.c`.

### À retenir

prépare pas et distances DDA. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `init_ray` (ligne 59)

```c
static void	init_ray(t_game *g, t_ray *r, int x)
{
	r->camerax = 2.0 * x / WIN_W - 1;
	r->raydirx = g->player.dirx + g->player.planex * r->camerax;
	r->raydiry = g->player.diry + g->player.planey * r->camerax;
	r->mapx = (int)g->player.posx;
	r->mapy = (int)g->player.posy;
	r->deltadistx = fabs(1.0 / r->raydirx);
	r->deltadisty = fabs(1.0 / r->raydiry);
	init_steps(g, r);
}
```

### Rôle général

Cette fonction calcule le rayon d’une colonne.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *g` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.
- `int x` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static void	init_ray(t_game *g, t_ray *r, int x)` : déclare portée, retour, nom et paramètres.
- `r->camerax = 2.0 * x / WIN_W - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->raydirx = g->player.dirx + g->player.planex * r->camerax;` : calcule la droite et range le résultat dans la cible gauche.
- `r->raydiry = g->player.diry + g->player.planey * r->camerax;` : calcule la droite et range le résultat dans la cible gauche.
- `r->mapx = (int)g->player.posx;` : calcule la droite et range le résultat dans la cible gauche.
- `r->mapy = (int)g->player.posy;` : calcule la droite et range le résultat dans la cible gauche.
- `r->deltadistx = fabs(1.0 / r->raydirx);` : calcule la droite et range le résultat dans la cible gauche.
- `r->deltadisty = fabs(1.0 / r->raydiry);` : calcule la droite et range le résultat dans la cible gauche.
- `init_steps(g, r);` : appelle la fonction indiquée avec ces arguments.

### Liens, mémoire et risques

Appelle `fabs`, `init_steps`. Appelée par `cast_column` dans `srcs/render/raycast.c`.

### À retenir

calcule le rayon d’une colonne. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `run_dda` (ligne 76)

```c
static void	run_dda(t_game *g, t_ray *r)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (r->sidedistx < r->sidedisty)
		{
			r->sidedistx += r->deltadistx;
			r->mapx += r->stepx;
			r->side = 0;
		}
		else
		{
			r->sidedisty += r->deltadisty;
			r->mapy += r->stepy;
			r->side = 1;
		}
		if (is_wall(g, r->mapx, r->mapy))
			hit = 1;
	}
}
```

### Rôle général

Cette fonction avance de frontière en frontière jusqu’au mur.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *g` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `static void	run_dda(t_game *g, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `int	hit;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `hit = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (!hit)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (r->sidedistx < r->sidedisty)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->sidedistx += r->deltadistx;` : ajoute la distance séparant deux frontières X afin de viser la frontière X suivante.
- `r->mapx += r->stepx;` : passe à la case voisine sur X, dans le sens -1 ou +1 du rayon.
- `r->side = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r->sidedisty += r->deltadisty;` : ajoute la distance séparant deux frontières Y afin de viser la frontière Y suivante.
- `r->mapy += r->stepy;` : passe à la case voisine sur Y, dans le sens -1 ou +1 du rayon.
- `r->side = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `if (is_wall(g, r->mapx, r->mapy))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `hit = 1;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `is_wall`. Appelée par `cast_column` dans `srcs/render/raycast.c`.

### À retenir

avance de frontière en frontière jusqu’au mur. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `cast_column` (ligne 105)

```c
void	cast_column(t_game *game, int x)
{
	t_ray	r;

	init_ray(game, &r, x);
	run_dda(game, &r);
	if (r.side == 0)
		r.perpwalldist = r.sidedistx - r.deltadistx;
	else
		r.perpwalldist = r.sidedisty - r.deltadisty;
	if (r.perpwalldist <= 0)
		r.perpwalldist = 1e-6;
	r.lineheight = (int)(WIN_H / r.perpwalldist);
	r.drawstart = -r.lineheight / 2 + WIN_H / 2;
	if (r.drawstart < 0)
		r.drawstart = 0;
	r.drawend = r.lineheight / 2 + WIN_H / 2;
	if (r.drawend >= WIN_H)
		r.drawend = WIN_H - 1;
	draw_column(game, x, &r);
}
```

### Rôle général

Cette fonction projette l’impact en bande verticale.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `int x` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `void	cast_column(t_game *game, int x)` : déclare portée, retour, nom et paramètres.
- `t_ray	r;` : déclare une variable locale de type `t_ray`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `init_ray(game, &r, x);` : appelle la fonction indiquée avec ces arguments.
- `run_dda(game, &r);` : appelle la fonction indiquée avec ces arguments.
- `if (r.side == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r.perpwalldist = r.sidedistx - r.deltadistx;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r.perpwalldist = r.sidedisty - r.deltadisty;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r.perpwalldist <= 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r.perpwalldist = 1e-6;` : calcule la droite et range le résultat dans la cible gauche.
- `r.lineheight = (int)(WIN_H / r.perpwalldist);` : calcule la droite et range le résultat dans la cible gauche.
- `r.drawstart = -r.lineheight / 2 + WIN_H / 2;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r.drawstart < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r.drawstart = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `r.drawend = r.lineheight / 2 + WIN_H / 2;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r.drawend >= WIN_H)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r.drawend = WIN_H - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `draw_column(game, x, &r);` : appelle la fonction indiquée avec ces arguments.

### Liens, mémoire et risques

Appelle `init_ray`, `run_dda`, `draw_column`. Appelée par `render_frame` dans `srcs/render/render.c`.

### À retenir

projette l’impact en bande verticale. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/render/draw.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 4 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `tex_pixel` (ligne 19)

```c
int	tex_pixel(t_img *tex, int x, int y)
{
	int	offset;

	if (x < 0 || x >= tex->w || y < 0 || y >= tex->h)
		return (0);
	offset = y * tex->line_len + x * (tex->bpp / 8);
	return (*(unsigned int *)(tex->addr + offset));
}
```

### Rôle général

Cette fonction lit un pixel de texture après contrôle des limites.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_img *tex` : adresse d’une image.
- `int x` : entier servant d’indice, code, taille ou fd.
- `int y` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `int	tex_pixel(t_img *tex, int x, int y)` : déclare portée, retour, nom et paramètres.
- `int	offset;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (x < 0 || x >= tex->w || y < 0 || y >= tex->h)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `offset = y * tex->line_len + x * (tex->bpp / 8);` : calcule la droite et range le résultat dans la cible gauche.
- `return (*(unsigned int *)(tex->addr + offset));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `draw_column` dans `srcs/render/draw.c`.

### À retenir

La fonction `tex_pixel` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `pick_texture` (ligne 34)

```c
static t_img	*pick_texture(t_game *game, t_ray *r)
{
	if (r->side == 0)
	{
		if (r->raydirx > 0)
			return (&game->tex[TEX_WE]);
		return (&game->tex[TEX_EA]);
	}
	if (r->raydiry > 0)
		return (&game->tex[TEX_NO]);
	return (&game->tex[TEX_SO]);
}
```

### Rôle général

Cette fonction choisit la texture selon la case frappée, l’axe et le sens du rayon.

### Prototype, paramètres et retour

Retour `t_img *` : adresse ou NULL.
- `t_game *game` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `static t_img	*pick_texture(t_game *game, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `if (r->side == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `if (r->raydirx > 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (&game->tex[TEX_WE]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (&game->tex[TEX_EA]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (r->raydiry > 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (&game->tex[TEX_NO]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (&game->tex[TEX_SO]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `draw_column` dans `srcs/render/draw.c`.

### À retenir

La fonction `pick_texture` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `wall_texx` (ligne 52)

```c
static int	wall_texx(t_game *game, t_ray *r, t_img *tex)
{
	double	wallx;
	int		texx;

	if (r->side == 0)
		wallx = game->player.posy + r->perpwalldist * r->raydiry;
	else
		wallx = game->player.posx + r->perpwalldist * r->raydirx;
	wallx -= floor(wallx);
	texx = (int)(wallx * tex->w);
	if (r->side == 0 && r->raydirx > 0)
		texx = tex->w - texx - 1;
	if (r->side == 1 && r->raydiry < 0)
		texx = tex->w - texx - 1;
	return (texx);
}
```

### Rôle général

Cette fonction convertit la fraction du point d’impact en colonne de texture.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.
- `t_img *tex` : adresse d’une image.

### Explication ligne par ligne

- `static int	wall_texx(t_game *game, t_ray *r, t_img *tex)` : déclare portée, retour, nom et paramètres.
- `double	wallx;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		texx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (r->side == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `wallx = game->player.posy + r->perpwalldist * r->raydiry;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `wallx = game->player.posx + r->perpwalldist * r->raydirx;` : calcule la droite et range le résultat dans la cible gauche.
- `wallx -= floor(wallx);` : appelle la fonction indiquée avec ces arguments.
- `texx = (int)(wallx * tex->w);` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->side == 0 && r->raydirx > 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texx = tex->w - texx - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->side == 1 && r->raydiry < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texx = tex->w - texx - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `return (texx);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `floor`. Appelée par `draw_column` dans `srcs/render/draw.c`.

### À retenir

La fonction `wall_texx` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `draw_column` (ligne 76)

```c
void	draw_column(t_game *game, int x, t_ray *r)
{
	t_img	*tex;
	int		texx;
	int		texy;
	int		y;
	double	pos;

	tex = pick_texture(game, r);
	texx = wall_texx(game, r, tex);
	pos = (r->drawstart - WIN_H / 2.0 + r->lineheight / 2.0)
		* ((double)tex->h / r->lineheight);
	y = r->drawstart;
	while (y <= r->drawend)
	{
		texy = (int)pos;
		if (texy < 0)
			texy = 0;
		if (texy >= tex->h)
			texy = tex->h - 1;
		pos += (double)tex->h / r->lineheight;
		put_pixel(&game->frame, x, y, tex_pixel(tex, texx, texy));
		y++;
	}
}
```

### Rôle général

Cette fonction échantillonne et dessine la texture.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `int x` : entier servant d’indice, code, taille ou fd.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `void	draw_column(t_game *game, int x, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `t_img	*tex;` : déclare un pointeur local de base `t_img`; il doit recevoir une adresse valide avant d’être déréférencé.
- `int		texx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		texy;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		y;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `double	pos;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `tex = pick_texture(game, r);` : calcule la droite et range le résultat dans la cible gauche.
- `texx = wall_texx(game, r, tex);` : calcule la droite et range le résultat dans la cible gauche.
- `pos = (r->drawstart - WIN_H / 2.0 + r->lineheight / 2.0)` : calcule la droite et range le résultat dans la cible gauche.
- `* ((double)tex->h / r->lineheight);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `y = r->drawstart;` : calcule la droite et range le résultat dans la cible gauche.
- `while (y <= r->drawend)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `texy = (int)pos;` : calcule la droite et range le résultat dans la cible gauche.
- `if (texy < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texy = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `if (texy >= tex->h)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texy = tex->h - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `pos += (double)tex->h / r->lineheight;` : avance dans la texture du nombre de texels correspondant à un pixel écran.
- `put_pixel(&game->frame, x, y, tex_pixel(tex, texx, texy));` : appelle la fonction indiquée avec ces arguments.
- `y++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `pick_texture`, `wall_texx`, `put_pixel`, `tex_pixel`. Appelée par `cast_column` dans `srcs/render/raycast.c`.

### À retenir

échantillonne et dessine la texture. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/cleanup/error.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 2 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `free_split` (ligne 19)

```c
void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}
```

### Rôle général

Cette fonction libère chaque chaîne d’un tableau NULL-terminé puis le tableau lui-même.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `char **arr` : double pointeur/tableau de chaînes.

### Explication ligne par ligne

- `void	free_split(char **arr)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (!arr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (arr[i])` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `free(arr[i]);` : libère une allocation qui ne doit plus être utilisée.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `free(arr);` : libère une allocation qui ne doit plus être utilisée.

### Liens, mémoire et risques

Appelle `free`. Appelée par `parse_rgb` dans `srcs/parse/parse_color.c`, `free_game` dans `srcs/cleanup/cleanup.c`.

### À retenir

La fonction `free_split` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `error_exit` (ligne 41)

```c
int	error_exit(t_game *game, char *msg)
{
	write(2, "Error\n", 6);
	if (msg)
	{
		write(2, msg, ft_strlen(msg));
		write(2, "\n", 1);
	}
	free_game(game);
	exit(1);
	return (1);
}
```

### Rôle général

Cette fonction affiche l’erreur, nettoie et termine.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `char *msg` : chaîne C.

### Explication ligne par ligne

- `int	error_exit(t_game *game, char *msg)` : déclare portée, retour, nom et paramètres.
- `write(2, "Error\n", 6);` : appelle la fonction indiquée avec ces arguments.
- `if (msg)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `write(2, msg, ft_strlen(msg));` : appelle la fonction indiquée avec ces arguments.
- `write(2, "\n", 1);` : appelle la fonction indiquée avec ces arguments.
- `free_game(game);` : appelle la fonction indiquée avec ces arguments.
- `exit(1);` : appelle la fonction indiquée avec ces arguments.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `write`, `ft_strlen`, `free_game`, `exit`. Appelée par `main` dans `srcs/main.c`, `parse_scene` dans `srcs/parse/parse.c`.

### À retenir

affiche l’erreur, nettoie et termine. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs/cleanup/cleanup.c

## Bloc 1 — Include original

```c
#include "cub3d.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier définit 3 fonction(s) et inclut `cub3d.h`. Les fonctions statiques sont privées.

## Fonction `free_config` (ligne 19)

```c
static void	free_config(t_config *cfg)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		free(cfg->tex_path[i]);
		cfg->tex_path[i] = NULL;
		i++;
	}
}
```

### Rôle général

Cette fonction libère les chemins de textures possédés par la configuration.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_config *cfg` : adresse de la configuration.

### Explication ligne par ligne

- `static void	free_config(t_config *cfg)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < 4)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `free(cfg->tex_path[i]);` : libère une allocation qui ne doit plus être utilisée.
- `cfg->tex_path[i] = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `i++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `free`. Appelée par `free_game` dans `srcs/cleanup/cleanup.c`.

### À retenir

La fonction `free_config` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `free_images` (ligne 37)

```c
static void	free_images(t_game *game)
{
	int	i;

	if (game->frame.ptr)
		mlx_destroy_image(game->mlx, game->frame.ptr);
	i = 0;
	while (i < 4)
	{
		if (game->tex[i].ptr)
			mlx_destroy_image(game->mlx, game->tex[i].ptr);
		i++;
	}
}
```

### Rôle général

Cette fonction détruit le framebuffer et chaque texture MLX effectivement créée.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static void	free_images(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (game->frame.ptr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `mlx_destroy_image(game->mlx, game->frame.ptr);` : détruit la ressource MLX avec son destructeur.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < 4)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (game->tex[i].ptr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `mlx_destroy_image(game->mlx, game->tex[i].ptr);` : détruit la ressource MLX avec son destructeur.
- `i++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `mlx_destroy_image`. Appelée par `free_game` dans `srcs/cleanup/cleanup.c`.

### À retenir

La fonction `free_images` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `free_game` (ligne 59)

```c
void	free_game(t_game *game)
{
	if (!game)
		return ;
	free_split(game->map.grid);
	game->map.grid = NULL;
	free_config(&game->cfg);
	if (game->mlx)
	{
		free_images(game);
		if (game->win)
			mlx_destroy_window(game->mlx, game->win);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}
```

### Rôle général

Cette fonction détruit toutes les ressources dans l’ordre.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `void	free_game(t_game *game)` : déclare portée, retour, nom et paramètres.
- `if (!game)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `free_split(game->map.grid);` : appelle la fonction indiquée avec ces arguments.
- `game->map.grid = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `free_config(&game->cfg);` : appelle la fonction indiquée avec ces arguments.
- `if (game->mlx)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `free_images(game);` : appelle la fonction indiquée avec ces arguments.
- `if (game->win)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `mlx_destroy_window(game->mlx, game->win);` : détruit la ressource MLX avec son destructeur.
- `mlx_destroy_display(game->mlx);` : détruit la ressource MLX avec son destructeur.
- `free(game->mlx);` : libère une allocation qui ne doit plus être utilisée.

### Liens, mémoire et risques

Appelle `free_split`, `free_config`, `free_images`, `mlx_destroy_window`, `mlx_destroy_display`, `free`. Appelée par `on_destroy` dans `srcs/events/events.c`, `error_exit` dans `srcs/cleanup/error.c`.

### À retenir

détruit toutes les ressources dans l’ordre. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.
# 5. Sources bonus

Les duplications sont reproduites car elles forment des unités de compilation distinctes.

# Fichier : srcs_bonus/main_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 3 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `has_cub_ext` (ligne 19)

```c
static int	has_cub_ext(char *path)
{
	int	len;

	len = ft_strlen(path);
	if (len < 5)
		return (0);
	return (ft_strncmp(path + len - 4, ".cub", 4) == 0);
}
```

### Rôle général

Cette fonction vérifie que le chemin possède un nom suivi du suffixe `.cub`.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *path` : chaîne C.

### Explication ligne par ligne

- `static int	has_cub_ext(char *path)` : déclare portée, retour, nom et paramètres.
- `int	len;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `len = ft_strlen(path);` : calcule la droite et range le résultat dans la cible gauche.
- `if (len < 5)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (ft_strncmp(path + len - 4, ".cub", 4) == 0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`, `ft_strncmp`. Appelée par `main` dans `srcs_bonus/main_bonus.c`.

### À retenir

La fonction `has_cub_ext` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `hook_events` (ligne 33)

```c
static void	hook_events(t_game *game)
{
	mlx_hook(game->win, EVT_KEY_PRESS, MASK_KEY_PRESS, on_key_press, game);
	mlx_hook(game->win, EVT_MOTION, MASK_POINTER, on_mouse_move, game);
	mlx_hook(game->win, EVT_DESTROY, MASK_STRUCTURE, on_destroy, game);
	mlx_loop_hook(game->mlx, render_frame, game);
}
```

### Rôle général

Cette fonction branche les callbacks clavier, souris, fermeture et rendu du bonus.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static void	hook_events(t_game *game)` : déclare portée, retour, nom et paramètres.
- `mlx_hook(game->win, EVT_KEY_PRESS, MASK_KEY_PRESS, on_key_press, game);` : appelle la fonction indiquée avec ces arguments.
- `mlx_hook(game->win, EVT_MOTION, MASK_POINTER, on_mouse_move, game);` : appelle la fonction indiquée avec ces arguments.
- `mlx_hook(game->win, EVT_DESTROY, MASK_STRUCTURE, on_destroy, game);` : appelle la fonction indiquée avec ces arguments.
- `mlx_loop_hook(game->mlx, render_frame, game);` : appelle la fonction indiquée avec ces arguments.

### Liens, mémoire et risques

Appelle `mlx_hook`, `mlx_loop_hook`. Appelée par `main` dans `srcs_bonus/main_bonus.c`.

### À retenir

La fonction `hook_events` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `main` (ligne 50)

```c
int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	if (argc != 2)
		return (error_exit(&game, "usage: ./cub3D_bonus <scene.cub>"));
	if (!has_cub_ext(argv[1]))
		return (error_exit(&game, "scene file must end in .cub"));
	parse_scene(&game, argv[1]);
	if (init_game(&game))
		return (error_exit(&game, "mlx initialization failed"));
	if (load_textures(&game))
		return (error_exit(&game, "could not load a texture"));
	hook_events(&game);
	mlx_loop(game.mlx);
	return (0);
}
```

### Rôle général

Cette fonction ordonne la vie complète du processus.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `int argc` : entier servant d’indice, code, taille ou fd.
- `char **argv` : double pointeur/tableau de chaînes.

### Explication ligne par ligne

- `int	main(int argc, char **argv)` : déclare portée, retour, nom et paramètres.
- `t_game	game;` : déclare une variable locale de type `t_game`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `ft_bzero(&game, sizeof(t_game));` : appelle la fonction indiquée avec ces arguments.
- `if (argc != 2)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(&game, "usage: ./cub3D_bonus <scene.cub>"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!has_cub_ext(argv[1]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(&game, "scene file must end in .cub"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `parse_scene(&game, argv[1]);` : appelle la fonction indiquée avec ces arguments.
- `if (init_game(&game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(&game, "mlx initialization failed"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (load_textures(&game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(&game, "could not load a texture"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `hook_events(&game);` : appelle la fonction indiquée avec ces arguments.
- `mlx_loop(game.mlx);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_bzero`, `error_exit`, `has_cub_ext`, `parse_scene`, `init_game`, `load_textures`, `hook_events`, `mlx_loop`. Aucun appelant applicatif : point d’entrée ou fonction conservée pour MLX.

### À retenir

ordonne la vie complète du processus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/init/init_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 2 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `init_frame` (ligne 20)

```c
static int	init_frame(t_game *game)
{
	game->frame.ptr = mlx_new_image(game->mlx, WIN_W, WIN_H);
	if (!game->frame.ptr)
		return (-1);
	game->frame.addr = mlx_get_data_addr(game->frame.ptr, &game->frame.bpp,
			&game->frame.line_len, &game->frame.endian);
	game->frame.w = WIN_W;
	game->frame.h = WIN_H;
	return (0);
}
```

### Rôle général

Cette fonction crée le framebuffer et récupère ses métadonnées de pixels.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static int	init_frame(t_game *game)` : déclare portée, retour, nom et paramètres.
- `game->frame.ptr = mlx_new_image(game->mlx, WIN_W, WIN_H);` : calcule la droite et range le résultat dans la cible gauche.
- `if (!game->frame.ptr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `game->frame.addr = mlx_get_data_addr(game->frame.ptr, &game->frame.bpp,` : calcule la droite et range le résultat dans la cible gauche.
- `&game->frame.line_len, &game->frame.endian);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `game->frame.w = WIN_W;` : calcule la droite et range le résultat dans la cible gauche.
- `game->frame.h = WIN_H;` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `mlx_new_image`, `mlx_get_data_addr`. Appelée par `init_game` dans `srcs_bonus/init/init_bonus.c`.

### À retenir

La fonction `init_frame` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `init_game` (ligne 38)

```c
int	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (-1);
	game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, WIN_TITLE);
	if (!game->win)
		return (-1);
	if (init_frame(game))
		return (-1);
	game->mouse_on = 1;
	game->mouse_x = WIN_W / 2;
	mlx_mouse_hide(game->mlx, game->win);
	mlx_mouse_move(game->mlx, game->win, WIN_W / 2, WIN_H / 2);
	return (0);
}
```

### Rôle général

Cette fonction crée le contexte, la fenêtre et l’image.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	init_game(t_game *game)` : déclare portée, retour, nom et paramètres.
- `game->mlx = mlx_init();` : calcule la droite et range le résultat dans la cible gauche.
- `if (!game->mlx)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, WIN_TITLE);` : calcule la droite et range le résultat dans la cible gauche.
- `if (!game->win)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (init_frame(game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `game->mouse_on = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `game->mouse_x = WIN_W / 2;` : calcule la droite et range le résultat dans la cible gauche.
- `mlx_mouse_hide(game->mlx, game->win);` : appelle la fonction indiquée avec ces arguments.
- `mlx_mouse_move(game->mlx, game->win, WIN_W / 2, WIN_H / 2);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `mlx_init`, `mlx_new_window`, `init_frame`, `mlx_mouse_hide`, `mlx_mouse_move`. Appelée par `main` dans `srcs_bonus/main_bonus.c`.

### À retenir

crée le contexte, la fenêtre et l’image. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/init/textures_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 2 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `load_one` (ligne 20)

```c
static int	load_one(t_game *game, int idx)
{
	t_img	*tex;

	tex = &game->tex[idx];
	tex->ptr = mlx_xpm_file_to_image(game->mlx, game->cfg.tex_path[idx],
			&tex->w, &tex->h);
	if (!tex->ptr)
		return (-1);
	tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp, &tex->line_len,
			&tex->endian);
	if (!tex->addr)
		return (-1);
	return (0);
}
```

### Rôle général

Cette fonction charge une texture XPM dans la case demandée.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int idx` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	load_one(t_game *game, int idx)` : déclare portée, retour, nom et paramètres.
- `t_img	*tex;` : déclare un pointeur local de base `t_img`; il doit recevoir une adresse valide avant d’être déréférencé.
- `tex = &game->tex[idx];` : calcule la droite et range le résultat dans la cible gauche.
- `tex->ptr = mlx_xpm_file_to_image(game->mlx, game->cfg.tex_path[idx],` : calcule la droite et range le résultat dans la cible gauche.
- `&tex->w, &tex->h);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `if (!tex->ptr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp, &tex->line_len,` : calcule la droite et range le résultat dans la cible gauche.
- `&tex->endian);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `if (!tex->addr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `mlx_xpm_file_to_image`, `mlx_get_data_addr`. Appelée par `load_textures` dans `srcs_bonus/init/textures_bonus.c`.

### À retenir

La fonction `load_one` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `load_textures` (ligne 41)

```c
int	load_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (load_one(game, i))
			return (-1);
		i++;
	}
	return (0);
}
```

### Rôle général

Cette fonction charge toutes les textures XPM.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	load_textures(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < TEX_COUNT)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (load_one(game, i))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `load_one`. Appelée par `main` dans `srcs_bonus/main_bonus.c`.

### À retenir

charge toutes les textures XPM. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/parse/parse_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 2 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `handle_elements` (ligne 23)

```c
static int	handle_elements(t_game *game, int fd, char **map_first)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (line_is_blank(line))
			free(line);
		else if (!is_element_line(line))
			return (*map_first = line, 0);
		else if (parse_element(game, line))
			return (free(line), -1);
		else
			free(line);
		line = get_next_line(fd);
	}
	*map_first = NULL;
	return (0);
}
```

### Rôle général

Cette fonction lit la configuration jusqu’au début de carte.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int fd` : entier servant d’indice, code, taille ou fd.
- `char **map_first` : double pointeur/tableau de chaînes.

### Explication ligne par ligne

- `static int	handle_elements(t_game *game, int fd, char **map_first)` : déclare portée, retour, nom et paramètres.
- `char	*line;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.
- `while (line)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (line_is_blank(line))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `free(line);` : libère une allocation qui ne doit plus être utilisée.
- `else if (!is_element_line(line))` : teste cette alternative si les précédentes ont échoué.
- `return (*map_first = line, 0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `else if (parse_element(game, line))` : teste cette alternative si les précédentes ont échoué.
- `return (free(line), -1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `else` : traite le cas restant.
- `free(line);` : libère une allocation qui ne doit plus être utilisée.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.
- `*map_first = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `get_next_line`, `line_is_blank`, `free`, `is_element_line`, `parse_element`. Appelée par `parse_scene` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

lit la configuration jusqu’au début de carte. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_scene` (ligne 50)

```c
int	parse_scene(t_game *game, char *path)
{
	int		fd;
	char	*first;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (error_exit(game, "cannot open scene file"));
	if (handle_elements(game, fd, &first))
		return (drain_fd(fd), close(fd),
			error_exit(game, "invalid or duplicate element"));
	if (!all_elements_set(&game->cfg) || !first)
	{
		free(first);
		drain_fd(fd);
		close(fd);
		return (error_exit(game, "missing element or empty map"));
	}
	if (read_map(game, fd, first))
		return (drain_fd(fd), close(fd),
			error_exit(game, "could not read map"));
	close(fd);
	if (validate_map(game))
		return (error_exit(game, "map is not closed or has bad characters"));
	if (find_player(game))
		return (error_exit(game, "map must contain exactly one player"));
	return (0);
}
```

### Rôle général

Cette fonction ouvre, analyse et valide la scène.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `char *path` : chaîne C.

### Explication ligne par ligne

- `int	parse_scene(t_game *game, char *path)` : déclare portée, retour, nom et paramètres.
- `int		fd;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `char	*first;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `fd = open(path, O_RDONLY);` : calcule la droite et range le résultat dans la cible gauche.
- `if (fd < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(game, "cannot open scene file"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (handle_elements(game, fd, &first))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (drain_fd(fd), close(fd),` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `error_exit(game, "invalid or duplicate element"));` : appelle la fonction indiquée avec ces arguments.
- `if (!all_elements_set(&game->cfg) || !first)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `free(first);` : libère une allocation qui ne doit plus être utilisée.
- `drain_fd(fd);` : appelle la fonction indiquée avec ces arguments.
- `close(fd);` : appelle la fonction indiquée avec ces arguments.
- `return (error_exit(game, "missing element or empty map"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (read_map(game, fd, first))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (drain_fd(fd), close(fd),` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `error_exit(game, "could not read map"));` : appelle la fonction indiquée avec ces arguments.
- `close(fd);` : appelle la fonction indiquée avec ces arguments.
- `if (validate_map(game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(game, "map is not closed or has bad characters"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (find_player(game))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (error_exit(game, "map must contain exactly one player"));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `open`, `error_exit`, `handle_elements`, `drain_fd`, `close`, `all_elements_set`, `free`, `read_map`, `validate_map`, `find_player`. Appelée par `main` dans `srcs_bonus/main_bonus.c`.

### À retenir

ouvre, analyse et valide la scène. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/parse/parse_elements_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 5 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `tex_index` (ligne 20)

```c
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
```

### Rôle général

Cette fonction convertit l’identifiant de texture en constante d’indice.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *line` : chaîne C.

### Explication ligne par ligne

- `static int	tex_index(char *line)` : déclare portée, retour, nom et paramètres.
- `while (*line == ' ' || *line == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `if (!ft_strncmp(line, "NO", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_NO);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!ft_strncmp(line, "SO", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_SO);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!ft_strncmp(line, "WE", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_WE);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!ft_strncmp(line, "EA", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_EA);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!ft_strncmp(line, "DO", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_DOOR);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!ft_strncmp(line, "OD", 2))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (TEX_DOOR_OPEN);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strncmp`. Appelée par `parse_texture` dans `srcs_bonus/parse/parse_elements_bonus.c`.

### À retenir

La fonction `tex_index` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `extract_path` (ligne 45)

```c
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
```

### Rôle général

Cette fonction alloue le chemin situé après l’identifiant, sans les blancs finaux.

### Prototype, paramètres et retour

Retour `char *` : adresse ou NULL.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `static char	*extract_path(char *line)` : déclare portée, retour, nom et paramètres.
- `int	len;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `while (*line == ' ' || *line == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `line += 2;` : avance le pointeur de deux caractères pour sauter l’identifiant de texture.
- `while (*line == ' ' || *line == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `len = ft_strlen(line);` : calcule la droite et range le résultat dans la cible gauche.
- `while (len > 0 && (line[len - 1] == ' ' || line[len - 1] == '\t'` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `|| line[len - 1] == '\n'))` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `len--;` : fait avancer/reculer le compteur d’une unité.
- `if (len == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (NULL);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (ft_substr(line, 0, len));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`, `ft_substr`. Appelée par `parse_texture` dans `srcs_bonus/parse/parse_elements_bonus.c`.

### À retenir

La fonction `extract_path` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_texture` (ligne 67)

```c
int	parse_texture(t_config *cfg, char *line)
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
```

### Rôle général

Cette fonction associe un chemin alloué à son indice et pose le drapeau de présence.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_config *cfg` : adresse de la configuration.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	parse_texture(t_config *cfg, char *line)` : déclare portée, retour, nom et paramètres.
- `int	idx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `idx = tex_index(line);` : calcule la droite et range le résultat dans la cible gauche.
- `if (idx < 0 || cfg->tex_set[idx])` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `cfg->tex_path[idx] = extract_path(line);` : calcule la droite et range le résultat dans la cible gauche.
- `if (!cfg->tex_path[idx])` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `cfg->tex_set[idx] = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `tex_index`, `extract_path`. Appelée par `parse_element` dans `srcs_bonus/parse/parse_elements_bonus.c`.

### À retenir

La fonction `parse_texture` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_element` (ligne 85)

```c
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
```

### Rôle général

Cette fonction dirige une ligne reconnue vers le parseur de couleur ou de texture.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	parse_element(t_game *game, char *line)` : déclare portée, retour, nom et paramètres.
- `char	*p;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `p = line;` : calcule la droite et range le résultat dans la cible gauche.
- `while (*p == ' ' || *p == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `p++;` : fait avancer/reculer le compteur d’une unité.
- `if (*p == 'F' || *p == 'C')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (parse_color(&game->cfg, line));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (parse_texture(&game->cfg, line));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `parse_color`, `parse_texture`. Appelée par `handle_elements` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

La fonction `parse_element` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `all_elements_set` (ligne 102)

```c
int	all_elements_set(t_config *cfg)
{
	return (cfg->tex_set[TEX_NO] && cfg->tex_set[TEX_SO]
		&& cfg->tex_set[TEX_WE] && cfg->tex_set[TEX_EA]
		&& cfg->tex_set[TEX_DOOR] && cfg->tex_set[TEX_DOOR_OPEN]
		&& cfg->floor_set && cfg->ceil_set);
}
```

### Rôle général

Cette fonction retourne vrai seulement lorsque tous les éléments requis ont été rencontrés.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_config *cfg` : adresse de la configuration.

### Explication ligne par ligne

- `int	all_elements_set(t_config *cfg)` : déclare portée, retour, nom et paramètres.
- `return (cfg->tex_set[TEX_NO] && cfg->tex_set[TEX_SO]` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `&& cfg->tex_set[TEX_WE] && cfg->tex_set[TEX_EA]` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `&& cfg->tex_set[TEX_DOOR] && cfg->tex_set[TEX_DOOR_OPEN]` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `&& cfg->floor_set && cfg->ceil_set);` : continue l’expression ou le contrôle commencé à la ligne précédente.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `parse_scene` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

La fonction `all_elements_set` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/parse/parse_color_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 3 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `byte_value` (ligne 20)

```c
static int	byte_value(char *s)
{
	int	value;
	int	digits;

	while (*s == ' ' || *s == '\t' || *s == '\n')
		s++;
	value = 0;
	digits = 0;
	while (*s >= '0' && *s <= '9')
	{
		value = value * 10 + (*s - '0');
		if (value > 255)
			return (-1);
		digits++;
		s++;
	}
	while (*s == ' ' || *s == '\t' || *s == '\n')
		s++;
	if (digits == 0 || *s != '\0')
		return (-1);
	return (value);
}
```

### Rôle général

Cette fonction analyse une composante décimale RGB et refuse toute valeur hors de 0 à 255.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *s` : chaîne C.

### Explication ligne par ligne

- `static int	byte_value(char *s)` : déclare portée, retour, nom et paramètres.
- `int	value;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	digits;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `while (*s == ' ' || *s == '\t' || *s == '\n')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `s++;` : fait avancer/reculer le compteur d’une unité.
- `value = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `digits = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (*s >= '0' && *s <= '9')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `value = value * 10 + (*s - '0');` : calcule la droite et range le résultat dans la cible gauche.
- `if (value > 255)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `digits++;` : fait avancer/reculer le compteur d’une unité.
- `s++;` : fait avancer/reculer le compteur d’une unité.
- `while (*s == ' ' || *s == '\t' || *s == '\n')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `s++;` : fait avancer/reculer le compteur d’une unité.
- `if (digits == 0 || *s != '\0')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (value);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `parse_rgb` dans `srcs_bonus/parse/parse_color_bonus.c`.

### À retenir

La fonction `byte_value` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_rgb` (ligne 49)

```c
static int	parse_rgb(char *s, int *color)
{
	char	**parts;
	int		rgb[3];
	int		i;

	parts = ft_split(s, ',');
	if (!parts)
		return (-1);
	i = 0;
	while (parts[i] && i < 3)
	{
		rgb[i] = byte_value(parts[i]);
		if (rgb[i] < 0)
			return (free_split(parts), -1);
		i++;
	}
	if (i != 3 || parts[3])
		return (free_split(parts), -1);
	free_split(parts);
	*color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	return (0);
}
```

### Rôle général

Cette fonction valide trois composantes et construit 0xRRGGBB.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *s` : chaîne C.
- `int *color` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	parse_rgb(char *s, int *color)` : déclare portée, retour, nom et paramètres.
- `char	**parts;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `int		rgb[3];` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `parts = ft_split(s, ',');` : obtient une allocation sur le tas, à contrôler puis libérer.
- `if (!parts)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (parts[i] && i < 3)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `rgb[i] = byte_value(parts[i]);` : calcule la droite et range le résultat dans la cible gauche.
- `if (rgb[i] < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (free_split(parts), -1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `if (i != 3 || parts[3])` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (free_split(parts), -1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `free_split(parts);` : appelle la fonction indiquée avec ces arguments.
- `*color = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_split`, `byte_value`, `free_split`. Appelée par `parse_color` dans `srcs_bonus/parse/parse_color_bonus.c`.

### À retenir

valide trois composantes et construit 0xRRGGBB. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `parse_color` (ligne 79)

```c
int	parse_color(t_config *cfg, char *line)
{
	int	is_floor;

	while (*line == ' ' || *line == '\t')
		line++;
	is_floor = (*line == 'F');
	line++;
	if ((is_floor && cfg->floor_set) || (!is_floor && cfg->ceil_set))
		return (-1);
	if (is_floor && parse_rgb(line, &cfg->floor_color) == 0)
		return (cfg->floor_set = 1, 0);
	if (!is_floor && parse_rgb(line, &cfg->ceil_color) == 0)
		return (cfg->ceil_set = 1, 0);
	return (-1);
}
```

### Rôle général

Cette fonction analyse F ou C, refuse le doublon et stocke la couleur empaquetée.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_config *cfg` : adresse de la configuration.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	parse_color(t_config *cfg, char *line)` : déclare portée, retour, nom et paramètres.
- `int	is_floor;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `while (*line == ' ' || *line == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `is_floor = (*line == 'F');` : calcule la droite et range le résultat dans la cible gauche.
- `line++;` : fait avancer/reculer le compteur d’une unité.
- `if ((is_floor && cfg->floor_set) || (!is_floor && cfg->ceil_set))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (is_floor && parse_rgb(line, &cfg->floor_color) == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (cfg->floor_set = 1, 0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (!is_floor && parse_rgb(line, &cfg->ceil_color) == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (cfg->ceil_set = 1, 0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `parse_rgb`. Appelée par `parse_element` dans `srcs_bonus/parse/parse_elements_bonus.c`.

### À retenir

La fonction `parse_color` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/parse/parse_map_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 4 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `strip_newline` (ligne 20)

```c
static char	*strip_newline(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		len--;
	return (ft_substr(line, 0, len));
}
```

### Rôle général

Cette fonction alloue une copie de ligne sans son newline final mais avec ses espaces.

### Prototype, paramètres et retour

Retour `char *` : adresse ou NULL.
- `char *line` : chaîne C.

### Explication ligne par ligne

- `static char	*strip_newline(char *line)` : déclare portée, retour, nom et paramètres.
- `int	len;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `len = ft_strlen(line);` : calcule la droite et range le résultat dans la cible gauche.
- `if (len > 0 && line[len - 1] == '\n')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `len--;` : fait avancer/reculer le compteur d’une unité.
- `return (ft_substr(line, 0, len));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`, `ft_substr`. Appelée par `read_map` dans `srcs_bonus/parse/parse_map_bonus.c`.

### À retenir

La fonction `strip_newline` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `add_row` (ligne 36)

```c
static int	add_row(t_map *map, char *row)
{
	char	**new;
	int		i;

	new = malloc(sizeof(char *) * (map->height + 2));
	if (!new)
		return (-1);
	i = 0;
	while (i < map->height)
	{
		new[i] = map->grid[i];
		i++;
	}
	new[i] = row;
	new[i + 1] = NULL;
	free(map->grid);
	map->grid = new;
	map->height++;
	return (0);
}
```

### Rôle général

Cette fonction agrandit le tableau de lignes, transfère les pointeurs existants et ajoute la nouvelle ligne.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_map *map` : adresse de la grille.
- `char *row` : chaîne C.

### Explication ligne par ligne

- `static int	add_row(t_map *map, char *row)` : déclare portée, retour, nom et paramètres.
- `char	**new;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `int		i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `new = malloc(sizeof(char *) * (map->height + 2));` : obtient une allocation sur le tas, à contrôler puis libérer.
- `if (!new)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < map->height)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `new[i] = map->grid[i];` : calcule la droite et range le résultat dans la cible gauche.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `new[i] = row;` : calcule la droite et range le résultat dans la cible gauche.
- `new[i + 1] = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `free(map->grid);` : libère une allocation qui ne doit plus être utilisée.
- `map->grid = new;` : calcule la droite et range le résultat dans la cible gauche.
- `map->height++;` : fait avancer/reculer le compteur d’une unité.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `malloc`, `free`. Appelée par `read_map` dans `srcs_bonus/parse/parse_map_bonus.c`.

### À retenir

La fonction `add_row` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `finalize_map` (ligne 64)

```c
static void	finalize_map(t_map *map)
{
	int	i;
	int	len;

	while (map->height > 0 && line_is_blank(map->grid[map->height - 1]))
	{
		free(map->grid[map->height - 1]);
		map->height--;
		map->grid[map->height] = NULL;
	}
	map->width = 0;
	i = 0;
	while (i < map->height)
	{
		len = ft_strlen(map->grid[i]);
		if (len > map->width)
			map->width = len;
		i++;
	}
}
```

### Rôle général

Cette fonction supprime les lignes blanches finales et calcule la largeur maximale.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_map *map` : adresse de la grille.

### Explication ligne par ligne

- `static void	finalize_map(t_map *map)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	len;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `while (map->height > 0 && line_is_blank(map->grid[map->height - 1]))` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `free(map->grid[map->height - 1]);` : libère une allocation qui ne doit plus être utilisée.
- `map->height--;` : fait avancer/reculer le compteur d’une unité.
- `map->grid[map->height] = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `map->width = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < map->height)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `len = ft_strlen(map->grid[i]);` : calcule la droite et range le résultat dans la cible gauche.
- `if (len > map->width)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `map->width = len;` : calcule la droite et range le résultat dans la cible gauche.
- `i++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `line_is_blank`, `free`, `ft_strlen`. Appelée par `read_map` dans `srcs_bonus/parse/parse_map_bonus.c`.

### À retenir

La fonction `finalize_map` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `read_map` (ligne 92)

```c
int	read_map(t_game *game, int fd, char *first_line)
{
	char	*line;
	char	*row;

	line = first_line;
	while (line)
	{
		row = strip_newline(line);
		free(line);
		if (!row || add_row(&game->map, row))
			return (free(row), -1);
		line = get_next_line(fd);
	}
	finalize_map(&game->map);
	if (game->map.height == 0)
		return (-1);
	return (0);
}
```

### Rôle général

Cette fonction construit le tableau dynamique des lignes.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int fd` : entier servant d’indice, code, taille ou fd.
- `char *first_line` : chaîne C.

### Explication ligne par ligne

- `int	read_map(t_game *game, int fd, char *first_line)` : déclare portée, retour, nom et paramètres.
- `char	*line;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `char	*row;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `line = first_line;` : calcule la droite et range le résultat dans la cible gauche.
- `while (line)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `row = strip_newline(line);` : calcule la droite et range le résultat dans la cible gauche.
- `free(line);` : libère une allocation qui ne doit plus être utilisée.
- `if (!row || add_row(&game->map, row))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (free(row), -1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.
- `finalize_map(&game->map);` : appelle la fonction indiquée avec ces arguments.
- `if (game->map.height == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `strip_newline`, `free`, `add_row`, `get_next_line`, `finalize_map`. Appelée par `parse_scene` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

construit le tableau dynamique des lignes. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/parse/parse_validate_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 4 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `is_player` (ligne 18)

```c
static int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}
```

### Rôle général

Cette fonction retourne vrai pour N, S, E ou W.

### Prototype, paramètres et retour

Retour `int` : entier de statut, booléen ou valeur selon le contexte.
- `char c` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	is_player(char c)` : déclare portée, retour, nom et paramètres.
- `return (c == 'N' || c == 'S' || c == 'E' || c == 'W');` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `check_cell` dans `srcs_bonus/parse/parse_validate_bonus.c`.

### À retenir

La fonction `is_player` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `leaky` (ligne 29)

```c
static int	leaky(t_map *map, int i, int j)
{
	if (i < 0 || i >= map->height)
		return (1);
	if (j < 0 || j >= (int)ft_strlen(map->grid[i]))
		return (1);
	if (map->grid[i][j] == ' ')
		return (1);
	return (0);
}
```

### Rôle général

Cette fonction retourne vrai pour un voisin hors limites, au-delà d’une ligne ou égal à un espace.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_map *map` : adresse de la grille.
- `int i` : entier servant d’indice, code, taille ou fd.
- `int j` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	leaky(t_map *map, int i, int j)` : déclare portée, retour, nom et paramètres.
- `if (i < 0 || i >= map->height)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (j < 0 || j >= (int)ft_strlen(map->grid[i]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (map->grid[i][j] == ' ')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`. Appelée par `check_cell` dans `srcs_bonus/parse/parse_validate_bonus.c`.

### À retenir

La fonction `leaky` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `check_cell` (ligne 47)

```c
static int	check_cell(t_map *map, int i, int j)
{
	char	c;

	c = map->grid[i][j];
	if (c != CH_EMPTY && c != CH_WALL && c != CH_SPACE && c != CH_DOOR
		&& !is_player(c))
		return (-1);
	if ((c == CH_EMPTY || is_player(c)) && (leaky(map, i - 1, j)
			|| leaky(map, i + 1, j) || leaky(map, i, j - 1)
			|| leaky(map, i, j + 1)))
		return (-1);
	return (0);
}
```

### Rôle général

Cette fonction refuse un caractère interdit ou une case marchable ouverte sur le vide.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_map *map` : adresse de la grille.
- `int i` : entier servant d’indice, code, taille ou fd.
- `int j` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	check_cell(t_map *map, int i, int j)` : déclare portée, retour, nom et paramètres.
- `char	c;` : déclare une variable locale de type `char`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `c = map->grid[i][j];` : calcule la droite et range le résultat dans la cible gauche.
- `if (c != CH_EMPTY && c != CH_WALL && c != CH_SPACE && c != CH_DOOR` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `&& !is_player(c))` : appelle la fonction indiquée avec ces arguments.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if ((c == CH_EMPTY || is_player(c)) && (leaky(map, i - 1, j)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `|| leaky(map, i + 1, j) || leaky(map, i, j - 1)` : appelle la fonction indiquée avec ces arguments.
- `|| leaky(map, i, j + 1)))` : appelle la fonction indiquée avec ces arguments.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `is_player`, `leaky`. Appelée par `validate_map` dans `srcs_bonus/parse/parse_validate_bonus.c`.

### À retenir

La fonction `check_cell` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `validate_map` (ligne 67)

```c
int	validate_map(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (game->map.grid[i][j])
		{
			if (check_cell(&game->map, i, j))
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}
```

### Rôle général

Cette fonction contrôle caractères et fermeture.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	validate_map(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	j;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < game->map.height)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `j = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (game->map.grid[i][j])` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (check_cell(&game->map, i, j))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `j++;` : fait avancer/reculer le compteur d’une unité.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `check_cell`. Appelée par `parse_scene` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

contrôle caractères et fermeture. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/parse/parse_player_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 4 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `is_spawn` (ligne 18)

```c
static int	is_spawn(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}
```

### Rôle général

Cette fonction retourne vrai pour N, S, E ou W.

### Prototype, paramètres et retour

Retour `int` : entier de statut, booléen ou valeur selon le contexte.
- `char c` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	is_spawn(char c)` : déclare portée, retour, nom et paramètres.
- `return (c == 'N' || c == 'S' || c == 'E' || c == 'W');` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `find_player` dans `srcs_bonus/parse/parse_player_bonus.c`.

### À retenir

La fonction `is_spawn` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `set_player_dir` (ligne 27)

```c
void	set_player_dir(t_player *p, char c)
{
	p->dirx = 0;
	p->diry = 0;
	p->planex = 0;
	p->planey = 0;
	if (c == 'N')
	{
		p->diry = -1;
		p->planex = 0.66;
	}
	else if (c == 'S')
	{
		p->diry = 1;
		p->planex = -0.66;
	}
	else if (c == 'E')
	{
		p->dirx = 1;
		p->planey = 0.66;
	}
	else if (c == 'W')
	{
		p->dirx = -1;
		p->planey = -0.66;
	}
}
```

### Rôle général

Cette fonction associe à N/S/E/W une direction unitaire et un plan perpendiculaire de longueur 0.66.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_player *p` : adresse de la caméra.
- `char c` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `void	set_player_dir(t_player *p, char c)` : déclare portée, retour, nom et paramètres.
- `p->dirx = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `p->diry = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planex = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planey = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `if (c == 'N')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `p->diry = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planex = 0.66;` : calcule la droite et range le résultat dans la cible gauche.
- `else if (c == 'S')` : teste cette alternative si les précédentes ont échoué.
- `p->diry = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planex = -0.66;` : calcule la droite et range le résultat dans la cible gauche.
- `else if (c == 'E')` : teste cette alternative si les précédentes ont échoué.
- `p->dirx = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planey = 0.66;` : calcule la droite et range le résultat dans la cible gauche.
- `else if (c == 'W')` : teste cette alternative si les précédentes ont échoué.
- `p->dirx = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planey = -0.66;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `place_player` dans `srcs_bonus/parse/parse_player_bonus.c`.

### À retenir

La fonction `set_player_dir` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `place_player` (ligne 60)

```c
static void	place_player(t_game *game, int i, int j)
{
	game->player.posx = j + 0.5;
	game->player.posy = i + 0.5;
	set_player_dir(&game->player, game->map.grid[i][j]);
	game->map.grid[i][j] = CH_EMPTY;
}
```

### Rôle général

Cette fonction place le joueur au centre, initialise sa caméra et transforme le spawn en sol.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `int i` : entier servant d’indice, code, taille ou fd.
- `int j` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static void	place_player(t_game *game, int i, int j)` : déclare portée, retour, nom et paramètres.
- `game->player.posx = j + 0.5;` : calcule la droite et range le résultat dans la cible gauche.
- `game->player.posy = i + 0.5;` : calcule la droite et range le résultat dans la cible gauche.
- `set_player_dir(&game->player, game->map.grid[i][j]);` : appelle la fonction indiquée avec ces arguments.
- `game->map.grid[i][j] = CH_EMPTY;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `set_player_dir`. Appelée par `find_player` dans `srcs_bonus/parse/parse_player_bonus.c`.

### À retenir

La fonction `place_player` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `find_player` (ligne 73)

```c
int	find_player(t_game *game)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	i = -1;
	while (++i < game->map.height)
	{
		j = -1;
		while (game->map.grid[i][++j])
		{
			if (is_spawn(game->map.grid[i][j]))
			{
				count++;
				place_player(game, i, j);
			}
		}
	}
	if (count == 1)
		return (0);
	return (-1);
}
```

### Rôle général

Cette fonction exige un spawn et initialise la caméra.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	find_player(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	j;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	count;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `count = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `i = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `while (++i < game->map.height)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `j = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `while (game->map.grid[i][++j])` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (is_spawn(game->map.grid[i][j]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `count++;` : fait avancer/reculer le compteur d’une unité.
- `place_player(game, i, j);` : appelle la fonction indiquée avec ces arguments.
- `if (count == 1)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (-1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `is_spawn`, `place_player`. Appelée par `parse_scene` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

exige un spawn et initialise la caméra. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/parse/parse_utils_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 5 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `line_is_blank` (ligne 20)

```c
int	line_is_blank(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}
```

### Rôle général

Cette fonction retourne vrai si la ligne ne contient que des espaces, tabulations ou newline.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	line_is_blank(char *line)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (line[i])` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `handle_elements` dans `srcs_bonus/parse/parse_bonus.c`, `finalize_map` dans `srcs_bonus/parse/parse_map_bonus.c`.

### À retenir

La fonction `line_is_blank` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `skip_ws` (ligne 37)

```c
static char	*skip_ws(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}
```

### Rôle général

Cette fonction renvoie l’adresse du premier caractère qui n’est ni espace ni tabulation.

### Prototype, paramètres et retour

Retour `char *` : adresse ou NULL.
- `char *s` : chaîne C.

### Explication ligne par ligne

- `static char	*skip_ws(char *s)` : déclare portée, retour, nom et paramètres.
- `while (*s == ' ' || *s == '\t')` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `s++;` : fait avancer/reculer le compteur d’une unité.
- `return (s);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `match_id` dans `srcs_bonus/parse/parse_utils_bonus.c`.

### À retenir

La fonction `skip_ws` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `match_id` (ligne 49)

```c
static int	match_id(char *s, char *id)
{
	size_t	len;

	s = skip_ws(s);
	len = ft_strlen(id);
	if (ft_strncmp(s, id, len) != 0)
		return (0);
	if (s[len] == ' ' || s[len] == '\t')
		return (1);
	return (0);
}
```

### Rôle général

Cette fonction vérifie un identifiant après les blancs et exige un séparateur.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *s` : chaîne C.
- `char *id` : chaîne C.

### Explication ligne par ligne

- `static int	match_id(char *s, char *id)` : déclare portée, retour, nom et paramètres.
- `size_t	len;` : déclare une variable locale de type `size_t`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `s = skip_ws(s);` : calcule la droite et range le résultat dans la cible gauche.
- `len = ft_strlen(id);` : calcule la droite et range le résultat dans la cible gauche.
- `if (ft_strncmp(s, id, len) != 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (s[len] == ' ' || s[len] == '\t')` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `skip_ws`, `ft_strlen`, `ft_strncmp`. Appelée par `is_element_line` dans `srcs_bonus/parse/parse_utils_bonus.c`.

### À retenir

La fonction `match_id` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `is_element_line` (ligne 67)

```c
int	is_element_line(char *line)
{
	if (match_id(line, "NO") || match_id(line, "SO"))
		return (1);
	if (match_id(line, "WE") || match_id(line, "EA"))
		return (1);
	if (match_id(line, "DO") || match_id(line, "OD"))
		return (1);
	if (match_id(line, "F") || match_id(line, "C"))
		return (1);
	return (0);
}
```

### Rôle général

Cette fonction reconnaît une ligne NO/SO/WE/EA/F/C, plus DO/OD dans le bonus.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `char *line` : chaîne C.

### Explication ligne par ligne

- `int	is_element_line(char *line)` : déclare portée, retour, nom et paramètres.
- `if (match_id(line, "NO") || match_id(line, "SO"))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (match_id(line, "WE") || match_id(line, "EA"))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (match_id(line, "DO") || match_id(line, "OD"))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (match_id(line, "F") || match_id(line, "C"))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `match_id`. Appelée par `handle_elements` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

La fonction `is_element_line` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `drain_fd` (ligne 86)

```c
void	drain_fd(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}
```

### Rôle général

Cette fonction consomme et libère les lignes restantes jusqu’à EOF pour vider le stash GNL.

### Prototype, paramètres et retour

Retour `void` : effets de bord sans valeur.
- `int fd` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `void	drain_fd(int fd)` : déclare portée, retour, nom et paramètres.
- `char	*line;` : déclare un pointeur local de base `char`; il doit recevoir une adresse valide avant d’être déréférencé.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.
- `while (line)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `free(line);` : libère une allocation qui ne doit plus être utilisée.
- `line = get_next_line(fd);` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `get_next_line`, `free`. Appelée par `parse_scene` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

La fonction `drain_fd` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/events/events_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 5 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `on_destroy` (ligne 19)

```c
int	on_destroy(t_game *game)
{
	free_game(game);
	exit(0);
	return (0);
}
```

### Rôle général

Cette fonction nettoie tout l’état puis termine le processus avec le statut 0.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	on_destroy(t_game *game)` : déclare portée, retour, nom et paramètres.
- `free_game(game);` : appelle la fonction indiquée avec ces arguments.
- `exit(0);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `free_game`, `exit`. Appelée par `on_key_press` dans `srcs_bonus/events/events_bonus.c`.

### À retenir

La fonction `on_destroy` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `move_player` (ligne 32)

```c
void	move_player(t_game *game, double mvx, double mvy)
{
	double	nx;
	double	ny;

	nx = game->player.posx + mvx;
	ny = game->player.posy + mvy;
	if (!is_wall(game, (int)nx, (int)game->player.posy))
		game->player.posx = nx;
	if (!is_wall(game, (int)game->player.posx, (int)ny))
		game->player.posy = ny;
}
```

### Rôle général

Cette fonction déplace axe par axe avec collision.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `double mvx` : valeur flottante conservant les fractions.
- `double mvy` : valeur flottante conservant les fractions.

### Explication ligne par ligne

- `void	move_player(t_game *game, double mvx, double mvy)` : déclare portée, retour, nom et paramètres.
- `double	nx;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `double	ny;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `nx = game->player.posx + mvx;` : calcule la droite et range le résultat dans la cible gauche.
- `ny = game->player.posy + mvy;` : calcule la droite et range le résultat dans la cible gauche.
- `if (!is_wall(game, (int)nx, (int)game->player.posy))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `game->player.posx = nx;` : calcule la droite et range le résultat dans la cible gauche.
- `if (!is_wall(game, (int)game->player.posx, (int)ny))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `game->player.posy = ny;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `is_wall`. Appelée par `apply_move` dans `srcs_bonus/events/events_bonus.c`.

### À retenir

déplace axe par axe avec collision. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `rotate_player` (ligne 50)

```c
void	rotate_player(t_player *p, double a)
{
	double	old_dirx;
	double	old_planex;

	old_dirx = p->dirx;
	p->dirx = p->dirx * cos(a) - p->diry * sin(a);
	p->diry = old_dirx * sin(a) + p->diry * cos(a);
	old_planex = p->planex;
	p->planex = p->planex * cos(a) - p->planey * sin(a);
	p->planey = old_planex * sin(a) + p->planey * cos(a);
}
```

### Rôle général

Cette fonction tourne direction et plan avec sin/cos.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_player *p` : adresse de la caméra.
- `double a` : valeur flottante conservant les fractions.

### Explication ligne par ligne

- `void	rotate_player(t_player *p, double a)` : déclare portée, retour, nom et paramètres.
- `double	old_dirx;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `double	old_planex;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `old_dirx = p->dirx;` : calcule la droite et range le résultat dans la cible gauche.
- `p->dirx = p->dirx * cos(a) - p->diry * sin(a);` : calcule la droite et range le résultat dans la cible gauche.
- `p->diry = old_dirx * sin(a) + p->diry * cos(a);` : calcule la droite et range le résultat dans la cible gauche.
- `old_planex = p->planex;` : calcule la droite et range le résultat dans la cible gauche.
- `p->planex = p->planex * cos(a) - p->planey * sin(a);` : calcule la droite et range le résultat dans la cible gauche.
- `p->planey = old_planex * sin(a) + p->planey * cos(a);` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `cos`, `sin`. Appelée par `on_key_press` dans `srcs_bonus/events/events_bonus.c`, `on_mouse_move` dans `srcs_bonus/events/mouse_bonus.c`.

### À retenir

tourne direction et plan avec sin/cos. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `apply_move` (ligne 68)

```c
static void	apply_move(t_game *g, int key)
{
	t_player	*p;

	p = &g->player;
	if (key == KEY_W)
		move_player(g, p->dirx * MOVE_SPEED, p->diry * MOVE_SPEED);
	else if (key == KEY_S)
		move_player(g, -p->dirx * MOVE_SPEED, -p->diry * MOVE_SPEED);
	else if (key == KEY_A)
		move_player(g, p->diry * MOVE_SPEED, -p->dirx * MOVE_SPEED);
	else if (key == KEY_D)
		move_player(g, -p->diry * MOVE_SPEED, p->dirx * MOVE_SPEED);
}
```

### Rôle général

Cette fonction convertit W/A/S/D en un vecteur avant, arrière ou latéral.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *g` : adresse de l’état partagé.
- `int key` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static void	apply_move(t_game *g, int key)` : déclare portée, retour, nom et paramètres.
- `t_player	*p;` : déclare un pointeur local de base `t_player`; il doit recevoir une adresse valide avant d’être déréférencé.
- `p = &g->player;` : calcule la droite et range le résultat dans la cible gauche.
- `if (key == KEY_W)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `move_player(g, p->dirx * MOVE_SPEED, p->diry * MOVE_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_S)` : teste cette alternative si les précédentes ont échoué.
- `move_player(g, -p->dirx * MOVE_SPEED, -p->diry * MOVE_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_A)` : teste cette alternative si les précédentes ont échoué.
- `move_player(g, p->diry * MOVE_SPEED, -p->dirx * MOVE_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_D)` : teste cette alternative si les précédentes ont échoué.
- `move_player(g, -p->diry * MOVE_SPEED, p->dirx * MOVE_SPEED);` : appelle la fonction indiquée avec ces arguments.

### Liens, mémoire et risques

Appelle `move_player`. Appelée par `on_key_press` dans `srcs_bonus/events/events_bonus.c`.

### À retenir

La fonction `apply_move` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `on_key_press` (ligne 88)

```c
int	on_key_press(int key, t_game *game)
{
	if (key == KEY_ESC)
		return (on_destroy(game));
	if (key == KEY_LEFT)
		rotate_player(&game->player, -ROT_SPEED);
	else if (key == KEY_RIGHT)
		rotate_player(&game->player, ROT_SPEED);
	else if (key == KEY_SPACE || key == KEY_E)
		toggle_door(game);
	else
		apply_move(game, key);
	return (0);
}
```

### Rôle général

Cette fonction distribue une pression clavier.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `int key` : entier servant d’indice, code, taille ou fd.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	on_key_press(int key, t_game *game)` : déclare portée, retour, nom et paramètres.
- `if (key == KEY_ESC)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (on_destroy(game));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (key == KEY_LEFT)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `rotate_player(&game->player, -ROT_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_RIGHT)` : teste cette alternative si les précédentes ont échoué.
- `rotate_player(&game->player, ROT_SPEED);` : appelle la fonction indiquée avec ces arguments.
- `else if (key == KEY_SPACE || key == KEY_E)` : teste cette alternative si les précédentes ont échoué.
- `toggle_door(game);` : appelle la fonction indiquée avec ces arguments.
- `else` : traite le cas restant.
- `apply_move(game, key);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `on_destroy`, `rotate_player`, `toggle_door`, `apply_move`. Aucun appelant applicatif : point d’entrée ou fonction conservée pour MLX.

### À retenir

distribue une pression clavier. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/events/mouse_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 1 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `on_mouse_move` (ligne 26)

```c
int	on_mouse_move(int x, int y, t_game *game)
{
	int	dx;

	(void)y;
	if (!game->mouse_on)
		return (0);
	dx = x - game->mouse_x;
	game->mouse_x = x;
	if (dx > WIN_W / 4 || dx < -WIN_W / 4)
		return (0);
	if (dx != 0)
	{
		rotate_player(&game->player, dx * MOUSE_SENS);
		mlx_mouse_move(game->mlx, game->win, WIN_W / 2, WIN_H / 2);
		game->mouse_x = WIN_W / 2;
	}
	return (0);
}
```

### Rôle général

Cette fonction convertit le delta souris en rotation.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `int x` : entier servant d’indice, code, taille ou fd.
- `int y` : entier servant d’indice, code, taille ou fd.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	on_mouse_move(int x, int y, t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	dx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `(void)y;` : indique explicitement que le paramètre vertical est inutilisé et évite un avertissement `-Wunused-parameter`.
- `if (!game->mouse_on)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `dx = x - game->mouse_x;` : calcule la droite et range le résultat dans la cible gauche.
- `game->mouse_x = x;` : calcule la droite et range le résultat dans la cible gauche.
- `if (dx > WIN_W / 4 || dx < -WIN_W / 4)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (dx != 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `rotate_player(&game->player, dx * MOUSE_SENS);` : appelle la fonction indiquée avec ces arguments.
- `mlx_mouse_move(game->mlx, game->win, WIN_W / 2, WIN_H / 2);` : appelle la fonction indiquée avec ces arguments.
- `game->mouse_x = WIN_W / 2;` : calcule la droite et range le résultat dans la cible gauche.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `rotate_player`, `mlx_mouse_move`. Aucun appelant applicatif : point d’entrée ou fonction conservée pour MLX.

### À retenir

convertit le delta souris en rotation. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/events/doors_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 2 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `in_player_cell` (ligne 19)

```c
static int	in_player_cell(t_game *game, int cx, int cy)
{
	return (cx == (int)game->player.posx && cy == (int)game->player.posy);
}
```

### Rôle général

Cette fonction compare une coordonnée de case avec la case actuelle du joueur.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int cx` : entier servant d’indice, code, taille ou fd.
- `int cy` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	in_player_cell(t_game *game, int cx, int cy)` : déclare portée, retour, nom et paramètres.
- `return (cx == (int)game->player.posx && cy == (int)game->player.posy);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `toggle_door` dans `srcs_bonus/events/doors_bonus.c`.

### À retenir

La fonction `in_player_cell` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `toggle_door` (ligne 31)

```c
void	toggle_door(t_game *game)
{
	int	tx;
	int	ty;

	tx = (int)(game->player.posx + game->player.dirx);
	ty = (int)(game->player.posy + game->player.diry);
	if (ty < 0 || ty >= game->map.height)
		return ;
	if (tx < 0 || tx >= (int)ft_strlen(game->map.grid[ty]))
		return ;
	if (game->map.grid[ty][tx] == CH_DOOR)
		game->map.grid[ty][tx] = CH_DOOR_OPEN;
	else if (game->map.grid[ty][tx] == CH_DOOR_OPEN
		&& !in_player_cell(game, tx, ty))
		game->map.grid[ty][tx] = CH_DOOR;
}
```

### Rôle général

Cette fonction bascule la porte devant le joueur.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `void	toggle_door(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	tx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	ty;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `tx = (int)(game->player.posx + game->player.dirx);` : calcule la droite et range le résultat dans la cible gauche.
- `ty = (int)(game->player.posy + game->player.diry);` : calcule la droite et range le résultat dans la cible gauche.
- `if (ty < 0 || ty >= game->map.height)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `if (tx < 0 || tx >= (int)ft_strlen(game->map.grid[ty]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `if (game->map.grid[ty][tx] == CH_DOOR)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `game->map.grid[ty][tx] = CH_DOOR_OPEN;` : calcule la droite et range le résultat dans la cible gauche.
- `else if (game->map.grid[ty][tx] == CH_DOOR_OPEN` : teste cette alternative si les précédentes ont échoué.
- `&& !in_player_cell(game, tx, ty))` : appelle la fonction indiquée avec ces arguments.
- `game->map.grid[ty][tx] = CH_DOOR;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `ft_strlen`, `in_player_cell`. Appelée par `on_key_press` dans `srcs_bonus/events/events_bonus.c`.

### À retenir

bascule la porte devant le joueur. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/render/render_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 3 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `put_pixel` (ligne 20)

```c
void	put_pixel(t_img *img, int x, int y, int color)
{
	if (x < 0 || x >= img->w || y < 0 || y >= img->h)
		return ;
	*(unsigned int *)(img->addr + y * img->line_len + x * (img->bpp / 8))
		= color;
}
```

### Rôle général

Cette fonction écrit un pixel avec contrôle des limites.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_img *img` : adresse d’une image.
- `int x` : entier servant d’indice, code, taille ou fd.
- `int y` : entier servant d’indice, code, taille ou fd.
- `int color` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `void	put_pixel(t_img *img, int x, int y, int color)` : déclare portée, retour, nom et paramètres.
- `if (x < 0 || x >= img->w || y < 0 || y >= img->h)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `*(unsigned int *)(img->addr + y * img->line_len + x * (img->bpp / 8))` : calcule l’adresse du pixel, la caste en pointeur 32 bits puis la déréférence comme destination.
- `= color;` : écrit effectivement la couleur dans les quatre octets du pixel visé.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `draw_background` dans `srcs_bonus/render/render_bonus.c`, `draw_column` dans `srcs_bonus/render/draw_bonus.c`, `draw_door_overlay` dans `srcs_bonus/render/door_bonus.c`, `fill_tile` dans `srcs_bonus/render/minimap_bonus.c`, `draw_player` dans `srcs_bonus/render/minimap_bonus.c`.

### À retenir

écrit un pixel avec contrôle des limites. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `draw_background` (ligne 33)

```c
static void	draw_background(t_game *game)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < WIN_H)
	{
		if (y < WIN_H / 2)
			color = game->cfg.ceil_color;
		else
			color = game->cfg.floor_color;
		x = 0;
		while (x < WIN_W)
		{
			put_pixel(&game->frame, x, y, color);
			x++;
		}
		y++;
	}
}
```

### Rôle général

Cette fonction remplit le haut avec le plafond et le bas avec le sol.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static void	draw_background(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	x;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	y;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	color;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `y = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (y < WIN_H)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (y < WIN_H / 2)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `color = game->cfg.ceil_color;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `color = game->cfg.floor_color;` : calcule la droite et range le résultat dans la cible gauche.
- `x = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (x < WIN_W)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `put_pixel(&game->frame, x, y, color);` : appelle la fonction indiquée avec ces arguments.
- `x++;` : fait avancer/reculer le compteur d’une unité.
- `y++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `put_pixel`. Appelée par `render_frame` dans `srcs_bonus/render/render_bonus.c`.

### À retenir

La fonction `draw_background` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `render_frame` (ligne 62)

```c
int	render_frame(t_game *game)
{
	int	x;

	draw_background(game);
	x = 0;
	while (x < WIN_W)
	{
		cast_column(game, x);
		x++;
	}
	draw_minimap(game);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
```

### Rôle général

Cette fonction construit puis affiche une image complète.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `int	render_frame(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	x;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `draw_background(game);` : appelle la fonction indiquée avec ces arguments.
- `x = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (x < WIN_W)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `cast_column(game, x);` : appelle la fonction indiquée avec ces arguments.
- `x++;` : fait avancer/reculer le compteur d’une unité.
- `draw_minimap(game);` : appelle la fonction indiquée avec ces arguments.
- `mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);` : appelle la fonction indiquée avec ces arguments.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `draw_background`, `cast_column`, `draw_minimap`, `mlx_put_image_to_window`. Aucun appelant applicatif : point d’entrée ou fonction conservée pour MLX.

### À retenir

construit puis affiche une image complète. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/render/raycast_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 5 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `is_wall` (ligne 21)

```c
int	is_wall(t_game *game, int mapx, int mapy)
{
	char	c;

	if (mapy < 0 || mapy >= game->map.height)
		return (1);
	if (mapx < 0 || mapx >= (int)ft_strlen(game->map.grid[mapy]))
		return (1);
	c = game->map.grid[mapy][mapx];
	return (c == CH_WALL || c == CH_DOOR);
}
```

### Rôle général

Cette fonction traite comme obstacle les murs et limites, ainsi que les portes fermées dans le bonus.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int mapx` : entier servant d’indice, code, taille ou fd.
- `int mapy` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `int	is_wall(t_game *game, int mapx, int mapy)` : déclare portée, retour, nom et paramètres.
- `char	c;` : déclare une variable locale de type `char`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (mapy < 0 || mapy >= game->map.height)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (mapx < 0 || mapx >= (int)ft_strlen(game->map.grid[mapy]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `c = game->map.grid[mapy][mapx];` : calcule la droite et range le résultat dans la cible gauche.
- `return (c == CH_WALL || c == CH_DOOR);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`. Appelée par `move_player` dans `srcs_bonus/events/events_bonus.c`, `run_dda` dans `srcs_bonus/render/raycast_bonus.c`.

### À retenir

La fonction `is_wall` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `init_steps` (ligne 37)

```c
static void	init_steps(t_game *g, t_ray *r)
{
	if (r->raydirx < 0)
	{
		r->stepx = -1;
		r->sidedistx = (g->player.posx - r->mapx) * r->deltadistx;
	}
	else
	{
		r->stepx = 1;
		r->sidedistx = (r->mapx + 1.0 - g->player.posx) * r->deltadistx;
	}
	if (r->raydiry < 0)
	{
		r->stepy = -1;
		r->sidedisty = (g->player.posy - r->mapy) * r->deltadisty;
	}
	else
	{
		r->stepy = 1;
		r->sidedisty = (r->mapy + 1.0 - g->player.posy) * r->deltadisty;
	}
}
```

### Rôle général

Cette fonction prépare pas et distances DDA.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *g` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `static void	init_steps(t_game *g, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `if (r->raydirx < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->stepx = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->sidedistx = (g->player.posx - r->mapx) * r->deltadistx;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r->stepx = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->sidedistx = (r->mapx + 1.0 - g->player.posx) * r->deltadistx;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->raydiry < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->stepy = -1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->sidedisty = (g->player.posy - r->mapy) * r->deltadisty;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r->stepy = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->sidedisty = (r->mapy + 1.0 - g->player.posy) * r->deltadisty;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `init_ray` dans `srcs_bonus/render/raycast_bonus.c`.

### À retenir

prépare pas et distances DDA. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `init_ray` (ligne 66)

```c
static void	init_ray(t_game *g, t_ray *r, int x)
{
	r->camerax = 2.0 * x / WIN_W - 1;
	r->raydirx = g->player.dirx + g->player.planex * r->camerax;
	r->raydiry = g->player.diry + g->player.planey * r->camerax;
	r->mapx = (int)g->player.posx;
	r->mapy = (int)g->player.posy;
	r->deltadistx = fabs(1.0 / r->raydirx);
	r->deltadisty = fabs(1.0 / r->raydiry);
	init_steps(g, r);
}
```

### Rôle général

Cette fonction calcule le rayon d’une colonne.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *g` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.
- `int x` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static void	init_ray(t_game *g, t_ray *r, int x)` : déclare portée, retour, nom et paramètres.
- `r->camerax = 2.0 * x / WIN_W - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->raydirx = g->player.dirx + g->player.planex * r->camerax;` : calcule la droite et range le résultat dans la cible gauche.
- `r->raydiry = g->player.diry + g->player.planey * r->camerax;` : calcule la droite et range le résultat dans la cible gauche.
- `r->mapx = (int)g->player.posx;` : calcule la droite et range le résultat dans la cible gauche.
- `r->mapy = (int)g->player.posy;` : calcule la droite et range le résultat dans la cible gauche.
- `r->deltadistx = fabs(1.0 / r->raydirx);` : calcule la droite et range le résultat dans la cible gauche.
- `r->deltadisty = fabs(1.0 / r->raydiry);` : calcule la droite et range le résultat dans la cible gauche.
- `init_steps(g, r);` : appelle la fonction indiquée avec ces arguments.

### Liens, mémoire et risques

Appelle `fabs`, `init_steps`. Appelée par `cast_column` dans `srcs_bonus/render/raycast_bonus.c`.

### À retenir

calcule le rayon d’une colonne. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `run_dda` (ligne 85)

```c
static void	run_dda(t_game *g, t_ray *r)
{
	int	hit;

	hit = 0;
	r->dhit = 0;
	while (!hit)
	{
		if (r->sidedistx < r->sidedisty)
		{
			r->sidedistx += r->deltadistx;
			r->mapx += r->stepx;
			r->side = 0;
		}
		else
		{
			r->sidedisty += r->deltadisty;
			r->mapy += r->stepy;
			r->side = 1;
		}
		record_door(g, r);
		if (is_wall(g, r->mapx, r->mapy))
			hit = 1;
	}
}
```

### Rôle général

Cette fonction avance de frontière en frontière jusqu’au mur.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *g` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `static void	run_dda(t_game *g, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `int	hit;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `hit = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `r->dhit = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (!hit)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (r->sidedistx < r->sidedisty)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->sidedistx += r->deltadistx;` : ajoute la distance séparant deux frontières X afin de viser la frontière X suivante.
- `r->mapx += r->stepx;` : passe à la case voisine sur X, dans le sens -1 ou +1 du rayon.
- `r->side = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r->sidedisty += r->deltadisty;` : ajoute la distance séparant deux frontières Y afin de viser la frontière Y suivante.
- `r->mapy += r->stepy;` : passe à la case voisine sur Y, dans le sens -1 ou +1 du rayon.
- `r->side = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `record_door(g, r);` : appelle la fonction indiquée avec ces arguments.
- `if (is_wall(g, r->mapx, r->mapy))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `hit = 1;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `record_door`, `is_wall`. Appelée par `cast_column` dans `srcs_bonus/render/raycast_bonus.c`.

### À retenir

avance de frontière en frontière jusqu’au mur. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `cast_column` (ligne 116)

```c
void	cast_column(t_game *game, int x)
{
	t_ray	r;

	init_ray(game, &r, x);
	run_dda(game, &r);
	if (r.side == 0)
		r.perpwalldist = r.sidedistx - r.deltadistx;
	else
		r.perpwalldist = r.sidedisty - r.deltadisty;
	if (r.perpwalldist <= 0)
		r.perpwalldist = 1e-6;
	r.lineheight = (int)(WIN_H / r.perpwalldist);
	r.drawstart = -r.lineheight / 2 + WIN_H / 2;
	if (r.drawstart < 0)
		r.drawstart = 0;
	r.drawend = r.lineheight / 2 + WIN_H / 2;
	if (r.drawend >= WIN_H)
		r.drawend = WIN_H - 1;
	draw_column(game, x, &r);
	if (r.dhit)
		draw_door_overlay(game, x, &r);
}
```

### Rôle général

Cette fonction projette l’impact en bande verticale.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `int x` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `void	cast_column(t_game *game, int x)` : déclare portée, retour, nom et paramètres.
- `t_ray	r;` : déclare une variable locale de type `t_ray`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `init_ray(game, &r, x);` : appelle la fonction indiquée avec ces arguments.
- `run_dda(game, &r);` : appelle la fonction indiquée avec ces arguments.
- `if (r.side == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r.perpwalldist = r.sidedistx - r.deltadistx;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r.perpwalldist = r.sidedisty - r.deltadisty;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r.perpwalldist <= 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r.perpwalldist = 1e-6;` : calcule la droite et range le résultat dans la cible gauche.
- `r.lineheight = (int)(WIN_H / r.perpwalldist);` : calcule la droite et range le résultat dans la cible gauche.
- `r.drawstart = -r.lineheight / 2 + WIN_H / 2;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r.drawstart < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r.drawstart = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `r.drawend = r.lineheight / 2 + WIN_H / 2;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r.drawend >= WIN_H)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r.drawend = WIN_H - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `draw_column(game, x, &r);` : appelle la fonction indiquée avec ces arguments.
- `if (r.dhit)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `draw_door_overlay(game, x, &r);` : appelle la fonction indiquée avec ces arguments.

### Liens, mémoire et risques

Appelle `init_ray`, `run_dda`, `draw_column`, `draw_door_overlay`. Appelée par `render_frame` dans `srcs_bonus/render/render_bonus.c`.

### À retenir

projette l’impact en bande verticale. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/render/draw_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 5 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `is_door` (ligne 19)

```c
int	is_door(char c)
{
	return (c == CH_DOOR);
}
```

### Rôle général

Cette fonction retourne vrai uniquement pour une porte fermée `D`.

### Prototype, paramètres et retour

Retour `int` : entier de statut, booléen ou valeur selon le contexte.
- `char c` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `int	is_door(char c)` : déclare portée, retour, nom et paramètres.
- `return (c == CH_DOOR);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `pick_texture` dans `srcs_bonus/render/draw_bonus.c`.

### À retenir

La fonction `is_door` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `tex_pixel` (ligne 28)

```c
int	tex_pixel(t_img *tex, int x, int y)
{
	int	offset;

	if (x < 0 || x >= tex->w || y < 0 || y >= tex->h)
		return (0);
	offset = y * tex->line_len + x * (tex->bpp / 8);
	return (*(unsigned int *)(tex->addr + offset));
}
```

### Rôle général

Cette fonction lit un pixel de texture après contrôle des limites.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_img *tex` : adresse d’une image.
- `int x` : entier servant d’indice, code, taille ou fd.
- `int y` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `int	tex_pixel(t_img *tex, int x, int y)` : déclare portée, retour, nom et paramètres.
- `int	offset;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (x < 0 || x >= tex->w || y < 0 || y >= tex->h)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (0);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `offset = y * tex->line_len + x * (tex->bpp / 8);` : calcule la droite et range le résultat dans la cible gauche.
- `return (*(unsigned int *)(tex->addr + offset));` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `draw_column` dans `srcs_bonus/render/draw_bonus.c`, `draw_door_overlay` dans `srcs_bonus/render/door_bonus.c`.

### À retenir

La fonction `tex_pixel` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `pick_texture` (ligne 45)

```c
static t_img	*pick_texture(t_game *game, t_ray *r)
{
	if (is_door(game->map.grid[r->mapy][r->mapx]))
		return (&game->tex[TEX_DOOR]);
	if (r->side == 0)
	{
		if (r->raydirx > 0)
			return (&game->tex[TEX_WE]);
		return (&game->tex[TEX_EA]);
	}
	if (r->raydiry > 0)
		return (&game->tex[TEX_NO]);
	return (&game->tex[TEX_SO]);
}
```

### Rôle général

Cette fonction choisit la texture selon la case frappée, l’axe et le sens du rayon.

### Prototype, paramètres et retour

Retour `t_img *` : adresse ou NULL.
- `t_game *game` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `static t_img	*pick_texture(t_game *game, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `if (is_door(game->map.grid[r->mapy][r->mapx]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (&game->tex[TEX_DOOR]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (r->side == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `if (r->raydirx > 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (&game->tex[TEX_WE]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (&game->tex[TEX_EA]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (r->raydiry > 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (&game->tex[TEX_NO]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (&game->tex[TEX_SO]);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `is_door`. Appelée par `draw_column` dans `srcs_bonus/render/draw_bonus.c`.

### À retenir

La fonction `pick_texture` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `wall_texx` (ligne 65)

```c
static int	wall_texx(t_game *game, t_ray *r, t_img *tex)
{
	double	wallx;
	int		texx;

	if (r->side == 0)
		wallx = game->player.posy + r->perpwalldist * r->raydiry;
	else
		wallx = game->player.posx + r->perpwalldist * r->raydirx;
	wallx -= floor(wallx);
	texx = (int)(wallx * tex->w);
	if (r->side == 0 && r->raydirx > 0)
		texx = tex->w - texx - 1;
	if (r->side == 1 && r->raydiry < 0)
		texx = tex->w - texx - 1;
	return (texx);
}
```

### Rôle général

Cette fonction convertit la fraction du point d’impact en colonne de texture.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.
- `t_img *tex` : adresse d’une image.

### Explication ligne par ligne

- `static int	wall_texx(t_game *game, t_ray *r, t_img *tex)` : déclare portée, retour, nom et paramètres.
- `double	wallx;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		texx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (r->side == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `wallx = game->player.posy + r->perpwalldist * r->raydiry;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `wallx = game->player.posx + r->perpwalldist * r->raydirx;` : calcule la droite et range le résultat dans la cible gauche.
- `wallx -= floor(wallx);` : appelle la fonction indiquée avec ces arguments.
- `texx = (int)(wallx * tex->w);` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->side == 0 && r->raydirx > 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texx = tex->w - texx - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->side == 1 && r->raydiry < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texx = tex->w - texx - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `return (texx);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `floor`. Appelée par `draw_column` dans `srcs_bonus/render/draw_bonus.c`.

### À retenir

La fonction `wall_texx` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `draw_column` (ligne 89)

```c
void	draw_column(t_game *game, int x, t_ray *r)
{
	t_img	*tex;
	int		texx;
	int		texy;
	int		y;
	double	pos;

	tex = pick_texture(game, r);
	texx = wall_texx(game, r, tex);
	pos = (r->drawstart - WIN_H / 2.0 + r->lineheight / 2.0)
		* ((double)tex->h / r->lineheight);
	y = r->drawstart;
	while (y <= r->drawend)
	{
		texy = (int)pos;
		if (texy < 0)
			texy = 0;
		if (texy >= tex->h)
			texy = tex->h - 1;
		pos += (double)tex->h / r->lineheight;
		put_pixel(&game->frame, x, y, tex_pixel(tex, texx, texy));
		y++;
	}
}
```

### Rôle général

Cette fonction échantillonne et dessine la texture.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `int x` : entier servant d’indice, code, taille ou fd.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `void	draw_column(t_game *game, int x, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `t_img	*tex;` : déclare un pointeur local de base `t_img`; il doit recevoir une adresse valide avant d’être déréférencé.
- `int		texx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		texy;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		y;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `double	pos;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `tex = pick_texture(game, r);` : calcule la droite et range le résultat dans la cible gauche.
- `texx = wall_texx(game, r, tex);` : calcule la droite et range le résultat dans la cible gauche.
- `pos = (r->drawstart - WIN_H / 2.0 + r->lineheight / 2.0)` : calcule la droite et range le résultat dans la cible gauche.
- `* ((double)tex->h / r->lineheight);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `y = r->drawstart;` : calcule la droite et range le résultat dans la cible gauche.
- `while (y <= r->drawend)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `texy = (int)pos;` : calcule la droite et range le résultat dans la cible gauche.
- `if (texy < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texy = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `if (texy >= tex->h)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texy = tex->h - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `pos += (double)tex->h / r->lineheight;` : avance dans la texture du nombre de texels correspondant à un pixel écran.
- `put_pixel(&game->frame, x, y, tex_pixel(tex, texx, texy));` : appelle la fonction indiquée avec ces arguments.
- `y++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `pick_texture`, `wall_texx`, `put_pixel`, `tex_pixel`. Appelée par `cast_column` dans `srcs_bonus/render/raycast_bonus.c`.

### À retenir

échantillonne et dessine la texture. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/render/door_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 5 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `record_door` (ligne 22)

```c
void	record_door(t_game *game, t_ray *r)
{
	if (r->dhit)
		return ;
	if (r->mapy < 0 || r->mapy >= game->map.height)
		return ;
	if (r->mapx < 0 || r->mapx >= (int)ft_strlen(game->map.grid[r->mapy]))
		return ;
	if (game->map.grid[r->mapy][r->mapx] != CH_DOOR_OPEN)
		return ;
	r->dhit = 1;
	r->dside = r->side;
	if (r->side == 0)
		r->ddist = r->sidedistx - r->deltadistx;
	else
		r->ddist = r->sidedisty - r->deltadisty;
}
```

### Rôle général

Cette fonction mémorise la première porte ouverte traversée sans arrêter le rayon.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `void	record_door(t_game *game, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `if (r->dhit)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `if (r->mapy < 0 || r->mapy >= game->map.height)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `if (r->mapx < 0 || r->mapx >= (int)ft_strlen(game->map.grid[r->mapy]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `if (game->map.grid[r->mapy][r->mapx] != CH_DOOR_OPEN)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `r->dhit = 1;` : calcule la droite et range le résultat dans la cible gauche.
- `r->dside = r->side;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->side == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->ddist = r->sidedistx - r->deltadistx;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `r->ddist = r->sidedisty - r->deltadisty;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

Appelle `ft_strlen`. Appelée par `run_dda` dans `srcs_bonus/render/raycast_bonus.c`.

### À retenir

La fonction `record_door` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `door_strip` (ligne 45)

```c
static void	door_strip(t_ray *r)
{
	if (r->ddist < 1e-6)
		r->ddist = 1e-6;
	r->lineheight = (int)(WIN_H / r->ddist);
	r->drawstart = -r->lineheight / 2 + WIN_H / 2;
	if (r->drawstart < 0)
		r->drawstart = 0;
	r->drawend = r->lineheight / 2 + WIN_H / 2;
	if (r->drawend >= WIN_H)
		r->drawend = WIN_H - 1;
}
```

### Rôle général

Cette fonction calcule et borne la bande verticale d’une porte ouverte.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `static void	door_strip(t_ray *r)` : déclare portée, retour, nom et paramètres.
- `if (r->ddist < 1e-6)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->ddist = 1e-6;` : calcule la droite et range le résultat dans la cible gauche.
- `r->lineheight = (int)(WIN_H / r->ddist);` : calcule la droite et range le résultat dans la cible gauche.
- `r->drawstart = -r->lineheight / 2 + WIN_H / 2;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->drawstart < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->drawstart = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `r->drawend = r->lineheight / 2 + WIN_H / 2;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->drawend >= WIN_H)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `r->drawend = WIN_H - 1;` : calcule la droite et range le résultat dans la cible gauche.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `draw_door_overlay` dans `srcs_bonus/render/door_bonus.c`.

### À retenir

La fonction `door_strip` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `door_texx` (ligne 63)

```c
static int	door_texx(t_game *game, t_ray *r, t_img *tex)
{
	double	wallx;
	int		texx;

	if (r->dside == 0)
		wallx = game->player.posy + r->ddist * r->raydiry;
	else
		wallx = game->player.posx + r->ddist * r->raydirx;
	wallx -= floor(wallx);
	texx = (int)(wallx * tex->w);
	if (r->dside == 0 && r->raydirx > 0)
		texx = tex->w - texx - 1;
	if (r->dside == 1 && r->raydiry < 0)
		texx = tex->w - texx - 1;
	return (texx);
}
```

### Rôle général

Cette fonction calcule la colonne de texture correspondant à l’impact sur la porte.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `t_ray *r` : adresse du rayon temporaire.
- `t_img *tex` : adresse d’une image.

### Explication ligne par ligne

- `static int	door_texx(t_game *game, t_ray *r, t_img *tex)` : déclare portée, retour, nom et paramètres.
- `double	wallx;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		texx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (r->dside == 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `wallx = game->player.posy + r->ddist * r->raydiry;` : calcule la droite et range le résultat dans la cible gauche.
- `else` : traite le cas restant.
- `wallx = game->player.posx + r->ddist * r->raydirx;` : calcule la droite et range le résultat dans la cible gauche.
- `wallx -= floor(wallx);` : appelle la fonction indiquée avec ces arguments.
- `texx = (int)(wallx * tex->w);` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->dside == 0 && r->raydirx > 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texx = tex->w - texx - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `if (r->dside == 1 && r->raydiry < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texx = tex->w - texx - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `return (texx);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `floor`. Appelée par `draw_door_overlay` dans `srcs_bonus/render/door_bonus.c`.

### À retenir

La fonction `door_texx` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `door_texy` (ligne 85)

```c
static int	door_texy(t_img *tex, double *pos, t_ray *r)
{
	int	texy;

	texy = (int)*pos;
	if (texy < 0)
		texy = 0;
	if (texy >= tex->h)
		texy = tex->h - 1;
	*pos += (double)tex->h / r->lineheight;
	return (texy);
}
```

### Rôle général

Cette fonction calcule la ligne de texture courante puis avance la position verticale.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_img *tex` : adresse d’une image.
- `double *pos` : valeur flottante conservant les fractions.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `static int	door_texy(t_img *tex, double *pos, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `int	texy;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `texy = (int)*pos;` : calcule la droite et range le résultat dans la cible gauche.
- `if (texy < 0)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texy = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `if (texy >= tex->h)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `texy = tex->h - 1;` : calcule la droite et range le résultat dans la cible gauche.
- `*pos += (double)tex->h / r->lineheight;` : déréférence le pointeur de position puis avance l’échantillonnage vertical.
- `return (texy);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

N’appelle pas d’autre fonction notable. Appelée par `draw_door_overlay` dans `srcs_bonus/render/door_bonus.c`.

### À retenir

La fonction `door_texy` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `draw_door_overlay` (ligne 103)

```c
void	draw_door_overlay(t_game *game, int x, t_ray *r)
{
	t_img	*tex;
	int		texx;
	int		y;
	int		color;
	double	pos;

	tex = &game->tex[TEX_DOOR_OPEN];
	door_strip(r);
	texx = door_texx(game, r, tex);
	pos = (r->drawstart - WIN_H / 2.0 + r->lineheight / 2.0)
		* ((double)tex->h / r->lineheight);
	y = r->drawstart;
	while (y <= r->drawend)
	{
		color = tex_pixel(tex, texx, door_texy(tex, &pos, r));
		if (color != DOOR_ALPHA)
			put_pixel(&game->frame, x, y, color);
		y++;
	}
}
```

### Rôle général

Cette fonction superpose la porte ouverte transparente.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `int x` : entier servant d’indice, code, taille ou fd.
- `t_ray *r` : adresse du rayon temporaire.

### Explication ligne par ligne

- `void	draw_door_overlay(t_game *game, int x, t_ray *r)` : déclare portée, retour, nom et paramètres.
- `t_img	*tex;` : déclare un pointeur local de base `t_img`; il doit recevoir une adresse valide avant d’être déréférencé.
- `int		texx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		y;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int		color;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `double	pos;` : déclare une variable locale de type `double`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `tex = &game->tex[TEX_DOOR_OPEN];` : calcule la droite et range le résultat dans la cible gauche.
- `door_strip(r);` : appelle la fonction indiquée avec ces arguments.
- `texx = door_texx(game, r, tex);` : calcule la droite et range le résultat dans la cible gauche.
- `pos = (r->drawstart - WIN_H / 2.0 + r->lineheight / 2.0)` : calcule la droite et range le résultat dans la cible gauche.
- `* ((double)tex->h / r->lineheight);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `y = r->drawstart;` : calcule la droite et range le résultat dans la cible gauche.
- `while (y <= r->drawend)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `color = tex_pixel(tex, texx, door_texy(tex, &pos, r));` : calcule la droite et range le résultat dans la cible gauche.
- `if (color != DOOR_ALPHA)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `put_pixel(&game->frame, x, y, color);` : appelle la fonction indiquée avec ces arguments.
- `y++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `door_strip`, `door_texx`, `tex_pixel`, `door_texy`, `put_pixel`. Appelée par `cast_column` dans `srcs_bonus/render/raycast_bonus.c`.

### À retenir

superpose la porte ouverte transparente. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/render/minimap_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 5 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `cell_color` (ligne 20)

```c
static int	cell_color(t_game *game, int cx, int cy)
{
	char	c;

	if (cy < 0 || cy >= game->map.height)
		return (MINI_BG);
	if (cx < 0 || cx >= (int)ft_strlen(game->map.grid[cy]))
		return (MINI_BG);
	c = game->map.grid[cy][cx];
	if (c == CH_WALL)
		return (MINI_WALL);
	if (c == CH_DOOR)
		return (MINI_DOOR);
	if (c == CH_SPACE)
		return (MINI_BG);
	return (MINI_FLOOR);
}
```

### Rôle général

Cette fonction associe une couleur de mini-carte à une coordonnée de la grille.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `int cx` : entier servant d’indice, code, taille ou fd.
- `int cy` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static int	cell_color(t_game *game, int cx, int cy)` : déclare portée, retour, nom et paramètres.
- `char	c;` : déclare une variable locale de type `char`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (cy < 0 || cy >= game->map.height)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (MINI_BG);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (cx < 0 || cx >= (int)ft_strlen(game->map.grid[cy]))` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (MINI_BG);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `c = game->map.grid[cy][cx];` : calcule la droite et range le résultat dans la cible gauche.
- `if (c == CH_WALL)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (MINI_WALL);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (c == CH_DOOR)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (MINI_DOOR);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `if (c == CH_SPACE)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return (MINI_BG);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.
- `return (MINI_FLOOR);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `ft_strlen`. Appelée par `draw_cells` dans `srcs_bonus/render/minimap_bonus.c`.

### À retenir

La fonction `cell_color` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `fill_tile` (ligne 43)

```c
static void	fill_tile(t_game *game, int sx, int sy, int color)
{
	int	i;
	int	j;

	j = 0;
	while (j < MINI_TILE - 1)
	{
		i = 0;
		while (i < MINI_TILE - 1)
		{
			put_pixel(&game->frame, sx + i, sy + j, color);
			i++;
		}
		j++;
	}
}
```

### Rôle général

Cette fonction remplit une tuile de mini-carte en conservant un espace de grille.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.
- `int sx` : entier servant d’indice, code, taille ou fd.
- `int sy` : entier servant d’indice, code, taille ou fd.
- `int color` : entier servant d’indice, code, taille ou fd.

### Explication ligne par ligne

- `static void	fill_tile(t_game *game, int sx, int sy, int color)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	j;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `j = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (j < MINI_TILE - 1)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < MINI_TILE - 1)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `put_pixel(&game->frame, sx + i, sy + j, color);` : appelle la fonction indiquée avec ces arguments.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `j++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `put_pixel`. Appelée par `draw_cells` dans `srcs_bonus/render/minimap_bonus.c`.

### À retenir

La fonction `fill_tile` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `draw_cells` (ligne 66)

```c
static void	draw_cells(t_game *game)
{
	int	dx;
	int	dy;
	int	pcx;
	int	pcy;

	pcx = (int)game->player.posx;
	pcy = (int)game->player.posy;
	dy = -MINI_RADIUS;
	while (dy <= MINI_RADIUS)
	{
		dx = -MINI_RADIUS;
		while (dx <= MINI_RADIUS)
		{
			fill_tile(game, MINI_MARGIN + (dx + MINI_RADIUS) * MINI_TILE,
				MINI_MARGIN + (dy + MINI_RADIUS) * MINI_TILE,
				cell_color(game, pcx + dx, pcy + dy));
			dx++;
		}
		dy++;
	}
}
```

### Rôle général

Cette fonction dessine les 13 × 13 cases visibles autour du joueur.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static void	draw_cells(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	dx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	dy;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	pcx;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	pcy;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `pcx = (int)game->player.posx;` : calcule la droite et range le résultat dans la cible gauche.
- `pcy = (int)game->player.posy;` : calcule la droite et range le résultat dans la cible gauche.
- `dy = -MINI_RADIUS;` : calcule la droite et range le résultat dans la cible gauche.
- `while (dy <= MINI_RADIUS)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `dx = -MINI_RADIUS;` : calcule la droite et range le résultat dans la cible gauche.
- `while (dx <= MINI_RADIUS)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `fill_tile(game, MINI_MARGIN + (dx + MINI_RADIUS) * MINI_TILE,` : appelle la fonction indiquée avec ces arguments.
- `MINI_MARGIN + (dy + MINI_RADIUS) * MINI_TILE,` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `cell_color(game, pcx + dx, pcy + dy));` : appelle la fonction indiquée avec ces arguments.
- `dx++;` : fait avancer/reculer le compteur d’une unité.
- `dy++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `fill_tile`, `cell_color`. Appelée par `draw_minimap` dans `srcs_bonus/render/minimap_bonus.c`.

### À retenir

La fonction `draw_cells` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `draw_player` (ligne 95)

```c
static void	draw_player(t_game *game)
{
	int	px;
	int	py;
	int	k;

	px = MINI_MARGIN + (int)((MINI_RADIUS + game->player.posx
				- (int)game->player.posx) * MINI_TILE);
	py = MINI_MARGIN + (int)((MINI_RADIUS + game->player.posy
				- (int)game->player.posy) * MINI_TILE);
	k = -2;
	while (k <= 2)
	{
		put_pixel(&game->frame, px + k, py, MINI_PLAYER);
		put_pixel(&game->frame, px, py + k, MINI_PLAYER);
		k++;
	}
	k = 0;
	while (k < MINI_TILE * 2)
	{
		put_pixel(&game->frame, px + (int)(game->player.dirx * k),
			py + (int)(game->player.diry * k), MINI_PLAYER);
		k++;
	}
}
```

### Rôle général

Cette fonction dessine sur la mini-carte la position fractionnaire et la direction du joueur.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static void	draw_player(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	px;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	py;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `int	k;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `px = MINI_MARGIN + (int)((MINI_RADIUS + game->player.posx` : calcule la droite et range le résultat dans la cible gauche.
- `- (int)game->player.posx) * MINI_TILE);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `py = MINI_MARGIN + (int)((MINI_RADIUS + game->player.posy` : calcule la droite et range le résultat dans la cible gauche.
- `- (int)game->player.posy) * MINI_TILE);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `k = -2;` : calcule la droite et range le résultat dans la cible gauche.
- `while (k <= 2)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `put_pixel(&game->frame, px + k, py, MINI_PLAYER);` : appelle la fonction indiquée avec ces arguments.
- `put_pixel(&game->frame, px, py + k, MINI_PLAYER);` : appelle la fonction indiquée avec ces arguments.
- `k++;` : fait avancer/reculer le compteur d’une unité.
- `k = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (k < MINI_TILE * 2)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `put_pixel(&game->frame, px + (int)(game->player.dirx * k),` : appelle la fonction indiquée avec ces arguments.
- `py + (int)(game->player.diry * k), MINI_PLAYER);` : continue l’expression ou le contrôle commencé à la ligne précédente.
- `k++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `put_pixel`. Appelée par `draw_minimap` dans `srcs_bonus/render/minimap_bonus.c`.

### À retenir

La fonction `draw_player` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `draw_minimap` (ligne 125)

```c
void	draw_minimap(t_game *game)
{
	draw_cells(game);
	draw_player(game);
}
```

### Rôle général

Cette fonction dessine cases puis joueur.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `void	draw_minimap(t_game *game)` : déclare portée, retour, nom et paramètres.
- `draw_cells(game);` : appelle la fonction indiquée avec ces arguments.
- `draw_player(game);` : appelle la fonction indiquée avec ces arguments.

### Liens, mémoire et risques

Appelle `draw_cells`, `draw_player`. Appelée par `render_frame` dans `srcs_bonus/render/render_bonus.c`.

### À retenir

dessine cases puis joueur. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/cleanup/error_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 2 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `free_split` (ligne 19)

```c
void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}
```

### Rôle général

Cette fonction libère chaque chaîne d’un tableau NULL-terminé puis le tableau lui-même.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `char **arr` : double pointeur/tableau de chaînes.

### Explication ligne par ligne

- `void	free_split(char **arr)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (!arr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (arr[i])` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `free(arr[i]);` : libère une allocation qui ne doit plus être utilisée.
- `i++;` : fait avancer/reculer le compteur d’une unité.
- `free(arr);` : libère une allocation qui ne doit plus être utilisée.

### Liens, mémoire et risques

Appelle `free`. Appelée par `parse_rgb` dans `srcs_bonus/parse/parse_color_bonus.c`, `free_game` dans `srcs_bonus/cleanup/cleanup_bonus.c`.

### À retenir

La fonction `free_split` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `error_exit` (ligne 41)

```c
int	error_exit(t_game *game, char *msg)
{
	write(2, "Error\n", 6);
	if (msg)
	{
		write(2, msg, ft_strlen(msg));
		write(2, "\n", 1);
	}
	free_game(game);
	exit(1);
	return (1);
}
```

### Rôle général

Cette fonction affiche l’erreur, nettoie et termine.

### Prototype, paramètres et retour

Retour `int` : valeur entière. Selon la fonction, elle représente un booléen, une donnée ou un statut (`0` pour succès et souvent `-1` pour échec).
- `t_game *game` : adresse de l’état partagé.
- `char *msg` : chaîne C.

### Explication ligne par ligne

- `int	error_exit(t_game *game, char *msg)` : déclare portée, retour, nom et paramètres.
- `write(2, "Error\n", 6);` : appelle la fonction indiquée avec ces arguments.
- `if (msg)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `write(2, msg, ft_strlen(msg));` : appelle la fonction indiquée avec ces arguments.
- `write(2, "\n", 1);` : appelle la fonction indiquée avec ces arguments.
- `free_game(game);` : appelle la fonction indiquée avec ces arguments.
- `exit(1);` : appelle la fonction indiquée avec ces arguments.
- `return (1);` : renvoie cette expression; l’opérateur virgule éventuel exécute de gauche à droite.

### Liens, mémoire et risques

Appelle `write`, `ft_strlen`, `free_game`, `exit`. Appelée par `main` dans `srcs_bonus/main_bonus.c`, `parse_scene` dans `srcs_bonus/parse/parse_bonus.c`.

### À retenir

affiche l’erreur, nettoie et termine. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

# Fichier : srcs_bonus/cleanup/cleanup_bonus.c

## Bloc 1 — Include original

```c
#include "cub3d_bonus.h"
```

### Explication détaillée

Cette directive demande au préprocesseur d'insérer les déclarations de `cub3d_bonus.h`. Elle rend visibles les structures, macros et prototypes utilisés ci-dessous. Le garde du header évite une double définition.

## Rôle et dépendances

Ce fichier bonus définit 3 fonction(s) et inclut `cub3d_bonus.h`. Les fonctions statiques sont privées.

## Fonction `free_config` (ligne 20)

```c
static void	free_config(t_config *cfg)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		free(cfg->tex_path[i]);
		cfg->tex_path[i] = NULL;
		i++;
	}
}
```

### Rôle général

Cette fonction libère les chemins de textures possédés par la configuration.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_config *cfg` : adresse de la configuration.

### Explication ligne par ligne

- `static void	free_config(t_config *cfg)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < TEX_COUNT)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `free(cfg->tex_path[i]);` : libère une allocation qui ne doit plus être utilisée.
- `cfg->tex_path[i] = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `i++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `free`. Appelée par `free_game` dans `srcs_bonus/cleanup/cleanup_bonus.c`.

### À retenir

La fonction `free_config` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `free_images` (ligne 39)

```c
static void	free_images(t_game *game)
{
	int	i;

	if (game->frame.ptr)
		mlx_destroy_image(game->mlx, game->frame.ptr);
	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->tex[i].ptr)
			mlx_destroy_image(game->mlx, game->tex[i].ptr);
		i++;
	}
}
```

### Rôle général

Cette fonction détruit le framebuffer et chaque texture MLX effectivement créée.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `static void	free_images(t_game *game)` : déclare portée, retour, nom et paramètres.
- `int	i;` : déclare une variable locale de type `int`; sa valeur est indéterminée jusqu’à son initialisation explicite.
- `if (game->frame.ptr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `mlx_destroy_image(game->mlx, game->frame.ptr);` : détruit la ressource MLX avec son destructeur.
- `i = 0;` : calcule la droite et range le résultat dans la cible gauche.
- `while (i < TEX_COUNT)` : répète tant que la condition est vraie; le compteur/état évolue dans le bloc.
- `if (game->tex[i].ptr)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `mlx_destroy_image(game->mlx, game->tex[i].ptr);` : détruit la ressource MLX avec son destructeur.
- `i++;` : fait avancer/reculer le compteur d’une unité.

### Liens, mémoire et risques

Appelle `mlx_destroy_image`. Appelée par `free_game` dans `srcs_bonus/cleanup/cleanup_bonus.c`.

### À retenir

La fonction `free_images` assure la responsabilité décrite ci-dessus. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.

## Fonction `free_game` (ligne 61)

```c
void	free_game(t_game *game)
{
	if (!game)
		return ;
	free_split(game->map.grid);
	game->map.grid = NULL;
	free_config(&game->cfg);
	if (game->mlx)
	{
		free_images(game);
		if (game->win)
			mlx_destroy_window(game->mlx, game->win);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}
```

### Rôle général

Cette fonction détruit toutes les ressources dans l’ordre.

### Prototype, paramètres et retour

Retour `void` : aucune valeur. La fonction agit uniquement par effets de bord sur les données pointées ou les ressources externes.
- `t_game *game` : adresse de l’état partagé.

### Explication ligne par ligne

- `void	free_game(t_game *game)` : déclare portée, retour, nom et paramètres.
- `if (!game)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `return ;` : quitte immédiatement la fonction void.
- `free_split(game->map.grid);` : appelle la fonction indiquée avec ces arguments.
- `game->map.grid = NULL;` : calcule la droite et range le résultat dans la cible gauche.
- `free_config(&game->cfg);` : appelle la fonction indiquée avec ces arguments.
- `if (game->mlx)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `free_images(game);` : appelle la fonction indiquée avec ces arguments.
- `if (game->win)` : teste la condition; le bloc ne s’exécute que si elle vaut vrai.
- `mlx_destroy_window(game->mlx, game->win);` : détruit la ressource MLX avec son destructeur.
- `mlx_destroy_display(game->mlx);` : détruit la ressource MLX avec son destructeur.
- `free(game->mlx);` : libère une allocation qui ne doit plus être utilisée.

### Liens, mémoire et risques

Appelle `free_split`, `free_config`, `free_images`, `mlx_destroy_window`, `mlx_destroy_display`, `free`. Appelée par `on_destroy` dans `srcs_bonus/events/events_bonus.c`, `error_exit` dans `srcs_bonus/cleanup/error_bonus.c`.

### À retenir

détruit toutes les ressources dans l’ordre. Les exemples numériques détaillés correspondants sont dans `README_EXPLICATION.md`.
# 6. Mémoire, erreurs et exécution

| Ressource | Création | Stockage | Libération |
|---|---|---|---|
| ligne temporaire | `get_next_line` | variable locale `line` | `free(line)` après traitement |
| ligne de carte conservée | `ft_substr` dans `strip_newline` | `map.grid` | `free_split(map.grid)` |
| chemins | extract_path | cfg.tex_path | free_config |
| RGB temporaire | ft_split | parts | free_split |
| contexte/fenêtre/images | MLX | game | destructeurs MLX puis free contexte |

Erreurs certaines : callbacks MLX incompatibles avec le vieux prototype sous la toolchain vérifiée; virgules RGB vides parfois acceptées. Risque bonus : ouvrir une porte utilisée comme bordure peut conduire `pick_texture` à indexer hors carte. Risques potentiels : hypothèse 32 bpp/endian local, collision ponctuelle, adresse de frame non contrôlée et nettoyage non idempotent.

### Nuances vérifiées directement dans le code

- L'obligatoire utilise un `mlx_loop_hook` continu **et** rappelle `render_frame` après chaque pression clavier; le bonus ne fait que modifier l'état dans le callback clavier.
- Aucun hook de relâchement n'est installé : les mouvements suivent les événements KeyPress et l'auto-répétition X11, pas un tableau d'état des touches.
- La fermeture de carte se fait par contrôle des quatre voisins de chaque case marchable; aucun flood fill n'est utilisé.
- `is_wall` obligatoire considère toute case différente de `0` comme bloquante. Le bonus ne bloque explicitement que `1` et `D`, afin que `d` soit traversable.
- `parse_scene` ferme le fd avant `validate_map` et `find_player`; les retours d'erreur antérieurs appellent `drain_fd` pour vider le stash de GNL.
- Les listes « Appelée par » sont calculées séparément pour l'exécutable obligatoire et l'exécutable bonus : deux fonctions homonymes dans les deux arbres ne s'appellent pas entre elles.

## Ordre réel

```text
main → parse_scene → handle_elements/parse_element → read_map
→ validate_map → find_player → init_game → load_textures
→ hooks → mlx_loop → render_frame
→ draw_background → cast_column × 1280
→ init_ray → run_dda → draw_column → blit
→ événements mouvement/rotation → nouvelles frames
→ on_destroy → free_game → exit(0)
```

## Vérification de couverture

### Fichiers

- [x] Makefile
- [x] includes/cub3d.h
- [x] includes/cub3d_bonus.h
- [x] srcs/main.c
- [x] srcs/init/init.c
- [x] srcs/init/textures.c
- [x] srcs/parse/parse.c
- [x] srcs/parse/parse_elements.c
- [x] srcs/parse/parse_color.c
- [x] srcs/parse/parse_map.c
- [x] srcs/parse/parse_validate.c
- [x] srcs/parse/parse_player.c
- [x] srcs/parse/parse_utils.c
- [x] srcs/events/events.c
- [x] srcs/render/render.c
- [x] srcs/render/raycast.c
- [x] srcs/render/draw.c
- [x] srcs/cleanup/error.c
- [x] srcs/cleanup/cleanup.c
- [x] srcs_bonus/main_bonus.c
- [x] srcs_bonus/init/init_bonus.c
- [x] srcs_bonus/init/textures_bonus.c
- [x] srcs_bonus/parse/parse_bonus.c
- [x] srcs_bonus/parse/parse_elements_bonus.c
- [x] srcs_bonus/parse/parse_color_bonus.c
- [x] srcs_bonus/parse/parse_map_bonus.c
- [x] srcs_bonus/parse/parse_validate_bonus.c
- [x] srcs_bonus/parse/parse_player_bonus.c
- [x] srcs_bonus/parse/parse_utils_bonus.c
- [x] srcs_bonus/events/events_bonus.c
- [x] srcs_bonus/events/mouse_bonus.c
- [x] srcs_bonus/events/doors_bonus.c
- [x] srcs_bonus/render/render_bonus.c
- [x] srcs_bonus/render/raycast_bonus.c
- [x] srcs_bonus/render/draw_bonus.c
- [x] srcs_bonus/render/door_bonus.c
- [x] srcs_bonus/render/minimap_bonus.c
- [x] srcs_bonus/cleanup/error_bonus.c
- [x] srcs_bonus/cleanup/cleanup_bonus.c

### Fonctions

- [x] `has_cub_ext` — `srcs/main.c:19`
- [x] `main` — `srcs/main.c:38`
- [x] `init_frame` — `srcs/init/init.c:20`
- [x] `init_game` — `srcs/init/init.c:37`
- [x] `load_one` — `srcs/init/textures.c:20`
- [x] `load_textures` — `srcs/init/textures.c:40`
- [x] `handle_elements` — `srcs/parse/parse.c:23`
- [x] `parse_scene` — `srcs/parse/parse.c:50`
- [x] `tex_index` — `srcs/parse/parse_elements.c:19`
- [x] `extract_path` — `srcs/parse/parse_elements.c:40`
- [x] `parse_texture` — `srcs/parse/parse_elements.c:62`
- [x] `parse_element` — `srcs/parse/parse_elements.c:80`
- [x] `all_elements_set` — `srcs/parse/parse_elements.c:96`
- [x] `byte_value` — `srcs/parse/parse_color.c:20`
- [x] `parse_rgb` — `srcs/parse/parse_color.c:49`
- [x] `parse_color` — `srcs/parse/parse_color.c:79`
- [x] `strip_newline` — `srcs/parse/parse_map.c:20`
- [x] `add_row` — `srcs/parse/parse_map.c:36`
- [x] `finalize_map` — `srcs/parse/parse_map.c:64`
- [x] `read_map` — `srcs/parse/parse_map.c:92`
- [x] `is_player` — `srcs/parse/parse_validate.c:18`
- [x] `leaky` — `srcs/parse/parse_validate.c:28`
- [x] `check_cell` — `srcs/parse/parse_validate.c:44`
- [x] `validate_map` — `srcs/parse/parse_validate.c:63`
- [x] `is_spawn` — `srcs/parse/parse_player.c:18`
- [x] `set_player_dir` — `srcs/parse/parse_player.c:27`
- [x] `place_player` — `srcs/parse/parse_player.c:60`
- [x] `find_player` — `srcs/parse/parse_player.c:73`
- [x] `line_is_blank` — `srcs/parse/parse_utils.c:20`
- [x] `skip_ws` — `srcs/parse/parse_utils.c:37`
- [x] `match_id` — `srcs/parse/parse_utils.c:49`
- [x] `is_element_line` — `srcs/parse/parse_utils.c:67`
- [x] `drain_fd` — `srcs/parse/parse_utils.c:84`
- [x] `on_destroy` — `srcs/events/events.c:19`
- [x] `move_player` — `srcs/events/events.c:31`
- [x] `rotate_player` — `srcs/events/events.c:48`
- [x] `apply_move` — `srcs/events/events.c:66`
- [x] `on_key_press` — `srcs/events/events.c:86`
- [x] `put_pixel` — `srcs/render/render.c:20`
- [x] `draw_background` — `srcs/render/render.c:33`
- [x] `render_frame` — `srcs/render/render.c:61`
- [x] `is_wall` — `srcs/render/raycast.c:20`
- [x] `init_steps` — `srcs/render/raycast.c:35`
- [x] `init_ray` — `srcs/render/raycast.c:59`
- [x] `run_dda` — `srcs/render/raycast.c:76`
- [x] `cast_column` — `srcs/render/raycast.c:105`
- [x] `tex_pixel` — `srcs/render/draw.c:19`
- [x] `pick_texture` — `srcs/render/draw.c:34`
- [x] `wall_texx` — `srcs/render/draw.c:52`
- [x] `draw_column` — `srcs/render/draw.c:76`
- [x] `free_split` — `srcs/cleanup/error.c:19`
- [x] `error_exit` — `srcs/cleanup/error.c:41`
- [x] `free_config` — `srcs/cleanup/cleanup.c:19`
- [x] `free_images` — `srcs/cleanup/cleanup.c:37`
- [x] `free_game` — `srcs/cleanup/cleanup.c:59`
- [x] `has_cub_ext` — `srcs_bonus/main_bonus.c:19`
- [x] `hook_events` — `srcs_bonus/main_bonus.c:33`
- [x] `main` — `srcs_bonus/main_bonus.c:50`
- [x] `init_frame` — `srcs_bonus/init/init_bonus.c:20`
- [x] `init_game` — `srcs_bonus/init/init_bonus.c:38`
- [x] `load_one` — `srcs_bonus/init/textures_bonus.c:20`
- [x] `load_textures` — `srcs_bonus/init/textures_bonus.c:41`
- [x] `handle_elements` — `srcs_bonus/parse/parse_bonus.c:23`
- [x] `parse_scene` — `srcs_bonus/parse/parse_bonus.c:50`
- [x] `tex_index` — `srcs_bonus/parse/parse_elements_bonus.c:20`
- [x] `extract_path` — `srcs_bonus/parse/parse_elements_bonus.c:45`
- [x] `parse_texture` — `srcs_bonus/parse/parse_elements_bonus.c:67`
- [x] `parse_element` — `srcs_bonus/parse/parse_elements_bonus.c:85`
- [x] `all_elements_set` — `srcs_bonus/parse/parse_elements_bonus.c:102`
- [x] `byte_value` — `srcs_bonus/parse/parse_color_bonus.c:20`
- [x] `parse_rgb` — `srcs_bonus/parse/parse_color_bonus.c:49`
- [x] `parse_color` — `srcs_bonus/parse/parse_color_bonus.c:79`
- [x] `strip_newline` — `srcs_bonus/parse/parse_map_bonus.c:20`
- [x] `add_row` — `srcs_bonus/parse/parse_map_bonus.c:36`
- [x] `finalize_map` — `srcs_bonus/parse/parse_map_bonus.c:64`
- [x] `read_map` — `srcs_bonus/parse/parse_map_bonus.c:92`
- [x] `is_player` — `srcs_bonus/parse/parse_validate_bonus.c:18`
- [x] `leaky` — `srcs_bonus/parse/parse_validate_bonus.c:29`
- [x] `check_cell` — `srcs_bonus/parse/parse_validate_bonus.c:47`
- [x] `validate_map` — `srcs_bonus/parse/parse_validate_bonus.c:67`
- [x] `is_spawn` — `srcs_bonus/parse/parse_player_bonus.c:18`
- [x] `set_player_dir` — `srcs_bonus/parse/parse_player_bonus.c:27`
- [x] `place_player` — `srcs_bonus/parse/parse_player_bonus.c:60`
- [x] `find_player` — `srcs_bonus/parse/parse_player_bonus.c:73`
- [x] `line_is_blank` — `srcs_bonus/parse/parse_utils_bonus.c:20`
- [x] `skip_ws` — `srcs_bonus/parse/parse_utils_bonus.c:37`
- [x] `match_id` — `srcs_bonus/parse/parse_utils_bonus.c:49`
- [x] `is_element_line` — `srcs_bonus/parse/parse_utils_bonus.c:67`
- [x] `drain_fd` — `srcs_bonus/parse/parse_utils_bonus.c:86`
- [x] `on_destroy` — `srcs_bonus/events/events_bonus.c:19`
- [x] `move_player` — `srcs_bonus/events/events_bonus.c:32`
- [x] `rotate_player` — `srcs_bonus/events/events_bonus.c:50`
- [x] `apply_move` — `srcs_bonus/events/events_bonus.c:68`
- [x] `on_key_press` — `srcs_bonus/events/events_bonus.c:88`
- [x] `on_mouse_move` — `srcs_bonus/events/mouse_bonus.c:26`
- [x] `in_player_cell` — `srcs_bonus/events/doors_bonus.c:19`
- [x] `toggle_door` — `srcs_bonus/events/doors_bonus.c:31`
- [x] `put_pixel` — `srcs_bonus/render/render_bonus.c:20`
- [x] `draw_background` — `srcs_bonus/render/render_bonus.c:33`
- [x] `render_frame` — `srcs_bonus/render/render_bonus.c:62`
- [x] `is_wall` — `srcs_bonus/render/raycast_bonus.c:21`
- [x] `init_steps` — `srcs_bonus/render/raycast_bonus.c:37`
- [x] `init_ray` — `srcs_bonus/render/raycast_bonus.c:66`
- [x] `run_dda` — `srcs_bonus/render/raycast_bonus.c:85`
- [x] `cast_column` — `srcs_bonus/render/raycast_bonus.c:116`
- [x] `is_door` — `srcs_bonus/render/draw_bonus.c:19`
- [x] `tex_pixel` — `srcs_bonus/render/draw_bonus.c:28`
- [x] `pick_texture` — `srcs_bonus/render/draw_bonus.c:45`
- [x] `wall_texx` — `srcs_bonus/render/draw_bonus.c:65`
- [x] `draw_column` — `srcs_bonus/render/draw_bonus.c:89`
- [x] `record_door` — `srcs_bonus/render/door_bonus.c:22`
- [x] `door_strip` — `srcs_bonus/render/door_bonus.c:45`
- [x] `door_texx` — `srcs_bonus/render/door_bonus.c:63`
- [x] `door_texy` — `srcs_bonus/render/door_bonus.c:85`
- [x] `draw_door_overlay` — `srcs_bonus/render/door_bonus.c:103`
- [x] `cell_color` — `srcs_bonus/render/minimap_bonus.c:20`
- [x] `fill_tile` — `srcs_bonus/render/minimap_bonus.c:43`
- [x] `draw_cells` — `srcs_bonus/render/minimap_bonus.c:66`
- [x] `draw_player` — `srcs_bonus/render/minimap_bonus.c:95`
- [x] `draw_minimap` — `srcs_bonus/render/minimap_bonus.c:125`
- [x] `free_split` — `srcs_bonus/cleanup/error_bonus.c:19`
- [x] `error_exit` — `srcs_bonus/cleanup/error_bonus.c:41`
- [x] `free_config` — `srcs_bonus/cleanup/cleanup_bonus.c:20`
- [x] `free_images` — `srcs_bonus/cleanup/cleanup_bonus.c:39`
- [x] `free_game` — `srcs_bonus/cleanup/cleanup_bonus.c:61`

- Nombre de fichiers analysés : **39**.
- Nombre de fonctions expliquées : **125**.
- Structures : **6**, avec variantes bonus.
- Fonctions/blocs créant ou recevant une ressource : **20**.
- Dépendances : libft, GNL, MiniLibX, X11, Xext, libm, libc/POSIX.
