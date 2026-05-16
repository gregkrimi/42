#include "minishell.h"
/*
** prepare_simple_command() expand et gere heredoc/commande vide.
**
** Exemple :
**   > out n'a pas d'args, mais la redirection doit quand meme etre faite.
*/
static int	prepare_simple_command(t_cmd *cmd, t_shell *shell)
{
	expand(cmd, shell);
	expand_redirs(cmd, shell);
	if (prepare_heredocs(cmd, shell))
	{
		if (g_signal == SIGINT)
			shell->exit_code = 130;
		else
			shell->exit_code = 1;
		return (1);
	}
	if (!cmd->args || !cmd->args[0])
	{
		if (cmd->redirs)
			execute_empty_command(cmd, shell);
		return (1);
	}
	return (0);
}

/*
** execute_builtin_parent() execute un builtin simple dans le parent.
**
** Exemple :
**   cd .. doit s'executer dans le parent pour changer le shell courant.
*/
static int	execute_builtin_parent(t_cmd *cmd, t_shell *shell)
{
	int	saved_stdout;
	int	saved_stdin;

	if (save_std_fds(&saved_stdin, &saved_stdout))
	{
		shell->exit_code = 1;
		return (1);
	}
	if (apply_redirections_builtin(cmd))
	{
		restore_std_fds(saved_stdin, saved_stdout);
		shell->exit_code = 1;
		return (1);
	}
	if (ft_strncmp(cmd->args[0], "exit", 5) == 0)
	{
		restore_std_fds(saved_stdin, saved_stdout);
		ft_exit(cmd, shell);
		return (1);
	}
	execute_builtin(cmd, shell);
	restore_std_fds(saved_stdin, saved_stdout);
	return (1);
}

/*
** wait_external_command() attend une commande externe et libere son path.
**
** Exemple :
**   attend le child de /bin/ls et met shell->exit_code a son statut.
*/
static void	wait_external_command(pid_t pid, t_shell *shell, char *path)
{
	int	status;

	waitpid(pid, &status, 0);
	setup_signals();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
		ft_putstr_fd("\n", 1);
	else if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
		ft_putstr_fd("Quit (core dumped)\n", 2);
	set_exit_from_status(shell, status);
	free(path);
}

/*
** start_external_command() fork puis lance execve dans l'enfant.
**
** Exemple :
**   pour /bin/ls, le parent fork et l'enfant fait execve().
*/
static void	start_external_command(t_cmd *cmd, t_shell *shell, char *path)
{
	pid_t	pid;

	setup_parent_wait_signals();
	pid = fork();
	if (pid == -1)
	{
		perror("minishell: fork");
		setup_signals();
		free(path);
		shell->exit_code = 1;
		return ;
	}
	if (pid == 0)
	{
		setup_child_signals();
		if (apply_redirections_child(cmd))
			exit(1);
		execve(path, cmd->args, shell->env);
		perror("minishell");
		free(path);
		exit(126);
	}
	wait_external_command(pid, shell, path);
}

/*
** execute() lance une commande simple, sans pipe.
**
** Exemple :
**   echo hi est execute ici.
**   echo hi | wc passe plutot par execute_pipes().
*/
void	execute(t_cmd *cmd, t_shell *shell)
{
	char	*path;

	if (!cmd)
		return ;
	if (prepare_simple_command(cmd, shell))
		return ;
	if (is_builtin(cmd->args[0]))
	{
		execute_builtin_parent(cmd, shell);
		return ;
	}
	path = find_path(cmd->args[0], shell);
	if (!path)
	{
		print_command_not_found(cmd->args[0]);
		shell->exit_code = 127;
		return ;
	}
	start_external_command(cmd, shell, path);
}
