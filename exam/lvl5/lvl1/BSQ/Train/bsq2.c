#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <limits.h>

typedef struct s_map
{
	int		line_count;
	int		width;
	char	empty;
	char	obstacle;
	char	full;
	char**	lines;
} t_map;

enum valid_error
{
	valid = 0,
	error = 1
};


static	void	ft_init_map(t_map* map)
{
	map->line_count = 0;
	map->width = 0;
	map->empty = 0;
	map->obstacle = 0;
	map->full = 0;
	map->lines = NULL;
}

static	void	ft_free_map(t_map* map)
{
	int	i = 0;
	if (map->lines != NULL)
	{
		while (i < map->line_count)
		{
			free(map->lines[i]);
			map->lines[i] = NULL;
			i++;
		}
		free(map->lines);
	}
	ft_init_map(map);
}

static	int	ft_is_a_number(char	*line, int* i, t_map* map)
{
	*i = 0;
	int	result = 0;
	int	value;

	if (line[*i] < '0' || line[*i] > '9')
		return (error);
	while (line[*i] >= '0' && line[*i] <= '9')
	{
		value = line[*i] - '0';
		if (result > (INT_MAX - value) / 10)
			return (error);
		result = result * 10 + value;
		(*i)++;
	}
	if (result == 0)
		return (error);
	map->line_count = result;
	if (line[*i] != ' ')
		return (error);
	(*i)++;
	return (valid);
}


static	int	ft_is_printable(char* line, int* i, t_map* map)
{
	if (line[*i] < ' ' || line[*i] > '~')
		return (error);
	map->empty = line[*i];
	(*i)++;
	if (line[*i] != ' ')
		return (error);
	(*i)++;
	if ((line[*i] < ' ' || line[*i] > '~') || line[*i] == map->empty)
		return (error);
	map->obstacle = line[*i];
	(*i)++;
	if (line[*i] != ' ')
		return (error);
	(*i)++;
	if ((line[*i] < ' ' || line[*i] > '~') || line[*i] == map->empty || line[*i] == map->obstacle)
		return (error);
	map->full = line[*i];
	(*i)++;
	if (line[*i] != '\n')
		return (error);
	return (valid);
}

static	int	ft_is_right_char(char* line, t_map* map, size_t lenght)
{
	size_t		i = 0;
	if (line != NULL)
	{
		while (i < lenght)
		{
			if (!(line[i] == map->empty || line[i] == map->obstacle || line[i] == '\n'))
				return (error);
			i++;
		}
		return (valid); 
	}
	return (error);
}

static	int	ft_square(t_map* map, int startx, int starty, int size)
{
	int	i =0;
	int	j =0;

	if (startx + size > map->line_count || starty + size > map->width)
		return (error);
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			if (map->lines[startx + i][starty + j] != map->empty)
				return (error);
			j++;
		}
		i++;
	}
	return (valid);
}
static	int ft_bigest_square(t_map* map, int* size, int* lastx, int* lasty)
{
	int		currentx = 0;
	int		currenty = 0;
	
	*size = 1;
	*lastx = -1;
	*lasty= -1;
	while (currentx < map->line_count)
	{
		currenty = 0;
		while (currenty < map->width)
		{

			if (ft_square(map, currentx, currenty, *size) == valid)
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
	return (valid);
}

static void ft_remplace(t_map* map, int lastx, int lasty, int size)
{
	int	i = 0;
	int	j = 0;

	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			map->lines[lastx + i][lasty + j] = map->full;
			j++;
		}
		i++;
	}
}

static	void ft_display(t_map* map)
{
	int	i =0;

	while (i < map->line_count)
	{
		fputs(map->lines[i], stdout);
		i++;
	}
}

static	int	ft_solve(FILE* stream)
{
	char*		line = NULL;
	size_t		capacity = 0;
	t_map		map;
	ssize_t		length;
	int			i = 0;
	int			size = 1;
	int			lastx = -1;
	int			lasty = -1;

	ft_init_map(&map);
	ft_free_map(&map);
	length = getline(&line, &capacity, stream);
	if (length == -1)
	{
		free (line);
		fputs("map error\n", stderr);
		return (error);
	}
	if (ft_is_a_number(line, &i, &map) == error)
	{
		free(line);
		fputs("map error\n", stderr);
		return (error);
	}
	if (ft_is_printable(line, &i, &map) == error)
	{
		free (line);
		fputs("map error\n", stderr);
		return (error);
	}
	free(line);
	line = NULL;
	capacity = 0;
	i = 0;
	map.lines = calloc(map.line_count, sizeof(char*));
	if (map.lines == NULL)
	{
		fputs("map error\n", stderr);
    	return (error);
	}
	while (i < map.line_count)
	{
		
		length = getline(&line, &capacity, stream);
		if (length <= 1)
		{
			free(line);
			ft_free_map(&map);
			fputs("map error\n", stderr);
			return (error);
		}
		if (i == 0)
			map.width = length - 1;
		if (i > 0 && length - 1 != map.width)
		{
			free (line);
			ft_free_map(&map);
			fputs("map error\n", stderr);
			return (error);
		}
		if (ft_is_right_char(line, &map, length) == error)
		{
			free (line);
			ft_free_map(&map);
			fputs("map error\n", stderr);
			return (error);
		}
		if (line[length - 1] != '\n')
		{
			free (line);
			ft_free_map(&map);
			fputs("map error\n", stderr);
			return (error);
		}
		map.lines[i] = line;
		line = NULL;
		capacity = 0;
		i++;
	}
	line = NULL;
	length = getline(&line, &capacity, stream);
	if (length != -1)
	{
			free (line);
			ft_free_map(&map);
			fputs("map error\n", stderr);
			return (error);
	}
	free (line);
	line = NULL;
	if (ft_bigest_square(&map, &size, &lastx, &lasty) == error)
	{
			ft_free_map(&map);
			fputs("map error\n", stderr);
			return (error);
	}
	ft_remplace(&map, lastx, lasty, size);
	ft_display(&map);
	ft_free_map(&map);
	return (valid);
}

int	main(int argc, char** argv)
{
	FILE*	stream;
	int		i = 1;

	if (argc <= 1)
	{
		ft_solve(stdin);
	}
	while (i < argc)
	{
		stream = fopen(argv[i], "r");
		if (stream == NULL)
			fputs("map error\n", stderr);
		else 
		{
			ft_solve(stream);
			fclose(stream);
		}
		if (argc > 2)
			fputs("\n", stdout);
		i++;
	}
	return (valid);
}