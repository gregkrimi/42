#include <stddef.h>
#include <unistd.h>

static size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

static void	copy_str(char *dest, const char *src)
{
	size_t	i;

	i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

static void	sort_str(char *str, size_t len)
{
	size_t	i;
	size_t	j;
	char	tmp;

	i = 0;
	while (i < len)
	{
		j = i + 1;
		while (j < len)
		{
			if (str[j] < str[i])
			{
				tmp = str[i];
				str[i] = str[j];
				str[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	fill_tab(char *tab, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		tab[i] = 0;
		i++;
	}
}

static void	print_permutations(const char *letters, size_t len, size_t depth,
	char *current, char *used)
{
	size_t	i;

	if (depth == len)
	{
		write(1, current, len);
		write(1, "\n", 1);
		return ;
	}
	i = 0;
	while (i < len)
	{
		if (used[i] == 0)
		{
			used[i] = 1;
			current[depth] = letters[i];
			print_permutations(letters, len, depth + 1, current, used);
			used[i] = 0;
		}
		i++;
	}
}

int	main(int argc, char **argv)
{
	size_t	len;
	char	*input;

	if (argc != 2)
		return (1);
	input = argv[1];
	len = ft_strlen(input);
	if (len == 0)
	{
		write(1, "\n", 1);
		return (0);
	}
	char	sorted[len + 1];
	char	current[len + 1];
	char	used[len];

	copy_str(sorted, input);
	sort_str(sorted, len);
	fill_tab(used, len);
	//print_permutations(sorted, len, 0, current, used);
	return (0);
}
