/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:21:54 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/03 13:23:36 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# define QSIZE 64
# define _DEFAULT_SOURCE // to use usleep

# include "ft_printf/ft_printf.h"
# include <limits.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <unistd.h>

typedef struct s_state
{
	unsigned char	current_char;
	int				bit;
	pid_t			client;
	pid_t			queue[QSIZE];
	int				size;
	int				server_state;
}					t_state;

enum
{
	ready,
	busy,
};
pid_t				ft_pop(pid_t *queue, int *size);
bool				ft_find_pid(pid_t *queue, int size, pid_t new_client);
void				ft_signal(int signo, void *handler, bool use_signinfo);
void				ft_add_new_client_to_queue(pid_t *q, int *size, int cap,
						pid_t n_c);
#endif