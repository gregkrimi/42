#include <unistd.h>

void	ft_put_str_fd2(char *msg, char *arg)
{
	while (*msg)
	{
		write(2, msg, 1);
		msg++;
	}
	if (arg)
	{
		while (*arg)
		{
			write(2, arg, 1);
			arg++;
		}
	}
	write(2, "\n", 1);
}

void	ft_execute(char *argv[], int i, int ,int tmp_fd, char *env[])
{
	argv[i] = NULL;
	dup2(tmp_fd, STDIN_FILENO);
	close(tmp_fd);
	execve(argv[0], argv, env);
	ft_put_str_fd2("error cannot execute ", argv[0]);
	exit (1);
}

int	main(void)
{
	ft_put_str_fd2("hello ", NULL);
	return (0);
}