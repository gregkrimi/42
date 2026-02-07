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

/*
** Client-side state used for synchronization with the server.
** The client waits for ACK signals to send the next bit.
** volatile : don t optimise , value can change chech every time
** sig_atomic_t :  always finish to write even if there is a interruption
*/

volatile sig_atomic_t	g_server = busy;

/*
** end_handler()
** -------------
** Called when the server confirms end of message (SIGUSR2).
** Prints a confirmation and unlocks the client state.
*/

void	end_handler(int signo)
{
	(void)signo;
	write(1, "ok!\n", 4);
	g_server = ready;
}

/*
** ack_handler()
** -------------
** Called when the server acknowledges reception of one bit (SIGUSR1).
** Unlocks the client so it can send the next bit.
*/

void	ack_handler(int signo)
{
	(void)signo;
	g_server = ready;
}

/*
** send_char()
** -----------
** Sends one character to the server bit by bit (MSB -> LSB).
** Protocol:
** - SIGUSR1 represents bit 0
** - SIGUSR2 represents bit 1
** After each bit, the client waits for server ACK (SIGUSR1).
*/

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
/*
** main()
** ------
** Usage: ./client <SERVER_PID> <MESSAGE>
** - installs handlers for ACK and end confirmation
** - sends an initial signal to request/handshake with the server
** - sends each character using send_char()
** - sends '\0' to mark end of message
*/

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
