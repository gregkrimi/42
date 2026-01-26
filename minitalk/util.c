#include "minitalk.h"
#include <string.h>

pid_t	ft_pop(pid_t *queue, int size)
{
	size_t 	i;
	pid_t	temp_client;

	if (size == 0)
		return (EXIT_FAILURE);
	else
	{
		i = 0;
		if (!queue[i + 1])
			return (queue[i]);
		else
		{
			temp_client = queue[i];
			return (temp_client);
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
