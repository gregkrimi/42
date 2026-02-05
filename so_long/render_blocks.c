#include "so_long.h"

/*
** get_color
** ----------
** Associe un caractère de la map à une couleur (format hexadécimal MLX).
** '1' = mur (rouge)
** '0' = sol (noir)
** 'P' = joueur (bleu)
** 'C' = collectible (jaune)
** 'E' = sortie (vert)
** Retourne blanc si caractère inconnu (sécurité / debug)
*/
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

/*
** draw_tile
** ----------
** Dessine un carré (tuile) de taille TILE × TILE pixels
** à la position (tx, ty) de la grille.
** Chaque pixel est coloré avec la couleur passée en paramètre.
**
** tx, ty = coordonnées en tuiles (pas en pixels)
** color  = couleur hexadécimale MLX
*/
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

/*
** render_map
** ----------
** Parcourt toute la map 2D et affiche les images correspondantes :
** - sol pour chaque case
** - mur si '1'
** - collectible si 'C'
** - sortie si 'E'
**
** Ensuite, affiche le joueur par-dessus à sa position actuelle.
**
** Cette fonction est appelée pour "rafraîchir" l'écran complet.
*/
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

/*
** put_img
** ----------
** Affiche une image MLX dans la fenêtre.
** Convertit les coordonnées de tuiles (x, y)
** en coordonnées pixels (x * TILE, y * TILE).
**
** C'est un petit helper pour éviter de répéter mlx_put_image_to_window partout.
*/
void	put_img(t_game *g, void *img, int x, int y)
{
	mlx_put_image_to_window(g->mlx, g->win, img, x * TILE, y * TILE);
}
