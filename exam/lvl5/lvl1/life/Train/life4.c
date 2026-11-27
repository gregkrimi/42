#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

enum	valid_error
{
	valid = 0,
	error = 1,
	dead = 0,
	alive = 1,
	down = 0,
	up = 1
};

typedef struct s_map_info
{
	int	height;
	int width;
	int	iterations;
	int** map;

} t_map_info;

void	ft_display_map(t_map_info* map_info)
{
	int i = 0;
	int	j = 0;

	while (i < map_info->height)
	{
		j = 0;
		while (j < map_info ->width)
		{
			if (map_info->map[i][j] == dead)
				putchar(' ');
			else if (map_info->map[i][j] == alive)
				putchar('O');
			j++;
		}
		putchar('\n');
		i++;
	}
}

void	ft_free_map(t_map_info* map_info)
{
	int i = 0;

	while (i < map_info->height)
	{
		free(map_info->map[i]);
		i++;
	}
	free (map_info->map);
}

int	ft_complete_info(int argc,char** argv, t_map_info* map_info)
{
	(void)	argc;

	map_info->height = atoi(argv[1]);
	if (map_info->height <= 0)
		return (error);
	map_info->width = atoi(argv[2]);
	if (map_info->width <= 0)
		return (error);
	map_info->iterations = atoi(argv[3]);
	if (map_info->iterations < 0)
		return (error);
	return (valid);
}

int	ft_create_map(t_map_info* map_info)
{
	int i = 0;

	map_info->map = calloc(map_info->height, sizeof *map_info->map);
	if (map_info->map == NULL)
		return (error);
	while (i < map_info->height)
	{
		map_info->map[i] = calloc(map_info->width, sizeof *map_info->map[i]);
		if (map_info->map[i] == NULL)
		{
			ft_free_map(map_info);
			return (error);
		}
		i++; 
	}
	return (valid);
}

int ft_read(t_map_info* map_info)
{
	ssize_t lenght;
	char c;
	int x = 0;
	int y = 0;
	int pen = up;

	while ((lenght = read(0, &c, 1)) > 0)
	{
		if (c == 'x')
			pen = !pen;
		else if (c == 's')
			x++;
		else if (c == 'z')
			x--;
		else if (c =='q')
			y--;
		else if (c == 'd')
			y++;
		if (pen == down && (x >= 0 && x < map_info->height) && (y >= 0 && y < map_info->width))
			map_info->map[x][y] = alive;
	}
	if (lenght == -1)
		return (error);
	return (valid);
} 
int	ft_copy_tab(t_map_info* map_info, t_map_info* tmp)
{
	int i = 0;
	int	j = 0;

	while (i < map_info->height)
	{
		j = 0;
		while (j < map_info->width)
		{
			tmp->map[i][j] = map_info->map[i][j];
			j++;
		}
		i++;
	}
	return (valid);
}

int	ft_calcul(t_map_info* map_info)
{
	int	i = 0;
	int j = 0;
	int interation = 0;
	t_map_info	tmp;
	int	countalive = 0;
	
	tmp.height = map_info->height;
	tmp.width = map_info->width;
	tmp.iterations = map_info->iterations;
	while (interation < map_info->iterations)
	{
		i = 0;
		if (ft_create_map(&tmp) == error)
			return (error);
		if (ft_copy_tab(map_info, &tmp) == error)
			return (error);
		while (i < map_info->height)
		{
			j = 0;
			while (j < map_info->width)
			{
				countalive = 0;
				if (i + 1 < map_info->height && tmp.map[i + 1][j] == alive)
					countalive++;
				if (i - 1 >= 0 && tmp.map[i - 1][j] == alive)
					countalive++;
				if (j + 1 < map_info->width && tmp.map[i][j + 1] == alive)
					countalive++;
				if (j - 1 >= 0 && tmp.map[i][j - 1] == alive)
					countalive++;
				if (i + 1 < map_info->height && j + 1 < map_info->width &&  tmp.map[i + 1][j + 1] == alive)
					countalive++;
				if (i - 1 >= 0 && j + 1 < map_info->width &&  tmp.map[i - 1][j + 1] == alive)
					countalive++;
				if (i + 1 < map_info->height && j - 1 >= 0 &&  tmp.map[i + 1][j - 1] == alive)
					countalive++;
				if (i - 1 >= 0 && j - 1 >= 0 &&  tmp.map[i - 1][j - 1] == alive)
					countalive++;
				if (tmp.map[i][j] == alive && (countalive < 2 || countalive > 3))
					map_info->map[i][j] = dead;
				if (tmp.map[i][j] == dead && countalive == 3)
					map_info->map[i][j] = alive;
				j++;

			}
			i++;
		}
		ft_free_map(&tmp);
		interation++;
	}
	return (valid);
}


int	ft_solve(int argc,char** argv)
{
	t_map_info	map_info;

	if (ft_complete_info(argc, argv, &map_info) == error)
		return (error);
	if (ft_create_map(&map_info) == error)
		return (error);
	if (ft_read(&map_info) == error)
		return (error);
	if (ft_calcul(&map_info) == error)
		return (error);
	ft_display_map(&map_info);
	ft_free_map(&map_info);
	return (valid);
}
int main(int argc, char **argv)
{
	if (argc != 4)
		return (error);
	if (ft_solve(argc, argv) == error)
		return (error);
	return (valid);
}
