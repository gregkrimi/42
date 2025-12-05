#ifndef	GET_NEXT_LINE_H
#	define	GET_NEXT_LINE_H

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

#ifndef	BUFFER_SIZE
#	define	BUFFER_SIZE 42
#endif

int ft_strlen(const char *str);
void	*ft_memcpy(void *dst, const void *src, size_t n);
char	*ft_strdup(const char *s1);
char *join_and_free(char *saved, char *buff);
int find_newline(char *str);
void cut_after_newline(char **saved);
char *get_next_line(int fd);
char    *free_and_null(char **p);




#endif