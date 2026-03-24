#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#define READ_SIZE 1024

int	print_error()
{
	perror("Error");
	return (1);
}
int	write_all(char *buffer, size_t len)
{
	size_t 	written;
	ssize_t	current_write;

	written = 0;
	if (len == 0)
	{
		errno = EIO;
		return (print_error());
	}
	while (written < len)
	{
		current_write = write(STDOUT_FILENO, buffer + written, len - written);
		if (current_write < 0)
			return (print_error());
		if (current_write == 0)
		{
			errno = EIO;
			return (print_error());
		}
		written += (size_t)current_write;
	}
	return (0);
}
int append_chunk(char **stash, size_t *stash_len, char *chunk, size_t chunk_len)
{
	char *new_stash;

	if (chunk_len == 0)
	{
		return (0);
	}
	if (chunk_len > ((size_t) - 1) - *stash_len)
	{
		errno = ENOMEM;
		return (print_error());
	}
	new_stash = realloc(*stash, *stash_len + chunk_len);
	if (!new_stash)
		return (print_error());
	*stash = new_stash;
	memmove(*stash + *stash_len, chunk, chunk_len);
	*stash_len += chunk_len;
	return (0);
}
int	build_stars(char **stars, size_t needle_len)
{
	char	*new_stars;
	size_t	i;

	i = 0;
	if (needle_len <= 0)
	{
		errno = EIO;
		return (print_error());
	}
	new_stars = realloc(*stars, needle_len);
	if (!new_stars)
	{
		return (print_error());
	}
	*stars = new_stars;
	while (i < needle_len)
	{
		(*stars)[i] = '*';
		i++;
	}
	return (0);

}

void remove_prefix(char *stash, size_t *stash_len, size_t count)
{
	if (count >= *stash_len)
	{
		*stash_len = 0;
		return ;
	}
	memmove(stash, stash + count, *stash_len - count);
	*stash_len -= count;
}

int	process_stash(char **stash, size_t *stash_len, char * stars, char *needle, size_t needle_len, int flush_all)
{
	char *match;
	size_t prefix_len;
	size_t safe_len;

	while (*stash_len >= needle_len)
	{
		match = memmem(*stash, *stash_len, needle, needle_len);
		if (!match)
			break;
		prefix_len = match - *stash;
		if (write_all(*stash, prefix_len) != 0)
			return (print_error());
		if (write_all(stars, needle_len) != 0)
			return (print_error());
		remove_prefix(*stash, stash_len, prefix_len + needle_len);
	}
	if (flush_all == 1)
		safe_len = *stash_len;
	else if (*stash_len >= needle_len)
		safe_len =  *stash_len - (needle_len - 1);
	else
		safe_len = 0;
	if (safe_len > 0)
	{
		if (write_all(*stash, safe_len) != 0)
			return (print_error());
		remove_prefix(*stash, stash_len, safe_len);
	}
	return (0);
}
int	main(int argc, char **argv)
{
	char	buffer[READ_SIZE];
	char 	*stash;
	char	*stars;
	char	*needle = argv[1];
	size_t	needle_len;
	size_t	stash_len;
	ssize_t	bytes_read;

	needle_len = strlen(needle);
	stash = NULL;
	stash_len = 0;
	stars = NULL;
	if (argc != 2 || argv[1][0] == '\0')
	{
		printf("need 1 arg\n");
		return (1);
	}
	if (build_stars(&stars, needle_len) != 0)
		return (print_error());
	bytes_read = read(STDIN_FILENO, buffer, READ_SIZE);
	while (bytes_read > 0)
	{
		if (append_chunk(&stash, &stash_len, buffer, (size_t)bytes_read) != 0)
		{
			free(stash);
			free(stars);
			return (print_error());
		}
		if (process_stash(&stash, &stash_len, stars, needle, needle_len, 0) != 0)
		{
			free(stash);
			free(stars);
			return (print_error());
		}
		
		bytes_read = read(STDIN_FILENO, buffer, READ_SIZE);
	}
	if (bytes_read < 0)
	{
		free(stash);
		free(stars);
		return (print_error());
	}
	if (process_stash(&stash, &stash_len, stars, needle, needle_len, 1) != 0)
	{
		free(stash);
		free(stars);
		return (print_error());
	}
	free(stash);
	free(stars);
	return (0);
}