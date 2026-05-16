#include "minishell.h"
/*
** close_parent_pipe_fds() ferme les fd inutiles dans le parent.
**
** Exemple complet avec l'evolution des variables :
**   pipeline: echo hi | wc
**   *prev_fd = -1 pour la premiere commande
**   fd[0] = lecture du pipe, fd[1] = ecriture du pipe
**   cmd->next existe
**
**   *prev_fd != -1 est faux:
**     rien a fermer cote ancien pipe
**
**   close(fd[1])
**     le parent ne garde pas le cote ecriture
**
**   *prev_fd = fd[0]
**     la commande suivante lira depuis ce fd
*/
/*
** LOGIQUE DE LA FONCTION close_parent_pipe_fds()
**
** Role: fermer les fd de pipe inutiles dans le parent.
** Pourquoi: si le parent garde une ecriture ouverte, le lecteur peut
** attendre indefiniment EOF.
** La fonction conserve seulement le fd de lecture necessaire a la commande
** suivante.
** Exemple: apres fork de echo dans echo | wc, le parent ferme fd[1].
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
** Exemple complet avec l'evolution des variables :
**   cmds = cmd1 -> cmd2 -> NULL
**
**   expand_cmds(cmds, shell)
**     expanse les args/redirs de chaque commande
**
**   prepare_heredocs(cmds, shell)
**     lit tous les heredocs avant les forks
**
**   si Ctrl-C arrive dans un heredoc:
**     g_signal vaut SIGINT
**     shell->exit_code devient 130
**     la fonction retourne 1
**
**   sinon:
**     setup_parent_wait_signals()
**     retourne 0
*/
/*
** LOGIQUE DE LA FONCTION prepare_pipeline()
**
** Role: preparer un pipeline entier avant les forks.
** Pourquoi: expansions et heredocs doivent etre prets avant que plusieurs
** enfants tournent.
** Elle met aussi le parent en mode attente de child cote signaux.
** Exemple: cat << EOF | wc lit le heredoc avant de lancer cat et wc.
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
** Exemple complet avec l'evolution des variables :
**   current = cmd1 dans "echo hi | wc"
**   *prev_fd = -1
**
**   current->next existe:
**     pipe(fd) cree fd[0] lecture et fd[1] ecriture
**
**   pid = fork()
**     child: execute_pipe_child(current, shell, *prev_fd, fd)
**     parent: *last_pid = pid
**
**   close_parent_pipe_fds(prev_fd, fd, current)
**     ferme fd[1] dans le parent
**     *prev_fd devient fd[0] pour la commande suivante
*/
/*
** LOGIQUE DE LA FONCTION start_pipeline_command()
**
** Role: creer le pipe necessaire puis fork une commande du pipeline.
** Pourquoi: chaque commande doit tourner dans son propre child pour partager
** les flux par pipe.
** last_pid garde la derniere commande, car son status devient $? du
** pipeline.
** Exemple: a | b | c fork trois enfants et le status de c est garde.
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
** Exemple complet avec l'evolution des variables :
**   last_pid = pid de la derniere commande
**   started = 2 pour "false | true"
**
**   premier waitpid:
**     waited peut etre le pid de false
**     si waited != last_pid, on ne change pas shell->exit_code
**     started devient 1
**
**   deuxieme waitpid:
**     waited == last_pid
**     set_exit_from_status met shell->exit_code au statut de true
**     started devient 0
**
**   resultat:
**     $? vaut le code retour de la derniere commande du pipeline
*/
/*
** LOGIQUE DE LA FONCTION wait_pipeline()
**
** Role: attendre tous les enfants d un pipeline.
** Pourquoi: il faut nettoyer tous les processes, mais $? doit etre celui de
** la derniere commande.
** La fonction affiche aussi les messages de signaux pour le dernier process.
** Exemple: false | true donne $? = 0.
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
** Exemple complet avec l'evolution des variables :
**   cmds = cmd1("echo") -> cmd2("wc") -> NULL
**
**   current = cmds
**   prev_fd = -1
**   last_pid = -1
**   started = 0
**
**   premier tour:
**     start_pipeline_command fork echo
**     started devient 1
**     current passe a cmd2
**
**   deuxieme tour:
**     start_pipeline_command fork wc
**     last_pid devient le pid de wc
**     started devient 2
**
**   wait_pipeline(last_pid, started, shell)
**     attend les deux enfants et garde le statut de wc
*/
/*
** LOGIQUE DE LA FONCTION execute_pipes()
**
** Role: executer une liste de commandes reliees par |.
** Elle prepare, fork chaque commande, connecte les fd, attend tous les
** enfants.
** Pourquoi: un pipeline necessite plusieurs processus et des pipes entre
** eux.
** Exemple: echo hello | wc -c lance echo et wc dans deux enfants.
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
