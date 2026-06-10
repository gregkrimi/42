#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>

int	ft_popen(const char *file, char *const argv[], char type)
{
    int fd[2];
    int pid;

    if (!file || !argv || !(type == 'r' || type == 'w'))
        return (-1);
    if (pipe(fd) == -1)
        return (-1);
    pid = fork();
    if (pid == -1)
    {
        close(fd[0]);
        close(fd[1]);
        return (-1);
    }
    if (pid == 0)
    {
        if (type == 'r')
        {
            close(fd[0]);
            if (dup2(fd[1], 1) == -1)
            {
                close(fd[1]);
                exit (1);
            }
            close(fd[1]);
        }
        else
        {
            close(fd[1]);
            if (dup2(fd[0], 0) == -1)
            {
                close(fd[0]);
                exit(1);
            }
            close(fd[0]);
        }
        execvp(file, argv);
        exit(1);
    }
    else
    {
        if (type == 'r')
        {
            close(fd[1]);
            return (fd[0]);
        }
        else
        {
            close(fd[0]);
            return (fd[1]);
        }
    }
}
int main(void)
{
    int fd;
    char    *argv1[] = {"ls", NULL};
    char    *argv2[] = {"cat", NULL};
    int     n;
    char    buffer[1024];

    fd = ft_popen("ls", argv1, 'r');
    n = read(fd, buffer, 99);
    buffer[n] = 0;
    printf("%s\n", buffer);
    close(fd);
    wait(NULL);
    fd = ft_popen("cat", argv2, 'w');
    write(fd, "hello\n", 6);
    close(fd);
    return (0);
}