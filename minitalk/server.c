/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:24:32 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/03 13:25:18 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static t_state	g_is;

static int	ft_accept_or_enqueue(siginfo_t *info)
{
	pid_t	pid;

	pid = info->si_pid;
	if (g_is.client == 0)
	{
		g_is.client = pid;
		g_is.server_state = busy;
		kill(g_is.client, SIGUSR1);
		return (1);
	}
	if (g_is.server_state == busy && pid != g_is.client)
	{
		if (ft_find_pid(g_is.queue, g_is.size, pid) == false)
			ft_add_new_client_to_queue(g_is.queue, &g_is.size, QSIZE, pid);
		return (1);
	}
	return (0);
}

static void	ft_finish_message(void)
{
	write(1, "\n", 1);
	kill(g_is.client, SIGUSR2);
	g_is.c = 0;
	g_is.bit = 0;
	if (g_is.size > 0)
	{
		g_is.client = ft_pop(g_is.queue, &g_is.size);
		kill(g_is.client, SIGUSR1);
		return ;
	}
	g_is.client = 0;
	g_is.server_state = ready;
}

void	handler(int signo, siginfo_t *info, void *more_info)
{
	(void)more_info;
	if (ft_accept_or_enqueue(info))
		return ;
	g_is.c <<= 1;
	if (signo == SIGUSR2)
		g_is.c |= 1;
	g_is.bit++;
	if (g_is.bit == 8)
	{
		g_is.bit = 0;
		if (g_is.c == '\0')
			return (ft_finish_message());
		write(1, &g_is.c, 1);
		g_is.c = 0;
	}
	kill(g_is.client, SIGUSR1);
}

int	main(void)
{
	pid_t	pid;

	pid = getpid();
	ft_printf("Serveur PID = %d\n", pid);
	ft_signal(SIGUSR1, handler, true);
	ft_signal(SIGUSR2, handler, true);
	while (1)
		pause();
	return (EXIT_SUCCESS);
}
