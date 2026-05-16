#include "minishell.h"
/*
** prepare_heredocs() prepare tous les heredocs avant les forks.
**
** Exemple complet avec l'evolution des variables :
**   cmds = cmd1 -> cmd2 -> NULL
**   cmd1->redirs = [R_HEREDOC, "EOF"] -> NULL
**
**   current = cmd1
**   redir = current->redirs
**
**   redir->type == R_HEREDOC:
**     fd = handle_heredoc("EOF", shell, redir->heredoc_expand)
**     redir->heredoc_fd devient fd
**
**   redir avance, puis current avance sur cmd2
**
**   return (0)
**     tous les heredocs sont prets avant les forks
*/
/*
** LOGIQUE DE LA FONCTION prepare_heredocs()
**
** Role: preparer tous les heredocs avant l execution.
** Pourquoi: bash lit les heredocs avant de lancer les commandes du pipeline.
** Chaque heredoc remplit redir->heredoc_fd avec un fd lisible.
** Exemple: cat << EOF | wc lit EOF avant de forker cat et wc.
*/
int	prepare_heredocs(t_cmd *cmds, t_shell *shell)
{
	t_cmd	*current;
	t_redir	*redir;
	int		fd;

	current = cmds;
	while (current)
	{
		redir = current->redirs;
		while (redir)
		{
			if (redir->type == R_HEREDOC)
			{
				fd = handle_heredoc(redir->file, shell,
						redir->heredoc_expand);
				if (fd == -1)
					return (1);
				redir->heredoc_fd = fd;
			}
			redir = redir->next;
		}
		current = current->next;
	}
	return (0);
}

/*
** fork_heredoc_writer() lance le child qui remplit le pipe heredoc.
**
** Exemple complet avec l'evolution des variables :
**   fd[0] = lecture du pipe heredoc
**   fd[1] = ecriture du pipe heredoc
**   delimiter = "EOF"
**
**   pid = fork()
**     parent: pid vaut l'id du child
**     child: pid vaut 0
**
**   child:
**     close(fd[0]) ferme le cote lecture
**     write_heredoc_lines ecrit les lignes dans fd[1]
**
**   parent:
**     retourne pid pour pouvoir attendre le child
*/
/*
** LOGIQUE DE LA FONCTION fork_heredoc_writer()
**
** Role: creer un enfant qui lit les lignes du heredoc.
** Pourquoi: Ctrl-C pendant heredoc doit interrompre la lecture sans tuer le
** minishell parent.
** Le child ecrit le contenu dans fd[1], le parent gardera fd[0].
** Exemple: pendant cat << EOF, le child gere le prompt >.
*/
static pid_t	fork_heredoc_writer(int fd[2], char *delimiter,
		t_shell *shell, int expand)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		perror("minishell: fork");
		close(fd[0]);
		close(fd[1]);
		return (-1);
	}
	if (pid == 0)
	{
		setup_child_signals();
		close(fd[0]);
		write_heredoc_lines(fd[1], delimiter, shell, expand);
	}
	return (pid);
}

/*
** wait_heredoc_writer() attend le child heredoc et retourne le fd lecture.
**
** Exemple complet avec l'evolution des variables :
**   pid = child heredoc
**   read_fd = fd[0] du pipe
**
**   waitpid(pid, &status, 0)
**     status recoit le resultat du child
**
**   si le child meurt par SIGINT:
**     affiche une ligne vide
**     g_signal = SIGINT
**     close(read_fd)
**     retourne -1
**
**   sinon:
**     retourne read_fd pour que la commande lise le heredoc
*/
/*
** LOGIQUE DE LA FONCTION wait_heredoc_writer()
**
** Role: attendre le child heredoc et retourner le fd de lecture.
** Pourquoi: si Ctrl-C arrive, il faut fermer le fd et signaler l
** interruption.
** La fonction remet ensuite les signaux du prompt.
** Exemple: Ctrl-C dans un heredoc mettra $? a 130 via g_signal.
*/
static int	wait_heredoc_writer(pid_t pid, int read_fd)
{
	int	status;

	setup_parent_wait_signals();
	waitpid(pid, &status, 0);
	setup_signals();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		ft_putstr_fd("\n", 1);
		g_signal = SIGINT;
		close(read_fd);
		return (-1);
	}
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
	{
		close(read_fd);
		return (-1);
	}
	return (read_fd);
}

/*
** handle_heredoc() lit un heredoc dans un pipe et retourne son fd lecture.
**
** Exemple complet avec l'evolution des variables :
**   delimiter = "EOF"
**   expand = 1
**
**   pipe(fd)
**     fd[0] = lecture, fd[1] = ecriture
**
**   pid = fork_heredoc_writer(fd, delimiter, shell, expand)
**     le child remplit fd[1]
**
**   parent:
**     close(fd[1]) ferme le cote ecriture
**     wait_heredoc_writer(pid, fd[0]) retourne fd[0] ou -1
*/
/*
** LOGIQUE DE LA FONCTION handle_heredoc()
**
** Role: creer le pipe heredoc, forker le writer, puis retourner fd[0].
** Pourquoi: la commande finale doit lire le heredoc comme si c etait stdin.
** expand indique si $VAR doit etre interprete dans les lignes tapees.
** Exemple: cat << EOF recoit un fd contenant tout ce qui a ete tape avant
** EOF.
*/
int	handle_heredoc(char *delimiter, t_shell *shell, int expand)
{
	int		fd[2];
	pid_t	pid;

	if (pipe(fd) == -1)
	{
		perror("minishell: pipe");
		return (-1);
	}
	pid = fork_heredoc_writer(fd, delimiter, shell, expand);
	if (pid == -1)
		return (-1);
	close(fd[1]);
	return (wait_heredoc_writer(pid, fd[0]));
}
