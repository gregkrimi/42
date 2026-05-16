#include "minishell.h"
/*
** prepare_simple_command() expand et gere heredoc/commande vide.
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["echo", "\"$USER\"", NULL]
**   cmd->redirs = [R_OUT, "$FILE"] -> NULL
**
**   expand(cmd, shell)
**     cmd->args devient ["echo", "krimi", NULL]
**
**   expand_redirs(cmd, shell)
**     redir->file devient "out"
**
**   prepare_heredocs(cmd, shell)
**     retourne 0 s'il n'y a pas d'erreur heredoc
**
**   cmd->args[0] existe:
**     la fonction retourne 0, l'execution peut continuer
**
**   avec cmd->args = NULL et cmd->redirs = [R_OUT, "out"]:
**     execute_empty_command applique la redirection, puis retourne 1.
*/
/*
** LOGIQUE DE LA FONCTION prepare_simple_command()
**
** Role: preparer une commande sans pipe avant execution.
** Elle expanse args/redirs, prepare les heredocs, puis gere le cas sans
** args.
** Pourquoi: une ligne comme > out n a pas de programme mais doit quand meme
** creer le fichier.
** Exemple: echo "$USER" > out est transforme avant fork ou builtin.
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
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["cd", "..", NULL]
**
**   save_std_fds remplit saved_stdin et saved_stdout
**     ils gardent une copie du terminal
**
**   apply_redirections_builtin(cmd)
**     applique les redirections eventuelles dans le parent
**
**   execute_builtin(cmd, shell)
**     ft_cd change vraiment le repertoire du minishell
**
**   restore_std_fds(saved_stdin, saved_stdout)
**     stdin/stdout reviennent sur le terminal
*/
/*
** LOGIQUE DE LA FONCTION execute_builtin_parent()
**
** Role: executer un builtin simple dans le processus parent.
** Pourquoi: cd, export, unset et exit doivent modifier le minishell lui-
** meme.
** La fonction sauvegarde stdin/stdout pour que les redirections ne cassent
** pas le prompt.
** Exemple: cd .. doit changer le dossier du shell, pas celui d un enfant qui
** disparait.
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
** Exemple complet avec l'evolution des variables :
**   pid = child de /bin/ls
**   path = "/bin/ls"
**
**   waitpid(pid, &status, 0)
**     status recoit le resultat brut du child
**
**   setup_signals()
**     remet les signaux du prompt
**
**   set_exit_from_status(shell, status)
**     shell->exit_code devient le vrai code retour
**
**   free(path)
**     libere le chemin trouve par find_path
*/
/*
** LOGIQUE DE LA FONCTION wait_external_command()
**
** Role: attendre une commande externe lancee par fork.
** Pourquoi: le parent doit recuperer le code retour ou le signal du child.
** La fonction restaure aussi les signaux du prompt apres waitpid.
** Exemple: sleep 10 puis Ctrl-C donne $? = 130.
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
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["ls", "-l", NULL]
**   path = "/bin/ls"
**
**   setup_parent_wait_signals()
**     le parent ignore certains signaux pendant l'attente
**
**   pid = fork()
**     dans le child, pid vaut 0
**     dans le parent, pid vaut l'id du child
**
**   child:
**     applique les redirections puis execve(path, cmd->args, shell->env)
**
**   parent:
**     wait_external_command attend le child et libere path
*/
/*
** LOGIQUE DE LA FONCTION start_external_command()
**
** Role: lancer une commande externe simple.
** Le parent fork, le child applique redirections puis execve.
** Pourquoi: execve remplace le processus courant; on le fait donc dans un
** enfant.
** Exemple: ls est lance dans un child, le minishell parent continue ensuite.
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
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["ls", NULL]
**
**   prepare_simple_command(cmd, shell)
**     expanse args/redirs et prepare les heredocs
**
**   is_builtin("ls")
**     retourne 0, donc on cherche un executable
**
**   path = find_path("ls", shell)
**     path peut devenir "/bin/ls"
**
**   start_external_command(cmd, shell, path)
**     fork puis execve dans le child
**
**   avec cmd->args = ["cd", "..", NULL]:
**     is_builtin retourne 1 et execute_builtin_parent est appelee.
*/
/*
** LOGIQUE DE LA FONCTION execute()
**
** Role: executer une commande sans pipe.
** Elle prepare la commande, gere builtin parent, cherche PATH, puis lance
** fork/execve.
** Pourquoi: les builtins et les executables n ont pas le meme mode d
** execution.
** Exemple: cd passe par builtin parent, /bin/ls passe par
** start_external_command.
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
