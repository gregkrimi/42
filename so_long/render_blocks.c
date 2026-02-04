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
	int	color;

	
}