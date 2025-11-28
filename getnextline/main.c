#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#define BUFFER_SIZE 100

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
    while (str[i] != '\0' && str[i] != '\n')
    {
        i++;
    }
    if (str[i] == '\n')
        return (i);
    return (-1);
}

char *get_next_line(int fd)
{
    static int bytes;
    char    buff[BUFFER_SIZE + 1];
    char    *saved;
    static int  appel = 0;

    // how much call 
    appel += 1; 
    printf("--------\nappel = %d\n", appel);

    // wchich fd
    printf("fd = %d\n", fd);

    // read function return a int of how much it read and save it to buff
    bytes = read(fd, buff, BUFFER_SIZE);
    printf("bytes = %d\n", bytes);

    // adding '/0' at the end to use char function 
    buff[bytes] = '\0';
    printf("%s\n", buff);

    // if i find a space
    printf("char \"\\n\" found ? = %d\n", find_new_line_char(buff, '\n'));
    if (find_new_line_char(buff, '\n') > -1)
    {
        saved = malloc(sizeof(char) * (find_new_line_char(buff, '\n') + 1));
        if (saved == NULL)
            return (NULL);
        saved = str_copy(saved, buff, find_new_line_char(buff, '\n'));
        printf("\n *******saved******* = %s\n", saved);
    }
    bytes = find_new_line_char(buff, '\n') + 1;
    return (saved);
}

int main (void)
{
    int fd;
    
    fd = open("ecaflip.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        return (-1);
    }
    get_next_line(fd);
    get_next_line(fd);
    return (0);

}