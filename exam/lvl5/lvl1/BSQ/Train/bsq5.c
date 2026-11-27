#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

enum valid_error
{
	valid = 0,
	error = 1
};

typedef	struct map_info
{
	int		line_length;
	int		map_width;
	char	map_empty;
	char	map_obstacle;
	char	map_full;
	char**	map;
} t_map_info ;

int	ft_first_line(t_map_info* map_info, ssize_t lenght, char* line)
{
	int	i = 0;
	int	carry = 0;
	int	result = 0;
	char digit = 0;

	if (line[0] < '0' || line[0] > '9')
		return (error);
	while (line[i] >= '0' && line[i] <= '9')
	{
		digit = line[i] - '0';
		 
		i++;
	}
}
int	ft_solve(FILE* file)
{
	ssize_t	lenght;
	size_t	capacity = 0;
	char*	line = 0;
	t_map_info	map_info;

	lenght = getline(&line, &capacity, file);
	if (lenght <= 0)
		return (error);
	if (ft_first_line(&map_info, lenght, line) == error)
	{
		free (line);
		return (error);
	}
	

	return (valid);
}
int	main(int argc, char ** argv)
{
	FILE*	file;
	int		i = 1;

	if (argc <= 1)
		return (error);
	while (i < argc)
	{
		file = fopen(argv[i], "r");
		if (file == NULL)
		{
			fputs("map error\n", stderr);
		}
		if (ft_solve(file) == error)
			return (error);
		if (argc > 2)
		{
			fputs("\n", stdout);
		}
		i++;
	}
	return (valid);
}