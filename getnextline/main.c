#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#define BUFFER_SIZE 10000

int	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

char	*joinStringAndFreeS1(char *s1, char *s2)
{
	size_t	i;
	size_t	j;
	size_t	size_new_word;
	char	*new_saved;

	i = 0;
	j = 0;
	if (s1 == NULL || s2 == NULL)
		return (NULL);
	size_new_word = ft_strlen(s1) + ft_strlen(s2);
	new_saved = malloc(sizeof(char) * (size_new_word + 1));
	if (new_saved == NULL)
		return (NULL);
	while (s1[i] != '\0')
	{
		new_saved[i] = s1[i];
		i++;
	}
	while (s2[j] != '\0')
	{
		new_saved[i + j] = s2[j];
		j++;
	}
	new_saved[i + j] = '\0';
	free (s1);
	return (new_saved);
}

void	remove_prefix(char *str, int n)
{
    int i;

	i = 0;
    while (str[n + i] != '\0')
	{
        str[i] = str[n + i]; 
        i++;
    }
    str[i] = '\0';
}

char    *str_copy(char *dst, char *src, int n)
{
    size_t i;

    i = 0;
    while (i < n)
    {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
    return (dst);
}

int find_new_line_char(char *str, char c)
{
    size_t  i;

    i = 0;
    if (str == NULL)
        return (-1);
    while (str[i] != '\0' && str[i] != '\n')
    {
        i++;
    }
    if (str[i] == c)
        return (i);
    return (-1);
}

//static char *saved; always NULL at the begining no need to initialise.
char *get_next_line(int fd)
{
    int	bytes;
    char		buff[BUFFER_SIZE + 1];
    static char	*saved;
    char		*next_line;

	if (BUFFER_SIZE == 0 || fd <= 0)
		return (NULL);
    // if i find a new space in saved 
	while (find_new_line_char(saved, '\n') == -1 && saved != NULL)
    {
		bytes = read(fd, buff, BUFFER_SIZE);
		// if there is something to read 
		if (bytes > 0)
		{
			buff[bytes] = '\0';
			saved = joinStringAndFreeS1(saved, buff);
			printf("\n----SavedNo\\nAddRead-------%s---------\n", saved);
		}
		// if there is nothing to read
		else if (bytes == 0)
		{
			// if there is something in the saved
			if (saved != NULL && saved[0] != '\0')
			{
				next_line = malloc(sizeof(char) * (ft_strlen(saved) + 1));
				if (next_line == NULL)
					return (NULL);
				next_line = str_copy(next_line, saved, ft_strlen(saved));
				printf("\n--------nextLine------%s-----\n", next_line);
				printf("\n-------saved-----%s-----\n", saved);
				printf("\n---------EndOfFile-----\n");
				free (saved);
				saved = NULL;
				return (next_line);
			}	
					// if there is nothing read and nothing in saved
				else
				{
					free(saved);
					saved = NULL;
					return (NULL);
				}

		}
		else
		{
			free(saved);
			saved = NULL;
			return (NULL);
		}
    }
    if (saved != NULL && find_new_line_char(saved, '\n') > -1)
    {
		// show saved et if there is '\n' put it to next line

		printf("\n-------SavedWith\\n------%s--------\n",saved); 
		next_line = malloc(sizeof(char) * (find_new_line_char(saved, '\n') + 2));
		if (next_line == NULL)
			return (NULL);
        next_line = str_copy(next_line, saved, find_new_line_char(saved, '\n') + 1);
		printf("\n---------NextLine-----%s--------\n",next_line);

		// delete the next line in save and delete the '\n'
			remove_prefix(saved, find_new_line_char(saved, '\n') + 1);
			printf("\n---------RestOFSaved----%s------\n", saved);

		return (next_line);
        
    }
    if (saved == NULL)
    {
        // read function return a int of how much it read and save it to buff
        bytes = read(fd, buff, BUFFER_SIZE);
		// if nothing to read or error
		if (bytes <= 0)
			return (NULL);
        printf("bytes = %d\n", bytes);

        // adding '/0' at the end to use char function 
        buff[bytes] = '\0';
        printf("\n---------buff1-------------\n%s\n----------------\n\n", buff);

        // add buff to saved,  saved is a static char it keep information between function call
        saved = malloc(sizeof(char) * (bytes + 1));
		if (saved == NULL)
			return (NULL);
        saved = str_copy(saved, buff, bytes);
        saved[bytes] = '\0';
        printf("\n---------------saved1-----------------\n%s\n--------------------\n", saved);

		// if i find a '\n' in saved save it to next_line
		if (find_new_line_char(saved, '\n') > -1)
		{
			next_line = malloc(sizeof(char) * (find_new_line_char(saved, '\n') + 2));
			if (next_line == NULL)
				return (NULL);
			next_line = str_copy(next_line, saved, find_new_line_char(saved, '\n') + 1 );
			printf("\n------next line1------%s--------\n", next_line);

			// delete the next line in save and add the '\n'
			remove_prefix(saved, find_new_line_char(saved, '\n') + 1);
			printf("\n---------saved2----%s------\n", saved);
			return (next_line);
		}
    }
    return (NULL);
}

int main (void)
{
    int fd;
	char	*next_line;
	char	*test;
    
    fd = open("ecaflip.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        return (-1);
    }
    next_line = get_next_line(fd);
	free (next_line);
    next_line = get_next_line(fd);
	free (next_line);
    next_line = get_next_line(fd);
	free (next_line);
    next_line = get_next_line(fd);
	free (next_line);
	next_line = get_next_line(fd);
	free (next_line);
	next_line = get_next_line(fd);
	


    return (0);

}