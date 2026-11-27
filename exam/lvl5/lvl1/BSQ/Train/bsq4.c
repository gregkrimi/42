#include <stdio.h>
#include <limits.h>
#include <stdlib.h>

enum valid_error
{
	valid = 0,
	error = 1
};

typedef struct s_map_info
{
	int		line_lenght;
	int		line_witdh;
	char	empty;
	char	obstacle;
	char	full;
	char**	map;

} t_map;

void	ft_init_map(t_map* map)
{
	map->line_lenght = 0;
	map->line_witdh = 0;
	map->empty = 0;
	map->obstacle = 0;
	map->full = 0;
	map->map = NULL;
}
void	ft_free_map(t_map* map_info)
{
	int	i = 0;

	if (map_info != NULL && map_info->map != NULL)
	{
		while (map_info->map[i] != NULL)
		{
			free(map_info->map[i]);
			map_info->map[i] = NULL;
			i++;
		}
		free(map_info->map);
		ft_init_map(map_info);
	}
}

int	ft_line_lenght(t_map* map_info, ssize_t lenght, char* line, ssize_t* i)
{
	
	int	digit = 0;
	int	result = 0;

	if (line == NULL)
		return (error);
	while (*i < lenght && (line[*i] >= '0' && line[*i] <= '9'))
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
	if (line[*i] != ' ')
		return (error);
	return (valid);
}

int	ft_char(t_map* map_info, ssize_t lenght, char* line, ssize_t* i)
{
	if (line == NULL)
		return (error);
	(*i)++;
	if (*i >= lenght)
		return (error);
	
	if (line[*i] < ' ' || line[*i] > '~')
		return (error);
	map_info->empty = line[*i];
	(*i)++;
	if (*i >= lenght || line[*i] != ' ')
		return (error);
	(*i)++;
	if (*i >= lenght || (line[*i] < ' ' || line[*i] > '~') ||  line[*i] == map_info->empty)
		return (error);
	map_info->obstacle = line[*i];
	(*i)++;
	if (*i >= lenght || line[*i] != ' ')
		return (error);
	(*i)++;
	if (*i >= lenght || (line[*i] < ' ' || line[*i] > '~') ||  line[*i] == map_info->empty || line[*i] == map_info->obstacle)
		return (error);
	map_info->full = line[*i];
	(*i)++;
	if (*i >= lenght || line[*i] != '\n')
		return (error);
	//printf("empty = %c obstacle = %c full = %c\n", map_info->empty, map_info->obstacle, map_info->full); //delete
	return (valid);
}

int	ft_first_line(t_map* map_info, ssize_t lenght, char* line)
{
	ssize_t	i = 0;

	if (line == NULL)
		return (error);
	if (lenght <= 0)
		return (error);
	if (line[i] < '0' || line[i] > '9')
		return (error);
	if (ft_line_lenght(map_info, lenght, line, &i) == error)
		return (error);
	if (ft_char(map_info, lenght, line, &i) == error)
		return (error);
	
	return (valid);
}

int ft_copy_line(char *line, ssize_t lenght, t_map* map_info, int index)
{
	ssize_t	j = 0;

	map_info->map[index] = calloc((size_t)map_info->line_witdh + 1, sizeof(char));
	if (map_info->map[index] == NULL)
		return(error);
	while (j < lenght)
	{
		map_info->map[index][j] = line[j];
		j++;
	}
	return (valid);
}
int	ft_check_line(char* line, ssize_t lenght, t_map* map_info, int* index)
{
	int		i = 0;

	if (line == NULL)
		return (error);
	if (lenght <= 0)
		return (error);
	if (lenght != map_info->line_witdh)
		return (error);
	while (i < lenght)
	{
		if (line[i] == map_info->empty || line[i] == map_info->obstacle)
			;
		else
			return (error);
		i++;
	}
	if (ft_copy_line(line, lenght, map_info, *index) == error)
			return (error);
	
	return (valid);
}

void	ft_print_map(t_map* map)
{
	int	i = 0;

	while (i < map->line_lenght)
	{
		puts(map->map[i]);
		i++;
	}
}

int		ft_square(t_map* map_info, int startx, int starty, int size)
{

	int	i = 0;
	int	j = 0;
	if (startx + size > map_info->line_lenght ||
		 starty + size > map_info->line_witdh)
		return (error);
	if (size <= 0)
		return (error);
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			if (map_info->map[startx + i][starty + j] != map_info->empty)
				return (error);
			j++;
		}
		i++;
	}
	return (valid);
	
}

int	ft_biggest_square(t_map* map_info, int* lastx, int* lasty, int* size)
{
	int	startx = 0;
	int	starty = 0;
	
	*lastx = -1;
	*lasty = -1;
	*size = 1;
	while (startx < map_info->line_lenght)
	{
		starty = 0;
		while (starty < map_info->line_witdh)
		{
			if (ft_square(map_info, startx, starty, *size) == valid)
			{
				*lastx = startx;
				*lasty = starty;
				(*size)++;
				startx = -1;
				break;
			}
			starty++;
		}
		startx++;
	}
	(*size)--;
	return (valid);
}

int	ft_change_map(t_map* map_info, int size, int startx, int starty)
{
	int	i = 0;
	int	j = 0;

	if (size == 0)
		return (valid);
	if (size < 0 || startx + size > map_info->line_lenght 
		|| starty + size > map_info->line_witdh)
			return (error);
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			map_info->map[startx + i][starty + j] = map_info->full;
			j++;
		}
		i++;
	}
	return (valid);
}

int	ft_read_map(FILE* file)
{
	ssize_t length;
	char*	line = NULL;
	size_t	capacity = 0;
	t_map	map_info;
	int		i = 0;
	int		size = 0;
	int		lastx = 0;
	int 	lasty = 0;

	ft_init_map(&map_info);
	length = getline(&line, &capacity, file);
	if (length <= 0)
	{
		free(line);
		return (error);
	}
	if (ft_first_line(&map_info, length, line) == error)
	{
		free(line);
		return (error);
	}

	//printf("%s", line); // delete
	free(line);
	line = NULL;
	capacity = 0;
	map_info.map = calloc((size_t)map_info.line_lenght + 1, sizeof(char*));
	if (map_info.map == NULL)
	{
		free(line);
		return (error);
	}
	while ((length = getline(&line, &capacity,file)) != -1)
	{
		if (i >= map_info.line_lenght)
		{
			free(line);
			ft_free_map(&map_info);
			line = NULL;
			return (error);
		}
		if (length <= 1 || line[length - 1] != '\n')
		{
			free(line);
			ft_free_map(&map_info);
			line = NULL;
			return (error);
		}
		if (i == 0)
		{
			length--;
			map_info.line_witdh = length;
			
		}
		if (i > 0)
			length--;
		if (ft_check_line(line, length, &map_info, &i) == error)
		{
			free(line);
			ft_free_map(&map_info);
			return (error);
		}
		i++;
	}
	if (i != map_info.line_lenght)
	{
		free(line);
		ft_free_map(&map_info);
		return (error);
	}
	free (line);
	if (ft_biggest_square(&map_info, &lastx, &lasty, &size) == error)
		return (error);
	if (ft_change_map(&map_info, size, lastx, lasty) == error)
		return (error);
	ft_print_map(&map_info);
	ft_free_map(&map_info);
	return (valid);
}

int main(int argc, char** argv)
{
	(void)	argc;
	FILE*	file;
	int		i = 1;

	while (i < argc)
	{
		file = fopen(argv[i], "r");
		if (file == NULL)
		{
			fprintf(stderr, "map error\n");
			continue;
		}
		if (ft_read_map(file) == error)
		{
			fprintf(stderr, "map error\n");
			fclose(file);
			return (error);
		}
		if (argc > 2)
		{
			printf("\n");
		}
		i++;
	}
	return (valid);
}