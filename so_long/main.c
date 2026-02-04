#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	g;

	g.map = NULL;
	g.width = 0;
	g.height = 0;
	g.player_x = 0;
	g.player_y = 0;
	g.nb_c = 0;
	g.nb_e = 0;
	g.nb_p = 0;
	g.mlx = NULL;
	g.win = NULL;
	g.moves = 0;
	g.img_wall = NULL;
	g.img_floor = NULL;
	g.img_player = NULL;
	g.img_collect = NULL;
	g.img_exit = NULL;


	if (argc != 2)
	{
		ft_putstr_fd("Usage: ./so_long <map.ber>\n", 2);
		return (1);
	}
	if (load_map(&g, argv[1]) != 0)
		return (1);
	if (check_rectangle(&g) != 0)
	{
		free_map(&g);
		return (1);
	}
	if (check_walls(&g) != 0)
	{
		ft_printf("Error\nMap is not closed by walls\n");
		free_map(&g);
		return (1);
	}
	if (scan_map(&g) != 0)
	{
		ft_printf("Error\nInvalid elements (need 1P, 1E, >=1C only 01PEC)\n");
		free_map(&g);
		return (1);
	}
	if (check_counts(&g) != 0)
		return(free_map(&g), 1);
	if (check_path(&g) != 0)
	{
		ft_printf("Error\nNo valid path (C/E unreachable)\n");
		free_map(&g);
		return (1);
	}
	g.map[g.player_y][g.player_x] = '0'; // on retire le p de la map apres check de la map
	if (start_mlx(&g) != 0)
	{
		ft_printf("Error\nMLX init failed\n");
		free_map(&g);
		return(1);
	}
	//print_map(&g); // a delete affichage
	free_map(&g);
	return (0);
}