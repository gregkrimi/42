#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

enum	error_valid
{
	valid = 0,
	error = 1
};


int	ft_error()
{
	fputs("map error\n", stderr);
	return (error);
}
int ft_get_number_of_lines( char* line, int* number_of_lines, int* i);
int	ft_get_char(char* line, char* empty, char* obstacle, char* full, int* i);
void	ft_free_map(char** lines, int size_line);
void	ft_display_map(char** lines, int size_line);


void	ft_display_map(char** lines, int size_line)
{
	int	i = 0;
	int	j = 0;

	if (lines != NULL)
	{
		while (i < size_line)
		{
			j = 0;
			while
			i++;
		}
	}
}

void	ft_free_map(char** lines, int line_size)
{
	int	i = 0;
	if (lines != NULL)
	{
		while (i < line_size)
		{
			free(lines[i]);
			lines[i] = NULL;
			i++;
		}
		free(lines);
		lines = NULL;
	}
}


int ft_get_number_of_lines( char* line, int* number_of_lines, int* i)
{
	int	result = 0;
	int	digit;

	if (line == NULL)
		return (error);
	if (line[*i] < '0' || line[*i] > '9')
		return (error);
	while (line[*i] >= '0' && line[*i] <= '9')
	{
		digit = line[*i] - '0';
		if ((result / 10) - digit > INT_MAX)
			return (error);
		result = result * 10 + digit;
		(*i)++;
	}
	if (result == 0)
		return (error);
	*number_of_lines = result;
	return (valid);
}
int	ft_get_char(char* line, char* empty, char* obstacle, char* full, int* i)
{
	if (line == NULL || line[*i] != ' ')
		return (error);
	(*i)++;
	if (line[*i] != 0 && (line[*i] >= ' ' && line[*i] <= '~'))
		*empty = line[*i];
	else
		return (error);
	(*i)++;
	if (line[*i] == 0 || line[*i] != ' ')
		return (error);
	(*i)++;
	if (line[*i] != 0 && (line[*i] >= ' ' && line[*i] <= '~') && line[*i] != *empty)
		*obstacle = line[*i];
	else
		return (error);
	(*i)++;
	if (line[*i] == 0 || line[*i] != ' ')
		return (error);
	(*i)++;
	if (line[*i] != 0 && (line[*i] >= ' ' && line[*i] <= '~') && line[*i] != *empty && line[*i] != *obstacle)
		*full = line[*i];
	else
		return (error);
	(*i)++;
	if (line[*i] == 0 || line[*i] != '\n')
		return (error);
	return (valid);
}
int	ft_solve(FILE* stream)
{
	char*		line = NULL;
	size_t		capacity = 0;
	ssize_t		length;
	int			number_of_lines;	
	int			i = 0;
	char		empty;
	char		obstacle;
	char		full;
	char		**lines;
	int			line_size;


	length = getline(&line, &capacity, stream);
	if (length == -1)
	{
		free(line);
		return (ft_error());
	}
	fputs(line, stdout); // delete
	if (ft_get_number_of_lines(line, &number_of_lines, &i) == error)
	{
		free (line);
		return (ft_error());
	}
	if (ft_get_char(line, &empty, &obstacle, &full, &i) == error)
	{
		free(line);
		return(ft_error());
	}
	free(line);
	line = NULL;
	capacity = 0;
	i = 0;
	fputs("OK\n", stdout); // delete
	lines = calloc(number_of_lines, sizeof(char*));
	if (lines == NULL)
		return (ft_error());
	while (i < number_of_lines)
	{
		length = getline(&line, &capacity, stream);
		length--;
		if (i == 0)
			line_size = length;
		if (line_size != length)
		{
			free(line);
			ft_free_map(lines, line_size);
			return (error);
		}
		lines[i] = calloc(line_size, sizeof(char));
		if (lines[i] == NULL)
		{
			free(line);
			ft_free_map(lines, line_size);
			return(error);
		}
		lines[i] = line;
		free(line);
		line = NULL;
		capacity = 0;
		i++;
	}
	return (valid);
}

int	main(int argc, char **argv)
{
	int		i = 1;
	FILE*	stream = NULL;

	if (argc == 1)
		return (ft_error());
	while (i < argc)
	{
		stream = fopen(argv[i], "r");
		if (stream == NULL)
		{
			(ft_error());
			i++;
		}
		else
		{
			ft_solve(stream);
			if (argc > 2)
				fputs("\n", stdout);
			i++;
		}
	}
	return (valid);
}