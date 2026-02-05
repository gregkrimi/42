#include "so_long.h"

/*
** try_move
** ----------
** Tente de déplacer le joueur selon un offset (dx, dy).
**
** Étapes :
** 1. Calcule la nouvelle position (nx, ny)
** 2. Si mur ('1') → on annule le déplacement
** 3. Si collectible ('C') → on le ramasse (nb_c--)
** 4. Met à jour la position du joueur
** 5. Incrémente le compteur de moves
** 6. Redessine la map
** 7. Si on est sur la sortie ('E') ET tous les collectibles sont pris → victoire
**
** dx, dy = direction du mouvement :
** (-1,0) gauche | (1,0) droite | (0,-1) haut | (0,1) bas
*/
void	try_move(t_game *g, int dx, int dy)
{
	int	nx;
	int	ny;

	nx = g->player_x + dx;
	ny = g->player_y + dy;
	if (g->map[ny][nx]  == '1')
		return;
	if (g->map[ny][nx] == 'C')
	{
		g->nb_c -= 1;
		g->map[ny][nx] = '0';
	}
	g->player_x = nx;
	g->player_y = ny;
	g->moves += 1;
	ft_printf("Moves: %d\n", g->moves);
	render_map(g);
	if (g->map[ny][nx] ==  'E' && g->nb_c == 0)
	{
		ft_printf("YOU WIN\n");
		close_game(g);
	}
}

/*
** handle_key
** ----------
** Gère les entrées clavier.
** Associe chaque touche à une direction ou à la fermeture du jeu.
**
** ESC → quitte le jeu
** W/Z → haut
** S   → bas
** A/Q → gauche
** D   → droite
**
** Appelle try_move() avec le bon déplacement.
*/
int	handle_key(int keycode, t_game *g)
{
	if (keycode == 65307)
		close_game(g);
	if (keycode == 119 || keycode == 122) // up
		try_move(g, 0, -1);
	if (keycode == 115) // down
		try_move(g, 0, 1);
	if (keycode == 97 || keycode ==  113)
		try_move(g, -1, 0); // left
	if (keycode == 100)
		try_move(g, 1, 0); // right
	return (0);
}
