/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:24:06 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/03 13:24:07 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"
/*
** ft_add_new_client_to_queue()
** ----------------------------
** Add a client PID to the waiting queue.
**
** Rules:
** - ignore invalid inputs
** - refuse insert if queue is full
** - avoid duplicates (same PID already queued)
**
** On success, append PID at queue tail and increment *size.
*/

void	ft_add_new_client_to_queue(pid_t *q, int *size, int cap, pid_t n_c)
{
	int	i;

	if (!q || !size || cap == 0)
		return ;
	if (*size >= cap)
		return ((void)write(1, "Queue is full retry after !\n", 28));
	i = 0;
	i = *size;
	if (ft_find_pid(q, *size, n_c) == false)
	{
		q[i] = n_c;
		*size += 1;
	}
	else
		write (1, "Client is already in Queue\n", 27);
	return ;
}

/*
** ft_find_pid()
** -------------
** Linear search of a PID in queue[0..size-1].
**
** return: true  if found
**         false if not found (or invalid input)
*/

bool	ft_find_pid(pid_t *queue, int size, pid_t new_client)
{
	int	i;

	if (!queue || size <= 0)
		return (false);
	i = 0;
	while (i < size)
	{
		if (new_client == queue[i])
			return (true);
		i++;
	}
	return (false);
}

/*
** ft_pop()
** --------
** Pop first PID in FIFO order.
**
** Shifts remaining elements one slot to the left.
** Decrements *size when successful.
**
** return: popped PID, or 0 if queue is empty/invalid.
*/
pid_t	ft_pop(pid_t *queue, int *size)
{
	int		i;
	pid_t	client0;

	if (!queue || !size || *size <= 0)
		return (0);
	client0 = queue[0];
	i = 0;
	while (i < *size - 1)
	{
		queue[i] = queue[i + 1];
		i++;
	}
	*size -= 1;
	return (client0);
}

/*
** ft_signal()
** -----------
** Wrapper around sigaction():
** - install handler for one signal number
** - optional SA_SIGINFO mode
**   with SA_SIGINFO    : handler gets (signo, siginfo_t *, context) PID etc
**   without SA_SIGINFO : handler gets only (signo) only SIGUSR1 or 2
**   so you cannot read sender info like si_pid / si_uid.
** - block SIGUSR1 and SIGUSR2 while handler runs
** - sigaction(signo, &sa, NULL) asks the kernel to register this
**   handler for this signal in this process.
**   When a signal arrives, the kernel pauses normal execution,
**   runs the handler, then returns to interrupted code.
**
** This avoids re-entrant handling of these two signals in handler code.
** Program exits on sigaction failure.
*/
void	ft_signal(int signo, void *handler, bool use_signinfo)
{
	struct sigaction	sa;

	ft_memset(&sa, 0, sizeof(sa));
	if (use_signinfo)
	{
		sa.sa_flags = SA_SIGINFO;
		sa.sa_sigaction = handler;
	}
	else
	{
		sa.sa_handler = handler;
	}
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	if (sigaction(signo, &sa, NULL) < 0)
	{
		write(2, "sigaction failed\n", 17);
		exit(EXIT_FAILURE);
	}
}
