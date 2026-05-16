#include "minishell.h"
/*
** prepare_heredocs() prepare tous les heredocs avant les forks.
**
** Exemple :
**   cat << EOF | wc
**   lit le heredoc avant de lancer les enfants du pipeline.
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
** Exemple :
**   pour << EOF, le child lit les lignes et les ecrit dans fd[1].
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
** Exemple :
**   si Ctrl-C arrive pendant le heredoc, ferme read_fd et retourne -1.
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
** Exemple :
**   cat << EOF recoit un fd lisible contenant les lignes tapees.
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
