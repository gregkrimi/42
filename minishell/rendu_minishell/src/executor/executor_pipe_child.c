#include "minishell.h"
/*
** setup_pipe_child_fds() branche stdin/stdout du child sur les pipes.
**
** Exemple :
**   dans echo hi | wc, wc recoit prev_fd sur stdin.
**   echo envoie stdout vers fd[1].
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
** Exemple :
**   pour "wc -l", cherche wc dans PATH puis lance execve().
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
** Exemple :
**   dans echo hi | grep h, chaque cote du pipe passe par cette fonction.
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
