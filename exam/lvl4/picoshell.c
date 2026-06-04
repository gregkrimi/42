/*
** Assignment name: picoshell
** Expected files:  picoshell.c
** Allowed functions: close, fork, wait, exit, execvp, dup2, pipe
**
** Write the following function:
**
** int picoshell(char **cmds[]);
**
** The goal of this function is to execute a pipeline.
** It must execute each command of cmds and connect the output of one
** command to the input of the next command, like a shell.
**
** cmds contains a NULL-terminated list of valid commands.
** Each row of cmds is an argv array directly usable by execvp.
** The first argument of each command is the command name or path.
**
** If any error occurs, the function must return 1 after closing all
** open file descriptors. Otherwise, it must wait for all child processes
** and return 0.
**
** Examples:
** ./picoshell /bin/ls "|" /usr/bin/grep picoshell
** ./picoshell echo 'squalala' "|" cat "|" sed 's/a/b/g'
*/

#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

/*
** picoshell recoit un tableau de commandes deja decoupe comme ceci :
**
** cmds[0] = {"ls", "-l", NULL}
** cmds[1] = {"grep", "pico", NULL}
** cmds[2] = {"wc", "-l", NULL}
** cmds[3] = NULL
**
** Le but est de faire :
** ls -l | grep pico | wc -l
*/
int	picoshell(char **cmds[])
{
	int	i;
	int	prev_fd;
	int	fd[2];
	int	pid;
	int	children;
	int	status;
	int	ret;

	i = 0;
	prev_fd = -1;   /* lecture du pipe precedent, -1 si aucun */
	children = 0;   /* nombre de processus enfants a attendre */
	ret = 0;
	while (cmds[i])
	{
		fd[0] = -1;
		fd[1] = -1;

		/*
		** Si ce n'est pas la derniere commande, on cree un pipe.
		** fd[1] = cote ecriture  -> stdout de la commande actuelle
		** fd[0] = cote lecture   -> stdin de la commande suivante
		*/
		if (cmds[i + 1] && pipe(fd) == -1)
		{
			if (prev_fd != -1)
				close(prev_fd);
			while (children-- > 0)
				wait(NULL);
			return (1);
		}

		pid = fork();
		if (pid == -1)
		{
			if (prev_fd != -1)
				close(prev_fd);
			if (fd[0] != -1)
				close(fd[0]);
			if (fd[1] != -1)
				close(fd[1]);
			while (children-- > 0)
				wait(NULL);
			return (1);
		}

		if (pid == 0)
		{
			/*
			** Enfant :
			** - si une commande avant nous a cree un pipe,
			**   notre stdin doit lire depuis prev_fd.
			*/
			if (prev_fd != -1)
			{
				if (dup2(prev_fd, 0) == -1)
					exit(1);
				close(prev_fd);
			}

			/*
			** - si une commande vient apres nous,
			**   notre stdout doit ecrire dans le pipe actuel.
			*/
			if (cmds[i + 1])
			{
				close(fd[0]);
				if (dup2(fd[1], 1) == -1)
					exit(1);
				close(fd[1]);
			}

			/*
			** execvp remplace l'enfant par la commande.
			** Si execvp revient, c'est qu'il y a eu une erreur.
			*/
			execvp(cmds[i][0], cmds[i]);
			exit(1);
		}

		/*
		** Parent :
		** Il ne garde que le fd utile pour la prochaine commande.
		** Fermer les fds inutiles est indispensable, sinon un pipe
		** peut rester ouvert et les commandes peuvent attendre sans fin.
		*/
		children++;
		if (prev_fd != -1)
			close(prev_fd);
		if (cmds[i + 1])
		{
			close(fd[1]);
			prev_fd = fd[0];
		}
		i++;
	}

	/*
	** On attend tous les enfants.
	** status != 0 permet de retourner 1 si une commande/exec a echoue.
	*/
	while (children-- > 0)
	{
		if (wait(&status) == -1)
			ret = 1;
		else if (status != 0)
			ret = 1;
	}
	return (ret);
}

/*
** TEST MAIN:
** A supprimer ou commenter avant de rendre a l'exam.
*/
int	main(void)
{
	char	*cmd1[] = {"echo", "hello", NULL};
	char	*cmd2[] = {"cat", NULL};
	char	**cmds[] = {cmd1, cmd2, NULL};

	return (picoshell(cmds));
}
