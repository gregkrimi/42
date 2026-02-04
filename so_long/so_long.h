#ifndef SO_LONG_H
#	define SO_LONG_H

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

#include "ft_printf/ft_printf.h"
#include "getnextline/get_next_line.h"
#include "minilibx-linux/mlx.h"

#	define TILE 32
typedef struct s_game
{
	char	**map;
	int		width;
	int		height;

	int		player_x;
	int		player_y;

	int		nb_p;
	int		nb_e;
	int		nb_c;

	void	*mlx;
	void	*win;

	int		moves;

	void	*img_wall;
	void	*img_floor;
	void	*img_player;
	void	*img_collect;
	void	*img_exit;
	int		img_w;
	int		img_h;
}	t_game;

void	render_map(t_game *g);
void	remove_newline(char *s);
void	print_map_file(char *path);
int	load_map(t_game *g, char *path);
char	**push_line(char **map, char *line, int count);
void	print_map(t_game *g);
void	free_map(t_game *g);
int check_rectangle(t_game *g);
int check_walls(t_game *g);
int check_elements(t_game *g);
int	check_path(t_game *g);
void	flood(char **cpy, int w, int h, int x, int y);
char	**copy_map(t_game *g);
void	free_copy(char **cpy, int h);
void	print_map_copy(char **map, int h);

int	start_mlx(t_game *g);
int	handle_key(int keycode, t_game *g);
int	close_game(t_game *g);
void	load_img(t_game *g);
void	put_img(t_game *g, void *img, int x, int y);
int	check_counts(t_game *g);
int	scan_map(t_game *g);
int	update_counts(t_game *g, int i, int j);
int	check_targets_reachable(t_game *g, char **cpy);
#endif