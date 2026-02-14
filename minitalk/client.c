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
** Client-side synchronization state.
**
** g_server is written by the signal handler and read by the main flow:
** - busy  : a signal was sent, client must wait for server ACK
** - ready : ACK received, client can continue
**
** volatile sig_atomic_t is required because this value is modified
** asynchronously by signal handlers.
*/

volatile sig_atomic_t	g_server = busy;

/*
** client_handler()
** ----------------
** Handles server replies:
** - SIGUSR1: ACK for one transmitted bit
** - SIGUSR2: end-of-message confirmation from server
**
** In both cases, set g_server to ready so waiting code can continue.
*/
void	client_handler(int signo)
{
	if (signo == SIGUSR2)
		write(1, "ok!\n", 4);
	g_server = ready;
}

/*
** ft_wait_ack()
** -------------
** Wait until the server acknowledges by flipping g_server to ready.
**
** The loop also checks that the server process still exists using
** kill(server, 0). If the server disappears, the client exits cleanly.
** usleep(delay) avoids busy-spinning the CPU.
*/
static void	ft_wait_ack(pid_t server, useconds_t delay)
{
	while (g_server == busy)
	{
		if (kill(server, 0) < 0)
		{
			write(2, "Error: server unavailable\n", 26);
			exit(EXIT_FAILURE);
		}
		usleep(delay);
	}
}

/*
** send_char()
** -----------
** Send one character bit-by-bit, from MSB to LSB.
** Bit mapping:
** - SIGUSR1 => 0
** - SIGUSR2 => 1
**
** For each bit:
** 1) mark client as busy
** 2) send the signal
** 3) wait for server ACK before sending the next bit
*/

void	send_char(unsigned char c, pid_t server)
{
	int	bit;
	int	sig;

	bit = 7;
	while (bit >= 0)
	{
		g_server = busy;
		if ((c >> bit) & 1)
			sig = SIGUSR2;
		else
			sig = SIGUSR1;
		if (kill(server, sig) < 0)
		{
			write(2, "Error: server unavailable\n", 26);
			exit(EXIT_FAILURE);
		}
		bit--;
		ft_wait_ack(server, 42);
	}
}

/*
** ft_init_client()
** ----------------
** Initialize client-side protocol:
** - validate and parse server PID
** - install handlers for ACK/end signals
** - perform initial handshake:
**   send SIGUSR1 ("client is here"), then wait for server ACK
**
** return: 1 on success, 0 on error.
*/
static int	ft_init_client(pid_t *server, char **argv)
{
	long	pid;

	if (ft_is_str_digit(argv[1]) == 0)
		return (write(2, "Error: invalid PID\n", 19), 0);
	pid = ft_l_atoi(argv[1]);
	if (ft_is_valid_int(pid) == 0 || pid <= 0)
		return (write(2, "Error: invalid PID\n", 19), 0);
	*server = (pid_t)pid;
	ft_signal(SIGUSR1, client_handler, false);
	ft_signal(SIGUSR2, client_handler, false);
	g_server = busy;
	if (kill(*server, SIGUSR1) < 0)
		return (write(2, "Error: server unavailable\n", 26), 0);
	ft_wait_ack(*server, 400);
	return (1);
}
/*
** main()
** ------
** Usage: ./client <SERVER_PID> <MESSAGE>
** Flow:
** 1) initialize and handshake with server
** 2) send each message character with send_char()
** 3) send '\0' to mark end of message
*/

int	main(int argc, char **argv)
{
	pid_t	server;
	char	*message;

	if (argc != 3)
	{
		write(2, "Usage: ./client <SERVER_PID> <MESSAGE>\n", 39);
		return (EXIT_FAILURE);
	}
	if (ft_init_client(&server, argv) == 0)
		return (EXIT_FAILURE);
	message = argv[2];
	while (*message)
		send_char(*message++, server);
	send_char('\0', server);
	return (EXIT_SUCCESS);
}
