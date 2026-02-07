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
** Contains:
** - current client PID
** - message reconstruction (char + bit counter)
** - server state (ready/busy)
** - waiting clients queue
*/
static t_state	g_is;

/*
** ft_accept_or_enqueue()
** ----------------------
** Decide what to do with the sender:
** - if server is free → accept client and send ACK
** - if busy and another client → enqueue it
** - if current client → continue processing
**
** return: 1 if handled (stop handler)
**         0 if signal belongs to active client
*/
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
/*
** ft_finish_message()
** ------------------
** Called when '\0' is received (end of message).
** - print newline
** - notify client (SIGUSR2)
** - reset byte/bit state
** - if clients waiting → serve next one
** - else set server to ready
*/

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
/*
** handler()
** ---------
** Signal handler for SIGUSR1/SIGUSR2.
** Rebuild characters bit by bit:
** - SIGUSR1 → bit 0
** - SIGUSR2 → bit 1
** After 8 bits → print character.
** If '\0' → finish message.
** Sends ACK after each bit.
*/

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

/*
** main()
** ------
** Entry point of the server.
** - display PID
** - setup signal handlers
** - wait indefinitely for signals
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
