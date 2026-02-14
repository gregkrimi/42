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

/*
** Global server state shared by the signal handler.
**
** Stores:
** - current active client PID
** - current byte under reconstruction (g_g.c)
** - number of already received bits for that byte (g_g.bit)
** - waiting queue for other clients
** - server state (ready/busy)
*/
static t_state	g_g;

/*
** ft_start_next_client()
** ----------------------
** Activate the next waiting client (FIFO) when current message finishes
** or when current client disappears.
**
** If a queued client can be reached, send SIGUSR1 as "you can start now".
** If no valid client remains, reset server to idle state.
*/
static void	ft_start_next_client(void)
{
	while (g_g.size > 0)
	{
		g_g.client = ft_pop(g_g.queue, &g_g.size);
		if (g_g.client > 0 && kill(g_g.client, SIGUSR1) == 0)
		{
			g_g.server_state = busy;
			return ;
		}
	}
	g_g.client = 0;
	g_g.server_state = ready;
	g_g.current_char = 0;
	g_g.bit = 0;
}

/*
** ft_accept_or_enqueue()
** ----------------------
** Decide how to treat the sender PID from this signal:
** - no active client: accept this PID and ACK handshake (SIGUSR1)
** - different PID while busy: enqueue it (one entry per PID)
** - same PID as active client: this signal is message data
**
** return: 1 if handled (stop handler)
**         0 if signal belongs to active client
*/
static int	ft_accept_or_enqueue(siginfo_t *info)
{
	pid_t	pid;

	pid = info->si_pid;
	if (g_g.client == 0)
	{
		g_g.client = pid;
		g_g.server_state = busy;
		if (kill(g_g.client, SIGUSR1) < 0)
		{
			g_g.client = 0;
			g_g.server_state = ready;
		}
		return (1);
	}
	if (pid != g_g.client)
	{
		if (ft_find_pid(g_g.queue, g_g.size, pid) == false)
			ft_add_new_client_to_queue(g_g.queue, &g_g.size, QSIZE, pid);
		return (1);
	}
	return (0);
}
/*
** ft_finish_message()
** ------------------
** Called when reconstructed character is '\0' (message terminator).
**
** End-of-message actions:
** - print newline for readable output
** - notify active client with SIGUSR2 ("message complete")
** - reset reconstruction state
** - start next queued client if any
*/

static void	ft_finish_message(void)
{
	write(1, "\n", 1);
	kill(g_g.client, SIGUSR2);
	g_g.current_char = 0;
	g_g.bit = 0;
	ft_start_next_client();
}
/*
** handler()
** ---------
** Main signal handler for SIGUSR1 / SIGUSR2.
**
** Protocol:
** - First signal from a new client is treated as handshake by
**   ft_accept_or_enqueue(), not as data.
** - For active client data signals:
**   SIGUSR1 => bit 0, SIGUSR2 => bit 1
** - Reconstruct one byte after 8 received bits.
** - If byte is '\0', finish message.
** - Otherwise print the character and ACK with SIGUSR1 so client
**   can send the next bit.
*/

void	handler(int signo, siginfo_t *info, void *more_info)
{
	(void)more_info;
	if (ft_accept_or_enqueue(info))
		return ;
	g_g.current_char <<= 1;
	if (signo == SIGUSR2)
		g_g.current_char |= 1;
	g_g.bit++;
	if (g_g.bit == 8)
	{
		g_g.bit = 0;
		if (g_g.current_char == '\0')
			return (ft_finish_message());
		write(1, &g_g.current_char, 1);
		g_g.current_char = 0;
	}
	if (kill(g_g.client, SIGUSR1) < 0)
	{
		g_g.current_char = 0;
		g_g.bit = 0;
		ft_start_next_client();
	}
}

/*
** main()
** ------
** Server entry point:
** - print PID so clients can target it
** - install SIGUSR1/SIGUSR2 handlers
** - wait forever for incoming signals
*/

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
