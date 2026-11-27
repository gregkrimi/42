#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>

enum	error_valid
{
	valid = 0,
	error = 1
};

typedef struct s_map_info
{
	int		line_lenght;
	int		line_widht;
	char	empty;
	char	obstacle;
	char	full;
	char**	map;
} t_map;

int	ft_line_lengh(char* line, int* i, t_map* map_info)
{
	int		result = 0;
	int		digit = 0;

	 while (line[*i] >= '0' && line[*i] <= '9')
	 {
		digit = line[*i] - '0';
		if (result  > (INT_MAX - digit) / 10)
			return (error);
		result = result * 10 + digit;
		(*i)++;
	 }
	 if (result == 0)
	 	return (error);
	map_info->line_lenght = result;
	//printf("%d\n", map_info->line_lenght);
	return (valid);
}

int ft_char(char* line, int* i, t_map* map_info)
{
	if (line[*i] < ' ' || line[*i] > '~')
		return (error);
	map_info->empty = line[*i];
	(*i)++;
	if (line[*i] < ' ' || line[*i] > '~' || line[*i] == map_info->empty)
		return (error);
	map_info->obstacle = line[*i];
	(*i)++;
	if (line[*i] < ' ' || line[*i] > '~' || line[*i] == map_info->empty || line[*i] == map_info->obstacle)
		return (error);
	map_info->full = line[*i];
	(*i)++;
	if (line[*i] != '\n')
		return (error);
	//printf("%c, %c, %c\n", map_info->empty, map_info->obstacle, map_info->full);
	return (valid);
}

int	ft_first_line(char* line, t_map* map_info)
{
	int		i = 0;

	if (line[0] < '0' || line[0] > '9')
	{
		printf("map error, must be a number\n");
		return (error);
	}
	if (ft_line_lengh(line, &i, map_info) == error)
	{
		return (error);
	}
	if (ft_char(line, &i, map_info) == error)
		return (error);
	return (valid);
}

void	ft_display_map(t_map* map)
{
	int i = 0;

	while (i < map->line_lenght)
	{
		printf("%s\n", map->map[i]);
		i++;
	}
}

int ft_check_line(char* line,t_map* map_info, ssize_t lenght, int index)
{
	int	i = 0;

	if (lenght != map_info->line_widht)
		return (error);
	while (i < lenght)
	{
		if (line[i] == map_info->empty || line[i] == map_info->obstacle)
			map_info->map[index][i] = line[i];
		else
			return (error);
		i++;
	}
	return(valid);
}

void ft_free_map(t_map* map_info)
{
	int	i = 0;

	if (map_info->map != NULL)
	{

		while (i < map_info->line_lenght)
		{
			free(map_info->map[i]);
			i++;
		}
		free(map_info->map);
	}
}

int	ft_other_lines(FILE* file, t_map* map_info)
{
	char* line = NULL;
	ssize_t	lenght;
	size_t	capacity = 0;
	int		i = 0;

	map_info->map = calloc(map_info->line_lenght + 1, sizeof(char*));
	if (map_info->map == NULL)
	{
		return (error);
	}
	while(i < map_info->line_lenght)
	{
		line = NULL;
		capacity = 0;
		lenght = getline(&line, &capacity, file);
		if (lenght <= 1)
		{
			free(line);
			return (error);
		}
		if (i == 0)
		{
			lenght--;
			map_info->line_widht = lenght;
			lenght++;
		}
		lenght--;
		map_info->map[i] = calloc(map_info->line_widht + 1, sizeof(char));
		if (map_info->map[i] == NULL)
		{
			free (line);
			ft_free_map(map_info);
			return (error);
		}
		if (ft_check_line(line, map_info, lenght, i) == error)
		{
			free(line);
			ft_free_map(map_info);
			printf("map error\n");
			return (error);
		}
		free (line);
		i++;
	}
	return (valid);
}

int	ft_square(t_map* map_info, int x, int y, int size)
{
	int		i = 0;
	int		j = 0;

	if (size <= 0 || x + size > map_info->line_lenght || y + size > map_info->line_widht)
		return (error);
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			if (map_info->map[x + i][y + j] != map_info->empty)
				return (error);
			j++;
		}
		i++;
	}
	return (valid);
}

int	ft_biggest_square(t_map* map_info, int* lastx, int* lasty, int* size)
{
	int	currentx = 0;
	int	currenty = 0;

	while (currentx < map_info->line_lenght)
	{
		currenty = 0;
		while (currenty < map_info->line_widht)
		{
			if (ft_square(map_info, currentx, currenty, *size) == valid)
			{
				*lastx = currentx;
				*lasty = currenty;
				(*size)++;
				currentx = -1;
				break;
			}
			currenty++;
		}
		currentx++;
	}
	(*size)--;
	printf("x = %d, y = %d, size = %d\n", *lastx, *lasty, *size);
	return (valid);
}

int	ft_remplace(t_map* map_info, int lastx, int lasty, int size)
{
	int	i = 0;
	int	j = 0;

	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			map_info->map[lastx + i][lasty + j] = map_info->full;
			j++;
		}
		i++;
	}
	return (valid);
}

int	ft_solve(FILE*	file)
{
	char* line = NULL;
	ssize_t	lenght;
	size_t	capacity = 0;
	t_map	map_info;
	int		lastx = -1;
	int		lasty = -1;
	int		size = 1;

	lenght = getline(&line, &capacity, file);
	if (lenght < 0)
	{
		free(line);
		printf("getline error\n");
		return (error);
	}
	if (ft_first_line(line, &map_info) == error)
	{
		free(line);
		printf("map error\n");
		return(error);
	}
	if (ft_other_lines(file, &map_info) == error)
	{
		free(line);
		printf("map error\n");
		return (error);
	}
	free(line);
	if (ft_biggest_square(&map_info, &lastx, &lasty, &size) == error)
	{
		printf("error: square");
		return (error);
	}
	if (ft_remplace(&map_info, lastx, lasty, size) == error)
	{
		printf("remplace error\n");
		return (error);
	}
	ft_display_map(&map_info);
	ft_free_map(&map_info);
	return (valid);
}


int	main(int argc, char** argv)
{
	FILE*	file;

	if (argc != 2)
	{
		printf("error args\n");
		return (error);
	}
	file = fopen(argv[1], "r");
	if (file == NULL)
	{
		printf("error fopen\n");
		return (error);
	}
	ft_solve(file);
	fclose(file);
	return (valid);
}