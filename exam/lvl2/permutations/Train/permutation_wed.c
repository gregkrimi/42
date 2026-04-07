#include <stdio.h>
#include <stdlib.h>

size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		i++;
	}
	return (i);
}

int	ft_sort(char *input, char *malloc_sorted, size_t len)
{
	size_t i;
	size_t	j;
	char	tmp;

	i = 0;
	if (len == 0)
		return (0);
	while (input[i])
	{
		malloc_sorted[i] = input[i];
		i++;
	}
	i = 0;
	while (i < len)
	{
		j = i + 1;
		while (j < len)
		{
			if (malloc_sorted[j] < malloc_sorted[i])
			{
				tmp = malloc_sorted[j];
				malloc_sorted[j] = malloc_sorted[i];
				malloc_sorted[i] = tmp;
			}
			j++;
		}
		i++;
	}
	malloc_sorted[len] = '\0';
	return (0);
}

int	ft_fill_tab(size_t *tab, size_t len)
{
	size_t	i;

	i = 0;
	if (len == 0)
		return (0);
	while (i < len)
	{
		tab[i] = 0;
		i++;
	}
	return (0);
}



int	ft_permutations(char *sorted, size_t len, size_t index, size_t *used, char *perm)
{
	size_t i;

	i = 0;
	if (index == len)
	{
		perm[len] = '\0';
		fprintf(stdout, "%s", perm);
		fprintf(stdout, "\n");
		return (0);
	}
	while (i < len)
	{
		if (used[i] == 0)
		{
			used[i] = 1;
			perm[index] = sorted[i];
			ft_permutations(sorted, len, index + 1, used, perm);
			used[i] = 0;
		}
		i++;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
		return (1);
	
	char 	*input;
	char	*malloc_sorted;
	char	*perm;
	size_t	*malloc_used;
	size_t	len;
	
	input = argv[1];
	len = ft_strlen(input);
	if (len == 0)
		return (1);
	malloc_sorted = malloc(sizeof(*malloc_sorted) * (len + 1));
	if(!malloc_sorted)
		return (1);
	malloc_used = malloc(sizeof(*malloc_used) * len);
	if (!malloc_used)
	{
		free(malloc_sorted);
		return (1);
	}
	perm = malloc(sizeof(*perm) * (len + 1));
	if (!perm)
	{
		free(malloc_sorted);
		free(malloc_used);
		return (1);
	}
	ft_sort(input, malloc_sorted, len);
	ft_fill_tab(malloc_used, len);
	ft_permutations(malloc_sorted, len, 0, malloc_used, perm);
	free(malloc_sorted);
	free(malloc_used);
	free(perm);
	return (0);
}