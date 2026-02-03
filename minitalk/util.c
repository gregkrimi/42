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

pid_t	ft_pop(pid_t *queue, int *size)
{
	int		i;
	pid_t	client0;

	if (!queue || !size || !*size || *size < 0)
		return (0);
	else
	{
		i = 0;
		if (*size == 1)
			return (queue[i]);
		else
		{
			*size -= 1;
			client0 = queue[i];
			while (i < *size)
			{
				queue[i] = queue[i + 1];
				i++;
			}
			return (client0);
		}
	}
}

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
