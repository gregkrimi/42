#define _GNU_SOURCE
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#define READ_SIZE 1024

int	ft_print_errno(void)
{
	perror("Error");
	return (1);
}

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str || str[0] == 0)
		return (0);
	while (str[i])
	{
		i++;
	}
	return (i);
}

int	ft_build_stars(size_t needle_len, char **stars)
{
	char	*n_stars;
	size_t	i;

	i = 0;
	if (needle_len == 0)
		return (0);
	n_stars = malloc(sizeof(*n_stars) * needle_len);
	if (!n_stars)
		return (ft_print_errno());
	*stars = n_stars;
	while (i < needle_len)
	{
		(*stars)[i] = '*'; 
		i++;
	}
	return (0);
}

int	ft_write_all(const char *str, size_t str_len)
{
	size_t	written;
	ssize_t	current_write;

	if (str_len == 0)
		return (0);
	written = 0;
	while (written < str_len)
	{
		current_write = write(STDOUT_FILENO, str + written, str_len - written);
		if (current_write <  0)
		{
			return (ft_print_errno());
		}
		if (current_write == 0)
		{
			errno = EIO;
			return (ft_print_errno());
		}
		written += current_write;
	}
	return (0);
}

int	ft_append_chunk(char **stash, size_t *stash_len, char *chunk, size_t chunk_len)
{
	char *newstash;

	if (chunk_len == 0)
		return (0);
	if (chunk_len > ((size_t) -1) - *stash_len)
	{
		errno = ENOMEM;
		return (ft_print_errno());   
	}
	newstash = realloc(*stash, *stash_len + chunk_len);
	if (!newstash)
		return (ft_print_errno());
	*stash = newstash;
	memmove(*stash + *stash_len, chunk, chunk_len);
	*stash_len += chunk_len;
	return (0);
}

void ft_remove_prefix(char *stash, size_t *stash_len, size_t remove_count)
{
	if (remove_count == 0)
		return ;
	else if (remove_count >= *stash_len)
	{
		*stash_len = 0;
		return ;
	}
	memmove(stash , stash + remove_count, *stash_len - remove_count);
	*stash_len -= remove_count;
	return ;
}

int	ft_process_stash(char **stash, size_t *stash_len, char *stars, char *needle, size_t needle_len, int flush_all)
{
	char	*match;
	size_t	prefix_len;
	size_t	safe_len;

	while (*stash_len >= needle_len)
	{
		match = memmem(*stash, *stash_len, needle, needle_len);
		if (!match)
			break;
		prefix_len = match - *stash;
		if (ft_write_all(*stash, prefix_len) != 0)
			return (1);
		if (ft_write_all(stars, needle_len) != 0)
			return (1);
		ft_remove_prefix(*stash, stash_len, prefix_len + needle_len);
	}
	if (flush_all)
		safe_len = *stash_len;
	else if (*stash_len >= needle_len)
		safe_len = *stash_len - (needle_len - 1);
	else
		safe_len = 0;
	if (safe_len > 0)
	{
		if (ft_write_all(*stash, safe_len) != 0)
			return (1);
		ft_remove_prefix(*stash, stash_len, safe_len);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
		return (1);
	 char		*needle;
	char		*malloc_stars;
	size_t		needle_len;
	char		*malloc_stash;
	size_t		stash_len;
	ssize_t		byte_read;
	char		read_buffer[READ_SIZE];

	stash_len = 0;
	malloc_stash = NULL;
	needle = argv[1];
	needle_len = ft_strlen(needle);
	if (needle_len == 0)
		return (1);
	malloc_stars = NULL;
	if (ft_build_stars(needle_len, &malloc_stars) != 0)
		return (1);
	if (!malloc_stars)
		return (1);
	byte_read = read(STDIN_FILENO, read_buffer, READ_SIZE);
	while (byte_read > 0)
	{
		if (ft_append_chunk(&malloc_stash, &stash_len, read_buffer, byte_read) != 0)
		{
			free(malloc_stars);
			free(malloc_stash);
			return (1);
		}
		if (ft_process_stash(&malloc_stash, &stash_len, malloc_stars, needle, needle_len, 0) != 0)
		{
			free(malloc_stars);
			free(malloc_stash);
			return (1);
		}
		byte_read = read(STDIN_FILENO, read_buffer, READ_SIZE);
	}
	if (byte_read == 0)
	{
		if (ft_process_stash(&malloc_stash, &stash_len, malloc_stars, needle, needle_len, 1) != 0)
		{
			free(malloc_stars);
			free(malloc_stash);
			return (1);
		}
	}
	if (byte_read < 0)
	{
		free(malloc_stars);
		free(malloc_stash);
		return (ft_print_errno());
	}
	free(malloc_stash);
	free(malloc_stars);
	return (0);
}
