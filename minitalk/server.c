#include "minitalk.h"
#define qsize 64

static t_state	g;

static int	ft_accept_or_enqueue(siginfo_t *info)
{
	pid_t pid;

	pid = info->si_pid;
	if (g.client == 0)
	{
		g.client = pid;
		g.server_state = busy;
		kill(g.client, SIGUSR1);
		return (1);
	}
	if (g.server_state == busy && pid != g.client)
	{
		if (ft_find_pid(g.queue, g.size, pid) == false)
			ft_add_new_client_to_queue(g.queue, &g.size, qsize, pid);
		return (1);
	}
	return (0);
}

static void	ft_finish_message(void)
{
	write(1, "\n", 1);
	kill(g.client, SIGUSR2);
	g.c = 0;
	g.bit = 0;
	if (g.size > 0)
	{
		g.client = ft_pop(g.queue, &g.size);
		kill(g.client, SIGUSR1);
		return ;
	}
	g.client = 0;
	g.server_state = ready;
}
void	handler(int signo, siginfo_t *info, void *more_info)
{
	(void)more_info;
	if (ft_accept_or_enqueue(info))
		return ;
	g.c <<= 1;
	if (signo == SIGUSR2)
		g.c |= 1;
	g.bit++;
	if (g.bit == 8)
	{
		g.bit = 0;
		if (g.c == '\0')
			return (ft_finish_message());
		write(1, &g.c, 1);
		g.c = 0;
	}
	kill(g.client, SIGUSR1);
}

/*void	handler(int	signo, siginfo_t *info, void *more_info)
{
	(void)					more_info;
	static	unsigned char 	c;
	static	int				bit;
	static	pid_t			client;
	static	pid_t			queue[qsize];
	static	int						size;
	static	int				server_state;

	if (client == 0)
	{
		client = info->si_pid;
		server_state = busy;
		kill(client, SIGUSR1);
		return;
	}
	if (server_state == busy && info->si_pid != client)
	{
    	if (ft_find_pid(queue, size, info->si_pid) == false)
        	ft_add_new_client_to_queue(queue, &size, qsize, info->si_pid);
    	return;
	}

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
			if (size > 0)
			{
				client = ft_pop(queue, &size);
				kill(client, SIGUSR1);
				return ;
			}
			else
			{
				client = 0;
				server_state = ready;
				return	;
			}
		}
		write(1, &c, 1);
		c = 0;
	}
	kill(client, SIGUSR1);

}*/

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