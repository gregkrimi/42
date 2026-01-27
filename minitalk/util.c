#include "minitalk.h"

void	ft_add_new_client_to_queue(pid_t *queue, int *size, int capacity, pid_t new_client)
{
	int	i;

	if (!queue || !size || capacity == 0)
	return ;
	if (*size  >= capacity)
		return ((void)write(1, "Queue is full retry after !\n", 28));
	
	i = 0;
	i = *size;
	if (ft_find_pid(queue, *size, new_client) == false)
	{
		queue[i] = new_client;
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
	int 	i;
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

void	Signal(int signo, void *handler, bool use_signinfo)
{
	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));

	if (use_signinfo)
	{
		sa.sa_flags = SA_SIGINFO; // activer le mode full infos
		sa.sa_sigaction = handler; // dis au noyau quelle fonction appeler avec les fulls infos
	}
	else
	{
		sa.sa_handler = handler; // si on active pas le mode full info , appelle cette fonction (chat gpt m a dit que c est poas bon de faire ca car ma fonction handler attends 3 arguments et que la il va envoyer 1 seul et je peux pas avoir plusioeurs fonction avec le meme nom)
	}
	// mask sert a bloquer les signaux, interet : laisser handler faire ce au il a a faire avant d etre rappeler.
	sigemptyset(&sa.sa_mask); // cree une liste de signqux a bloquer et la met vide au debut
	sigaddset(&sa.sa_mask, SIGUSR1); // bloque les signqux SIGURSR1
	sigaddset(&sa.sa_mask, SIGUSR2); // bloque les signqux SIGURSR2

	if (sigaction(signo, &sa, NULL) < 0) // envoi au noyau mes regles et si il refuse mes regles affiche une erreure
	{
    	write(2, "sigaction failed\n", 17);
    	exit(EXIT_FAILURE);
	}
}
