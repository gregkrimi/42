/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:25:23 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/03 13:36:45 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_server = busy;

void	end_handler(int signo)
{
	(void)signo;
	write(1, "ok!\n", 4);
	g_server = ready;
}

void	ack_handler(int signo)
{
	(void)signo;
	g_server = ready;
}

void	send_char(unsigned char c, pid_t server)
{
	int	bit;

	g_server = busy;
	bit = 7;
	while (bit >= 0)
	{
		g_server = busy;
		if ((c >> bit) & 1)
		{
			kill(server, SIGUSR2);
		}
		else
		{
			kill(server, SIGUSR1);
		}
		bit--;
		while (g_server == busy)
			usleep(42);
	}
}

int	main(int argc, char **argv)
{
	pid_t	server;
	char	*message;

	if (argc != 3)
	{
		write(2, "Erreur\n", 7);
		exit(EXIT_FAILURE);
	}
	server = ft_atoi(argv[1]);
	message = argv[2];
	ft_signal(SIGUSR1, ack_handler, false);
	ft_signal(SIGUSR2, end_handler, false);
	kill(server, SIGUSR1);
	while (g_server == busy)
	{
		usleep(400);
	}
	while (*message)
		send_char(*message++, server);
	send_char('\0', server);
	return (EXIT_SUCCESS);
}
