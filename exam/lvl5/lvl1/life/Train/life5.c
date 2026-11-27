#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

enum valid_error
{
	valid = 0,
	error = 1,
	down = 0,
	up = 1,
	dead = 0,
	alive = 1
};

typedef struct s_map_info
{
	int		line_lenght;
	int		line_witdh;
	int		iterations;
	char**	lines;
}t_map;

void	ft_free(t_map* map_info)
{
	int	i = 0;

	while (i < map_info->line_lenght)
	{
		free(map_info->lines[i]);
		i++;
	}
	free (map_info->lines);
}

int	ft_create_board(t_map* map_info)
{
	int	i = 0;

	map_info->lines = calloc(map_info->line_lenght, sizeof(char*));
	if (map_info->lines == NULL)
	{
		printf("error calloc\n");
		return (error);
	}
	while (i < map_info->line_lenght)
	{
		map_info->lines[i] = calloc(map_info->line_witdh, sizeof(char));
		if (map_info->lines[i] == NULL)
		{
			printf("error: calloc line[i]\n");
			return (error);
		}
		i++;
	}
	return (valid);
}

void	ft_display_map(t_map* map_info)
{
	int	i = 0;
	int	j = 0;

	while (i < map_info->line_lenght)
	{
		j = 0;
		while (j < map_info->line_witdh)
		{
			if (map_info->lines[i][j] == 0)
				putchar(' ');
			else if (map_info->lines[i][j] == 'O')
				putchar('O');
			j++;
		}
		putchar('\n');
		i++;
	}
}

int	ft_initial(t_map* map_info, int x, int y, int pen)
{
	if (x >= 0 && x < map_info->line_lenght && y >= 0 && y < map_info->line_witdh && pen == down)
		map_info->lines[x][y] = 'O';
	return (valid);
}

int	ft_move_pen(t_map* map_info)
{
	ssize_t		lenght;
	char		c;
	int			pen = up;
	int			x = 0;
	int			y = 0;

	while ((lenght = read(0, &c, 1)) > 0)
	{
		if (c == 's')
			x++;
		else if (c == 'w')
			x--;
		else if (c == 'a')
			y--;
		else if (c == 'd')
			y++;
		else if (c == 'x')
			pen = !pen;
		else
			continue;
		if (ft_initial(map_info, x, y, pen) == error)
			return (error);
	}
	if (lenght == -1)
		return (error);
	return (valid);
}

void	ft_each_cell(t_map* map_info, int x, int y, t_map* tmp)
{
	int	cell_alive = 0;

	//if (x + 1 >= map_info->line_lenght || x - 1 < 0 || y + 1 >= map_info->line_witdh || y - 1 < 0)
	//	return (error);

	if (x - 1 >= 0 && tmp->lines[x - 1][y] == 'O')
		cell_alive++;
	if (x - 1 >= 0 && y - 1 >= 0 && tmp->lines[x - 1][y - 1] == 'O')
		cell_alive++;
	if (x - 1 >= 0 && y + 1 < map_info->line_witdh && tmp->lines[x - 1][y + 1] == 'O')
		cell_alive++;
	if (y - 1 >= 0 && tmp->lines[x][y - 1] == 'O')
		cell_alive++;
	if (y + 1 < map_info->line_witdh && tmp->lines[x][y + 1] == 'O')
		cell_alive++;
	if (x + 1 < map_info->line_lenght && tmp->lines[x + 1][y] == 'O')
		cell_alive++;
	if (x + 1 < map_info->line_lenght && y - 1 >= 0 && tmp->lines[x + 1][y - 1] == 'O')
		cell_alive++;
	if (x + 1 < map_info->line_lenght && y + 1 < map_info->line_witdh && tmp->lines[x + 1][y + 1] == 'O')
		cell_alive++;
	if (tmp->lines[x][y] == 'O' && (cell_alive < 2 || cell_alive > 3))
		map_info->lines[x][y] = 0;
	if (tmp->lines[x][y] == 0 && (cell_alive == 3))
		map_info->lines[x][y] = 'O';
	return;
	
}

void	ft_copy_board(t_map* map_info, t_map* tmp)
{
	int i = 0;
	int j = 0;

	while (i < map_info->line_lenght)
	{
		j = 0;
		while (j < map_info->line_witdh)
		{
			tmp->lines[i][j] = map_info->lines[i][j];
			j++;
		}
		i++;
	}
}

int	ft_calcul(t_map* map_info)
{
	int		i = 0;
	int		x = 0;
	int		y = 0;
	t_map	tmp;

	tmp.line_lenght = map_info->line_lenght;
	tmp.line_witdh = map_info->line_witdh;
	while (i < map_info->iterations)
	{
		if (ft_create_board(&tmp) == error)
			return (error);
		ft_copy_board(map_info, &tmp);
		x = 0;
		while (x < map_info->line_lenght)
		{
			y = 0;
			while (y < map_info->line_witdh)
			{
				ft_each_cell(map_info, x, y, &tmp);
				y++;
			}
			x++;
		}
		ft_free(&tmp);
		i++;
	}
	return (valid);
}

int	ft_solve(t_map* map_info)
{
	if (ft_create_board(map_info) == error)
	{
		ft_free(map_info);
		return (error);
	}
	if (ft_move_pen(map_info) == error)
	{
		ft_free(map_info);
		return (error);
	}
	if (ft_calcul(map_info) == error)
	{
		ft_free(map_info);
		return (error);
	}
	ft_display_map(map_info);
	ft_free(map_info);

	return (valid);
}

int	main(int argc, char** argv)
{
	t_map	map_info;

	if (argc != 4)
	{
		printf("error: bas arguments\n");
		return (error);
	}
	map_info.line_lenght = atoi(argv[1]);
	if (map_info.line_lenght < 0)
	{
		printf("error atoi\n");
		return(error);
	}
	map_info.line_witdh = atoi(argv[2]);
	if (map_info.line_witdh < 0)
	{
		printf("error atoi\n");
		return(error);
	}
	map_info.iterations = atoi(argv[3]);
	if (map_info.iterations < 0)
	{
		printf("error atoi iterations\n");
		return (error);
	}
	if (ft_solve(&map_info) == error)
		return (error);
	return (valid);
}