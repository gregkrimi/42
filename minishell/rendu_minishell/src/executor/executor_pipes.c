#include "minishell.h"
/*
** close_parent_pipe_fds() ferme les fd inutiles dans le parent.
**
** Exemple :
**   apres avoir fork echo hi | wc, le parent ferme l'ecriture du pipe.
*/
static void	close_parent_pipe_fds(int *prev_fd, int fd[2], t_cmd *cmd)
{
	if (*prev_fd != -1)
		close(*prev_fd);
	if (cmd->next)
	{
		close(fd[1]);
		*prev_fd = fd[0];
	}
}

/*
** prepare_pipeline() expand et prepare les heredocs d'un pipeline.
**
** Exemple :
**   cat << EOF | wc prepare le heredoc avant les forks du pipeline.
*/
static int	prepare_pipeline(t_cmd *cmds, t_shell *shell)
{
	expand_cmds(cmds, shell);
	if (prepare_heredocs(cmds, shell))
	{
		if (g_signal == SIGINT)
			shell->exit_code = 130;
		else
			shell->exit_code = 1;
		return (1);
	}
	setup_parent_wait_signals();
	return (0);
}

/*
** start_pipeline_command() cree pipe/fork pour une commande du pipeline.
**
** Exemple :
**   dans a | b | c, cree un pipe pour a et b, puis fork chaque commande.
*/
static int	start_pipeline_command(t_cmd *current, t_shell *shell,
		int *prev_fd, pid_t *last_pid)
{
	int		fd[2];
	pid_t	pid;

	if (current->next && pipe(fd) == -1)
	{
		perror("minishell: pipe");
		shell->exit_code = 1;
		return (0);
	}
	pid = fork();
	if (pid == -1)
	{
		perror("minishell: fork");
		shell->exit_code = 1;
		return (0);
	}
	if (pid == 0)
		execute_pipe_child(current, shell, *prev_fd, fd);
	*last_pid = pid;
	close_parent_pipe_fds(prev_fd, fd, current);
	return (1);
}

/*
** wait_pipeline() attend tous les enfants et garde le statut du dernier.
**
** Exemple :
**   false | true donne le code retour de true, donc 0.
*/
static void	wait_pipeline(pid_t last_pid, int started, t_shell *shell)
{
	pid_t	waited;
	int		status;

	while (started > 0)
	{
		waited = waitpid(-1, &status, 0);
		if (waited == last_pid)
		{
			if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
				ft_putstr_fd("\n", 1);
			else if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
				ft_putstr_fd("Quit (core dumped)\n", 2);
			set_exit_from_status(shell, status);
		}
		started--;
	}
}

/*
** execute_pipes() execute une liste de commandes reliees par des pipes.
**
** Exemple :
**   echo hello | wc -c lance deux enfants relies par un pipe.
*/
void	execute_pipes(t_cmd *cmds, t_shell *shell)
{
	t_cmd	*current;
	int		prev_fd;
	pid_t	last_pid;
	int		started;

	current = cmds;
	prev_fd = -1;
	last_pid = -1;
	started = 0;
	if (prepare_pipeline(cmds, shell))
		return ;
	while (current)
	{
		if (!start_pipeline_command(current, shell, &prev_fd, &last_pid))
			break ;
		started++;
		current = current->next;
	}
	wait_pipeline(last_pid, started, shell);
	setup_signals();
}
