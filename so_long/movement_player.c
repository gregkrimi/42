#include "so_long.h"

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