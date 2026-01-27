#ifndef MINITALK_H
# define MINITALK_H

#define qsize 64
#define _DEFAULT_SOURCE // to use usleep

#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdbool.h>
#include "ft_printf/ft_printf.h"
#include <limits.h>

typedef struct s_state
{
	unsigned char	c;
	int				bit;
	pid_t			client;
	pid_t			queue[qsize];
	int				size;
	int				server_state;
}	t_state;

enum
{
	ready,
	busy,
};
pid_t	ft_pop(pid_t *queue, int *size);
bool	ft_find_pid(pid_t *queue, int size, pid_t new_client);
void 	ft_signal(int, void *, bool);
void	ft_add_new_client_to_queue(pid_t *, int *, int , pid_t );
#endif