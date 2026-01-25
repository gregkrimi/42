#include "minitalk.h"

void	handler(int	signo, siginfo_t *info, void *more_info)
{
	(void)more_info;

	write (1, "hello", 5);
}

int main(void)
{
   pid_t pid;

	pid = getpid();
	printf("Serveur PID = %d\n", pid);
	Signal(SIGUSR1, handler, true);
	Signal(SIGUSR2, handler, true);

	while (1)
		pause();
    return EXIT_SUCCESS;
}