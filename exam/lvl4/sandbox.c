/*
** Assignment name  : sandbox
** Expected files   : sandbox.c
** Allowed functions: fork, waitpid, exit, alarm, sigaction, kill, printf,
**                    strsignal, errno, sigaddset, sigemptyset, sigfillset,
**                    sigdelset, sigismember
**
** Write the following function:
**
** #include <stdbool.h>
** int sandbox(void (*f)(void), unsigned int timeout, bool verbose);
**
** This function must test if f is a nice function or a bad function.
**
** Return:
** 1  if f is nice
** 0  if f is bad
** -1 in case of an error in sandbox itself
**
** A function is bad if:
** - it is terminated or stopped by a signal
** - it exits with any exit code other than 0
** - it times out
**
** If verbose is true, print the appropriate message:
** "Nice function!\n"
** "Bad function: exited with code <exit_code>\n"
** "Bad function: <signal description>\n"
** "Bad function: timed out after <timeout> seconds\n"
**
** You must not leak processes, even zombies.
*/

#include <stdbool.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

static volatile sig_atomic_t	g_timeout;

/*
** The signal handler must stay very small.
** It only marks that SIGALRM happened.
*/
static void	alarm_handler(int sig)
{
	(void)sig;
	g_timeout = 1;
}

/*
** waitpid can be interrupted by SIGALRM.
** This helper waits until the child really disappears, so we do not
** leave a zombie process after killing it.
*/
static int	wait_child(pid_t pid, int *status)
{
	int	ret;

	ret = waitpid(pid, status, 0);
	while (ret == -1 && errno == EINTR)
		ret = waitpid(pid, status, 0);
	return (ret);
}

int	sandbox(void (*f)(void), unsigned int timeout, bool verbose)
{
	struct sigaction	sa;
	pid_t				pid;
	int					status;
	int					ret;

	if (!f)
		return (-1);
	g_timeout = 0;
	if (sigemptyset(&sa.sa_mask) == -1)
		return (-1);
	sa.sa_handler = alarm_handler;
	sa.sa_flags = 0;
	if (sigaction(SIGALRM, &sa, NULL) == -1)
		return (-1);
	pid = fork();
	if (pid == -1)
		return (-1);
	if (pid == 0)
	{
		/*
		** _exit is not allowed here.
		** Closing stdout/stderr avoids duplicated buffered printf output
		** when the child exits.
		*/
		close(1);
		close(2);
		f();
		exit(0);
	}

	/*
	** Parent:
	** alarm(timeout) will send SIGALRM to this process after timeout seconds.
	** If waitpid is interrupted by this alarm, the child is too slow.
	*/
	alarm(timeout);
	ret = waitpid(pid, &status, WUNTRACED);
	if (ret == -1 && errno == EINTR && g_timeout)
	{
		kill(pid, SIGKILL);
		alarm(0);
		if (wait_child(pid, &status) == -1)
			return (-1);
		if (verbose)
			printf("Bad function: timed out after %u seconds\n", timeout);
		return (0);
	}
	alarm(0);
	if (ret == -1)
		return (-1);

	/*
	** If the child was stopped, it is still alive.
	** We must kill it, then wait again to avoid leaking a process.
	*/
	if (WIFSTOPPED(status))
	{
		if (verbose)
			printf("Bad function: %s\n", strsignal(WSTOPSIG(status)));
		kill(pid, SIGKILL);
		if (wait_child(pid, &status) == -1)
			return (-1);
		return (0);
	}
	if (WIFSIGNALED(status))
	{
		if (verbose)
			printf("Bad function: %s\n", strsignal(WTERMSIG(status)));
		return (0);
	}
	if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
	{
		if (verbose)
			printf("Nice function!\n");
		return (1);
	}
	if (WIFEXITED(status))
	{
		if (verbose)
			printf("Bad function: exited with code %d\n", WEXITSTATUS(status));
		return (0);
	}
	return (-1);
}

/*
** TEST MAIN:
** A supprimer ou commenter avant de rendre a l'exam.
*/
void	nice_function(void)
{
}

void	bad_exit_function(void)
{
	exit(42);
}

void	timeout_function(void)
{
	while (1)
		;
}

int	main(void)
{
	sandbox(nice_function, 1, true);
	sandbox(bad_exit_function, 1, true);
	sandbox(timeout_function, 1, true);
	return (0);
}
