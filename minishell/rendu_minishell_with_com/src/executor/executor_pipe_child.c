#include "minishell.h"
/*
** setup_pipe_child_fds() branche stdin/stdout du child sur les pipes.
**
** Exemple complet avec l'evolution des variables :
**   pour la commande "wc" dans "echo hi | wc":
**     prev_fd = fd de lecture du pipe precedent
**     cmd->next = NULL
**
**   prev_fd != -1:
**     dup2(prev_fd, 0) branche stdin sur le pipe
**     close(prev_fd) ferme l'ancien fd
**
**   cmd->next est NULL:
**     stdout reste le stdout normal
**
**   pour "echo" au debut du pipeline:
**     prev_fd = -1, cmd->next existe
**     dup2(fd[1], 1) branche stdout vers le pipe
*/
/*
** LOGIQUE DE LA FONCTION setup_pipe_child_fds()
**
** Role: brancher stdin/stdout du child sur les pipes.
** prev_fd devient stdin si la commande a une commande avant elle.
** fd[1] devient stdout si la commande a une commande apres elle.
** Exemple: dans echo | wc, stdout de echo va vers le pipe, stdin de wc lit
** le pipe.
*/
static void	setup_pipe_child_fds(t_cmd *cmd, int prev_fd, int fd[2])
{
	if (prev_fd != -1)
	{
		dup2(prev_fd, 0);
		close(prev_fd);
	}
	if (cmd->next)
	{
		close(fd[0]);
		dup2(fd[1], 1);
		close(fd[1]);
	}
}

/*
** execute_external_pipe_cmd() lance une commande externe dans le pipe child.
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["wc", "-l", NULL]
**
**   path = find_path("wc", shell)
**     path peut devenir "/usr/bin/wc"
**
**   si path vaut NULL:
**     affiche command not found
**     exit(127)
**
**   execve(path, cmd->args, shell->env)
**     remplace le child par wc
**
**   si execve echoue:
**     perror, free(path), exit(126)
*/
/*
** LOGIQUE DE LA FONCTION execute_external_pipe_cmd()
**
** Role: lancer une commande externe depuis un child de pipeline.
** Pourquoi: dans un pipeline, meme une commande externe doit chercher son
** PATH puis execve.
** Si le chemin manque, le child sort avec 127.
** Exemple: wc dans echo hi | wc est resolu puis execve.
*/
static void	execute_external_pipe_cmd(t_cmd *cmd, t_shell *shell)
{
	char	*path;

	path = find_path(cmd->args[0], shell);
	if (!path)
	{
		print_command_not_found(cmd->args[0]);
		exit(127);
	}
	execve(path, cmd->args, shell->env);
	perror("minishell");
	free(path);
	exit(126);
}

/*
** execute_pipe_child() execute une commande dans un enfant de pipeline.
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["cat", NULL]
**   prev_fd = fd du pipe precedent
**
**   setup_child_signals()
**     le child garde les signaux classiques
**
**   setup_pipe_child_fds(cmd, prev_fd, fd)
**     stdin/stdout sont branches selon la position dans le pipeline
**
**   apply_redirections_child(cmd)
**     une redirection explicite peut remplacer le pipe
**
**   si cmd est builtin:
**     execute_builtin puis exit(shell->exit_code)
**
**   sinon:
**     execute_external_pipe_cmd cherche PATH puis execve
*/
/*
** LOGIQUE DE LA FONCTION execute_pipe_child()
**
** Role: executer une commande dans un enfant de pipeline.
** Ordre important: signaux child, pipes, redirections, puis builtin ou
** execve.
** Pourquoi: une redirection explicite doit pouvoir remplacer le pipe deja
** branche.
** Exemple: echo hi | cat < file lit file, pas le pipe.
*/
void	execute_pipe_child(t_cmd *cmd, t_shell *shell, int prev_fd, int fd[2])
{
	setup_child_signals();
	setup_pipe_child_fds(cmd, prev_fd, fd);
	if (apply_redirections_child(cmd))
		exit(1);
	if (!cmd->args || !cmd->args[0])
		exit(0);
	if (is_builtin(cmd->args[0]))
	{
		execute_builtin(cmd, shell);
		exit(shell->exit_code);
	}
	execute_external_pipe_cmd(cmd, shell);
}
