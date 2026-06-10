/*
** Assignment name  : ft_popen
** Expected files   : ft_popen.c
** Allowed functions: pipe, fork, dup2, execvp, close, exit
**
** Write the following function:
**
** int ft_popen(const char *file, char *const argv[], char type);
**
** The function must launch the executable file with the arguments argv
** using execvp.
**
** If type is 'r', the function must return a file descriptor connected
** to the output of the command.
**
** If type is 'w', the function must return a file descriptor connected
** to the input of the command.
**
** In case of error or invalid parameter, the function must return -1.
**
** This exercise is inspired by libc's popen().
*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

/*
** type == 'r'
** Parent reads what the child writes:
**
** child stdout -> pipe write side
** parent reads <- pipe read side
**
** Example:
** fd = ft_popen("ls", argv, 'r');
** read(fd, buffer, size);
**
** ------------------------------------------------------------
**
** type == 'w'
** Parent writes to what the child reads:
**
** parent writes -> pipe write side
** child stdin   <- pipe read side
**
** Example:
** fd = ft_popen("grep", argv, 'w');
** write(fd, "hello\n", 6);
*/
int	ft_popen(const char *file, char *const argv[], char type)
{
	int	fd[2];
	int	pid;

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
			/*
			** The parent will read from fd[0].
			** The child must write its stdout into fd[1].
			*/
			close(fd[0]);
			if (dup2(fd[1], 1) == -1)
			{
				close(fd[1]);
				exit(1);
			}
			close(fd[1]);
		}
		else
		{
			/*
			** The parent will write into fd[1].
			** The child must read its stdin from fd[0].
			*/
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

	/*
	** Parent:
	** For 'r', it only keeps the read side.
	** For 'w', it only keeps the write side.
	*/
	if (type == 'r')
	{
		close(fd[1]);
		return (fd[0]);
	}
	close(fd[0]);
	return (fd[1]);
}

/*
** TEST MAIN:
** A supprimer ou commenter avant de rendre a l'exam.
*/
int	main(void)
{
	char	*argv_r[] = {"ls", NULL};
	char	*argv_w[] = {"cat", NULL};
	char	buffer[100];
	int		fd;
	int		n;

	fd = ft_popen("ls", argv_r, 'r');
	if (fd == -1)
		return (1);
	n = read(fd, buffer, 99);
	if (n > 0)
	{
		buffer[n] = 0;
		printf("%s", buffer);
	}
	close(fd);
	wait(NULL);

	fd = ft_popen("cat", argv_w, 'w');
	if (fd == -1)
		return (1);
	write(fd, "hello\n", 6);
	close(fd);
	wait(NULL);
	return (0);
}
