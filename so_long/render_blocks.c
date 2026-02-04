#include "so_long.h"

int	get_color(char c)
{
	if (c == '1')
        return (0x00FF0000); /* rouge */
    if (c == '0')
        return (0x00000000); /* noir */
    if (c == 'P')
        return (0x000000FF); /* bleu */
    if (c == 'C')
        return (0x00FFFF00); /* jaune */
    if (c == 'E')
        return (0x0000FF00); /* vert */
    return (0x00FFFFFF);     /* blanc si bug */
}

void	draw_tile(t_game *g, int tx, int ty, int color)
{
	int x;
	int	y;

	y = 0;
	while (y < TILE)
	{
		x = 0;
		while (x < TILE)
		{
			mlx_pixel_put(g->mlx, g->win, tx * TILE + x, ty * TILE + y, color);
			x++;
		}
		y++;
	}
}

void	render_map(t_game *g)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->height)
	{
		j = 0;
		while (j < g->width)
		{
			put_img(g, g->img_floor, j, i);
			if (g->map[i][j] == '1')
				put_img(g, g->img_wall, j, i);
			else if (g->map[i][j] == 'C')
				put_img(g, g->img_collect, j, i);
			else if (g->map[i][j] == 'E')
				put_img(g, g->img_exit, j, i);
			j++;
		}
		i++;
	}
	put_img(g, g->img_player, g->player_x, g->player_y);
}
void	put_img(t_game *g, void *img, int x, int y)
{
	mlx_put_image_to_window(g->mlx, g->win, img, x * TILE, y * TILE);
}

