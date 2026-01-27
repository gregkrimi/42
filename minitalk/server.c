#include "minitalk.h"

void	handler(int	signo, siginfo_t *info, void *more_info)
{
	(void)					more_info;
	static	unsigned char 	c;
	static	int				bit;
	static	pid_t			client;
	static	pid_t			queue[64];
	int						size;

	size = 0;
	if (info->si_pid)
		client = info->si_pid;
	if (signo == SIGUSR1)
	{
		c = (c << 1) | 0;
	}
	else if (signo == SIGUSR2)
	{
		c = (c << 1) | 1;
	}				
	bit++;
	if (bit == 8)
	{
		bit = 0;
		if (c == '\0')
		{
			write(1, "\n", 1);
			kill(client, SIGUSR2);
			c = 0;
			client = 0;
			return ;
		}
		write(1, &c, 1);
		c = 0;
	}
	kill(client, SIGUSR1);

}

int main(void)
{
   pid_t pid;

	pid = getpid();
	ft_printf("Serveur PID = %d\n", pid);
	Signal(SIGUSR1, handler, true);
	Signal(SIGUSR2, handler, true);

	while (1)
		pause();
    return EXIT_SUCCESS;
}