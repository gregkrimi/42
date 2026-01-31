#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	g;

	g.map = NULL;
	g.width = 0;
	g.height = 0;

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
	print_map(&g);
	free_map(&g);
	return (0);
}