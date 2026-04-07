#define _GNU_SOURCE

#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

#define READ_SIZE 1024

static int	print_errno_error(void)
{
	perror("Error");
	return (1);
}

static char	*build_stars(size_t len)
{
	char	*stars;
	size_t	i;

	stars = malloc(len);
	//gestion error
	i = 0;
	while (i < len)
	{
		stars[i] = '*';
		i++;
	}
	return (stars);
}

static int	append_chunk(char **stash, size_t *stash_len,
	const char *chunk, size_t chunk_len)
{
	char	*new_stash;

	// gestion error  chunk_len (0 ou overflow)
	new_stash = realloc(*stash, *stash_len + chunk_len);
	//gestion error
	memmove(new_stash + *stash_len, chunk, chunk_len);
	*stash = new_stash;
	*stash_len += chunk_len;
	return (0);
}

static void	remove_prefix(char *stash, size_t *stash_len, size_t count)
{
	if (count >= *stash_len)
	{
		*stash_len = 0;
		return ;
	}
	memmove(stash, stash + count, *stash_len - count);
	*stash_len -= count;
}

static int	process_stash(char **stash, size_t *stash_len,
	const char *needle, size_t needle_len, const char *stars, int flush_all)
{
	char	*match;
	size_t	prefix_len;
	size_t	safe_len;

	while (*stash_len >= needle_len)
	{
		match = memmem(*stash, *stash_len, needle, needle_len);
		if (match == NULL)
			break ;
		prefix_len = (size_t)(match - *stash);
		if (write_all(*stash, prefix_len) != 0)
			return (1);
		if (write_all(stars, needle_len) != 0)
			return (1);
		remove_prefix(*stash, stash_len, prefix_len + needle_len);
	}
	if (flush_all)
		safe_len = *stash_len;
	else if (*stash_len >= needle_len)
		safe_len = *stash_len - (needle_len - 1);
	else
		safe_len = 0;
	if (safe_len > 0)
	{
		if (write_all(*stash, safe_len) != 0)
			return (1);
		remove_prefix(*stash, stash_len, safe_len);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	char	buffer[READ_SIZE];
	char	*stash;
	char	*stars;
	char	*needle;
	size_t	needle_len;
	size_t	stash_len;
	ssize_t	bytes_read;

	/*
	** Validation demandee par le sujet :
	** - un seul argument exactement
	** - argument non vide
	**
	** argc doit donc valoir 2 :
	**   argv[0] = nom du programme
	**   argv[1] = chaine a filtrer
	*/
	if (argc != 2 || argv[1][0] == '\0')
		return (1);
	needle = argv[1];
	needle_len = strlen(needle);
	stash = NULL;
	stash_len = 0;
	stars = build_stars(needle_len);
	//gestion error
	bytes_read = read(STDIN_FILENO, buffer, READ_SIZE);
	while (bytes_read > 0)
	{
		if (append_chunk(&stash, &stash_len, buffer, (size_t)bytes_read) != 0)
		{
			free(stars);
			free(stash);
			return (1);
		}
		if (process_stash(&stash, &stash_len, needle, needle_len, stars, 0) != 0)
		{
			free(stars);
			free(stash);
			return (1);
		}
		bytes_read = read(STDIN_FILENO, buffer, READ_SIZE);
	}
	if (bytes_read < 0)
	{
		free(stars);
		free(stash);
		return (print_errno_error());
	}
	if (process_stash(&stash, &stash_len, needle, needle_len, stars, 1) != 0)
	{
		free(stars);
		free(stash);
		return (1);
	}
	free(stars);
	free(stash);
	return (0);
}
