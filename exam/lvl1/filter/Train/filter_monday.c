#define _GNU_SOURCE
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#define READ_SIZE 1024

int ft_print_errno(void)
{
    perror("Error");
    return (1);
}

int ft_write_all(char *str, size_t len)
{
    size_t written;
    ssize_t current_write;

    written = 0;
	if (len == 0)
		return (0);
    while (written < len)
    {
        current_write = write(STDOUT_FILENO, str + written, len - written);
        if (current_write < 0)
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
size_t ft_strlen(char *str)
{
    size_t i;

    if (!str || str[0] == 0)
        return (0);
    i = 0;
    while (str[i])
    {
        i++;
    }
    return (i);
}
char *ft_build_stars(size_t len)
{
    size_t i;
    char *stars;

    i = 0;
    if (len <= 0)
    {
	    errno = EIO;
        return (NULL);
    }
    stars = malloc(sizeof(*stars) * len);
    if (!stars)
        return (ft_print_errno(), NULL);
    while (i < len)
    {
        stars[i] = '*';
        i++;
    }
    return (stars);
}

int ft_append_chunk(char **stash, size_t *stash_len, char *chunk, size_t chunk_len)
{
    char *malloc_new_stash;

    if (chunk_len > ((size_t)-1) - *stash_len)
    {
        errno = EIO;
        return (ft_print_errno());
    }
    malloc_new_stash = realloc(*stash, *stash_len + chunk_len);
    if (!malloc_new_stash)
        return (ft_print_errno());
    memmove(malloc_new_stash + *stash_len, chunk, chunk_len);
    *stash = malloc_new_stash;
    *stash_len += chunk_len;
    return (0);
}

int ft_remove_prefix(char *stash, size_t *stash_len, size_t remove_count)
{
    if (remove_count <= 0)
    {
        errno = EIO;
        return (ft_print_errno());
    }
	if (remove_count >= *stash_len)
	{
		*stash_len = 0;
		return (0);
	}
	memmove(stash, stash + remove_count, *stash_len - remove_count);
	*stash_len -= remove_count;
	return (0);
}

int	ft_process_stash(char **stash, size_t *stash_len, char *needle, char *stars, size_t needle_len, int flush_all)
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
		if (ft_write_all(*stash , prefix_len) != 0)
			return (1);
		
		if (ft_write_all(stars, needle_len) != 0)
			return (1);
		if (ft_remove_prefix(*stash, stash_len, prefix_len + needle_len) != 0)
			return (1);
	}
	if (flush_all)
	{
		safe_len = *stash_len;
	}
	else if (*stash_len >= needle_len)
		safe_len = *stash_len - (needle_len - 1);
	else
		safe_len = 0;
	if (safe_len > 0)
	{
		if (ft_write_all(*stash, safe_len) != 0)
			return (1);
		if (ft_remove_prefix(*stash, stash_len, safe_len) != 0)
			return (1);
	}
	return (0);
}


int main(int argc, char **argv)
{
	if (argc != 2)
    	return (1);
    char *needle = argv[1];
    char *malloc_stars;
    char *malloc_stash;
	char read_buffer[READ_SIZE];
    size_t needle_len;
    size_t stash_len;
	ssize_t	byte_read;

    stash_len = 0;
    malloc_stash = NULL;
	malloc_stars = NULL;
   
    needle_len = ft_strlen(needle);
    if (needle_len == 0)
    {
        return (1);
    }
    byte_read = read(STDIN_FILENO, read_buffer, READ_SIZE);
	if (byte_read < 0)
		return(ft_print_errno());
    malloc_stars = ft_build_stars(needle_len);
	if (!malloc_stars)
		return(1);
	while (byte_read > 0)
	{
		if (ft_append_chunk(&malloc_stash, &stash_len, read_buffer, byte_read) != 0)
		{
			free(malloc_stash);
			free(malloc_stars);
			return (1);
		}
		if (ft_process_stash(&malloc_stash, &stash_len, needle, malloc_stars, needle_len, 0) != 0)
		{
			free(malloc_stars);
			free (malloc_stash);
			return (1);
		}
		byte_read = read(STDIN_FILENO, read_buffer, READ_SIZE);
	}
	if (byte_read < 0)
	{
		free(malloc_stars);
		free(malloc_stash);	
		return (ft_print_errno());
	}
	if (ft_process_stash(&malloc_stash, &stash_len, needle, malloc_stars, needle_len, 1) != 0)
	{			
		free(malloc_stars);
		free (malloc_stash);
		return (1);
	}
    free(malloc_stars);
	free(malloc_stash);
    return (0);
}
