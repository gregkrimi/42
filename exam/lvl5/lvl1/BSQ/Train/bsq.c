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

typedef	struct s_square
{
	int		bottom_row;
	int		right_column;
	int		size;
}t_square;

int	ft_read(FILE* stream, t_map* map);
void	ft_init_map(t_map* map)
{
	if (map != NULL)
	{
		map->line_count = 0;
		map->width = 0;
		map->empty = 0;
		map->obstacle = 0;
		map->full = 0;
		map->lines = NULL;
	}
}

void	ft_free_map(t_map* map)
{
	int		row;

	row = 0;
	if (map->lines != 0)
	{
		while (row < map->line_count)
		{
			free(map->lines[row]);
			row++;
		}
		free(map->lines);
	}
	ft_init_map(map);
}


enum	error_valid
{
	valid = 0,
	error = 1
};

static	int	ft_is_printable_char(char *line, ssize_t length, int* index)
{
	if (line != NULL && index != NULL)
	{
		if (*index < length && (line[*index] >= 32 && line[*index] <= 126))
		{
			return (valid);
		}
	}
	fputs("error: not a printable character\n", stderr);
	return (error);
}

static	int	ft_is_spaces(char *line, ssize_t length, int* index)
{
	if (line != NULL && index != NULL)
	{
		if (*index >= length || line[*index] != ' ')
		{
			fputs("char is not a space\n", stderr);
			return (error);
		}
		while (*index < length && line[*index] == ' ') 
		{
			(*index)++;
		}
		if (*index >= length)
		return (error);
		fprintf(stdout, "character at index %d is %c\n", *index, line[*index]); // debugging
		return (valid);
	}
	return (error);
}


static	int	ft_parse_line_count(char* line, ssize_t length, int* index, int* value)
{
	int	number;
	int	digit;

	*index = 0;
	number = 0;
	if (*index >= length || line[*index] < '0' || line[*index] > '9')
		return (error);
	while (*index < length && line[*index] >= '0' && line[*index] <= '9')
	{

		digit = line[*index] - '0';
		if (number > (INT_MAX - digit) / 10)
		{
			fputs("number is too big\n", stderr);
			return (error);
		}
		number = number * 10 + digit;
		(*index)++;
	}
	if (number <= 0)
		return (error);
	*value = number;
	fprintf(stdout, "number = %d\n", *value); // debuging
	return (valid);
}


static	int	line_is_the_same_size(char *line, t_map* map, ssize_t length)
{
	if (line == NULL)
		return (error);
	if (length - 1 != map->width)
	{
		fputs("line is not the same size\n", stderr);
		free (line);
		line = NULL;
		return (error);
	}
	return (valid);
}
static	int	is_line_terminated_by_bck_slsh_n(char* line, ssize_t length)
{
	if (line == NULL)
		return (error);
	if (line[length - 1] != '\n')
	{
		fprintf(stderr, "line[length] = %c\n", line[length]);
		fputs("line is not terminated by \\n\n", stderr);
		free (line);
		line = NULL;
		return (error);
	}
	return (valid);
}

static	int	is_line_has_the_rigth_char(char* line, ssize_t length, t_map* map)
{
	ssize_t		i = 0;

	if (line == NULL)
		return (error);
	while (i < length - 1)
	{
		if (!(line[i] == map->empty || line[i] == map->obstacle))
		{
			fputs("line must have the right chars\n", stderr);
			free (line);
			line = NULL;
			return (error);
		}
		i++;
	}
	return (valid);
}

static	int	fill_lines(char* line, t_map* map, size_t* capacity, FILE* stream)
{
	int		i = 0;
	ssize_t	length;

	while (i < map->line_count)
	{
		
		length = getline(&line, capacity, stream);
		if (length <= 1)
		{
			fputs("line must have at least 2 chars", stderr);
			free (line);
			ft_free_map(map);
			line = NULL;
			return (error);
		}
		if (i == 0)
		{
			map->width = length - 1;	
		}
		if (is_line_has_the_rigth_char(line, length, map) == error)
			return (error);
		if (is_line_terminated_by_bck_slsh_n(line, length) == error)
			return (error);
		if (line_is_the_same_size(line, map, length) == error)
			return (error);
		map->lines[i] = line;
		fputs(map->lines[i], stdout);
		line = NULL;
		*capacity = 0;
		i++;
	}
	free (line);
	line = NULL;
	*capacity = 0;
	return (valid);
}

static	int	ft_is_square(t_map* map, int size, int	startx, int	starty)
{
	int	i;
	int	j;

	i = 0;
	if (startx + size > map->line_count || starty + size > map->width)
		return (error);
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			if (map->lines[startx + i][starty + j] != map->empty)
			{
				fputs("not a square\n", stderr);
				return (error);
			}
			j++;
		}
		i++;
	}
	fputs("square found\n", stdout);
	return (valid);
}

static	int ft_find_the_biggest_square(t_map* map, int* size, int* lastx, int* lasty)
{
	int	currentx = 0;
	int	currenty = 0;

	if (*size <= 0)
		return (error);
	while (currentx < map->line_count)
	{
		currenty = 0;
		while (currenty <  map->width)
		{
			if (ft_is_square(map, *size, currentx, currenty) == valid)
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

static	void	ft_display_square(t_map* map, int size, int lastx, int lasty)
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
	i = 0;
	while (i < map->line_count)
	{
		fputs(map->lines[i], stdout);
		i++;
	}
}


static	int	ft_read_map(FILE* stream, t_map* map)
{
	char*	line = NULL;
	size_t	capacity = 0;
	ssize_t	length;
	int		index;


	length = getline(&line, &capacity, stream);
	if (length == -1)
	{
		fputs("getline error\n", stderr);
		free(line);
		return (error);
	}
	fputs(line, stdout);
	fprintf(stdout, "longueur = %zd\n", length); // debugging
	fputs("<--- fin temporaire\n", stdout); // debugging
	if (ft_parse_line_count(line, length, &index, &map->line_count) == error)
	{
		free (line);
		return (error);
	}
	if (ft_is_spaces(line, length, &index) == error)
	{
		free (line);
		return (error);
	}
	if (ft_is_printable_char(line, length, &index) == error)
	{
		free (line);
		return (error);
	}
	map->empty = line[index];
	fprintf(stdout, "map empty = %c\n", map->empty); //debugging
	index++;
	if (ft_is_spaces(line, length, &index) == error)
	{
		free (line);
		return (error);
	}
	if (ft_is_printable_char(line, length, &index) == error)
	{
		free (line);
		return (error);
	}
	if (map->empty == line[index])
	{
		free (line);
		fputs("error: duplicate char input", stderr); // debug
		return (error);
	}
	map->obstacle = line[index];
	index++;
	if (ft_is_spaces(line, length, &index) == error)
	{
		free (line);
		return (error);
	}
	if (ft_is_printable_char(line, length, &index) == error)
	{
		free (line);
		return (error);
	}
	if (map->empty == line[index] || map->obstacle == line[index])
	{
		free (line);
		fputs("error: duplicate char input", stderr); // debug
		return (error);
	}
	map->full = line[index];
	index++;
	if (index >= length || line[index] != '\n')
	{
		free (line);
		fputs("end of 1st line is not \\n", stdout); // debug
		return (error);
	}
	fprintf(stdout, "empty = %c\nobstacle = %c\nfull = %c\n", map->empty, map->obstacle, map->full); // debugiing

	//firstline
	//-------------------------------
	//others line
	free (line);
	line = NULL;
	capacity = 0;
	map->lines = calloc(map->line_count, sizeof(char*));
	if (map->lines == NULL)
	{
		return (error);
	}
	if (fill_lines(line, map, &capacity, stream) == error)
	{
		ft_free_map(map);
		return (error);

	}
	length = getline(&line, &capacity, stream);
	if (length != -1)
	{
		fputs("too much lines", stderr);
		free (line);
		line = NULL;
		ft_free_map(map);
		return (error);
	}
	free (line);
	line = NULL;
	return (valid);

}

static void ft_solve_stream(FILE *stream)
{
    t_map map;
	int	size = 1;
	int	lastx = -1;
	int	lasty = -1;

    (void)stream;
    ft_init_map(&map);
	if (ft_read_map(stream, &map) == error)
	{

		ft_free_map(&map);
		return;
	}
	if (ft_find_the_biggest_square(&map, &size, &lastx, &lasty) == error)
	{
		ft_free_map(&map);
	}
	fprintf(stdout, "the biggest square\nx: %d\ny: %d\nsize: %d\n", lastx, lasty, size);
	ft_display_square(&map, size, lastx, lasty);
	ft_free_map(&map);
	return;
}


int	main(int argc, char **argv)
{

	FILE*		stream;
	int			i = 1;

	if (argc == 1)
	{
		ft_solve_stream(stdin);
		return (valid);

	}
	while (i < argc)
	{
		stream = fopen(argv[i], "r");
		if (stream != NULL)
		{
			ft_solve_stream(stream);
			fclose(stream);
		}
		else
			fputs("fopen error\n", stderr);
		i++;
	}
	return (valid);
}
