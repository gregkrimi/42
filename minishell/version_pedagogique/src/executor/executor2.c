#include "minishell.h"

/*
** is_builtin() verifie si le nom de commande correspond a un builtin.
**
** Pourquoi cette fonction existe ?
** Les builtins ne se lancent pas toujours avec execve().
** Certains doivent modifier l'etat du shell parent :
**   - cd change le repertoire courant
**   - export/unset modifient shell->env
**   - exit quitte le shell
**
** Exemple :
**   is_builtin("echo") -> 1
**   is_builtin("ls")   -> 0
**
** Important :
**   Dans un pipeline, meme les builtins tournent dans un enfant.
**   Mais on a quand meme besoin de les reconnaitre pour appeler execute_builtin().
*/
int	is_builtin(char *name)
{
	if (!name)
		return (0);
	// Protection : si la commande est vide, ce n'est pas un builtin.
	if (ft_strncmp(name, "pwd", 4) == 0)
		return (1);
	if (ft_strncmp(name, "cd", 3) == 0)
		return (1);
	if (ft_strncmp(name, "exit", 5) == 0)
		return (1);
	if (ft_strncmp(name, "unset", 6) == 0)
		return (1);
	if (ft_strncmp(name, "export", 7) == 0)
		return (1);
	if (ft_strncmp(name, "env", 4) == 0)
		return (1);
	if (ft_strncmp(name, "echo", 5) == 0)
		return (1);
	return (0);
	// Si aucun nom ne correspond, ce sera une commande externe.
}

/*
** Lance le builtin deja reconnu par is_builtin().
**
** Cette fonction centralise les builtins pour eviter de dupliquer le meme
** gros bloc dans execute(). Elle met aussi shell->exit_code a jour, car $?
** doit toujours refleter le resultat de la derniere commande lancee.
*/
void execute_builtin(t_cmd *cmd, t_shell *shell)
{
	unsigned int	i;

	if (ft_strncmp(cmd->args[0], "pwd", 4) == 0)
	{
		ft_pwd();  /* affiche le répertoire courant */
		/* Le builtin a reussi: $? doit redevenir 0. */
		shell->exit_code = 0;
		return ;
	}
	else if (ft_strncmp(cmd->args[0], "cd", 3) == 0)
	{
		/* cd peut echouer, donc ft_cd retourne directement le code pour $?. */
		shell->exit_code = ft_cd(cmd, shell);
		// On passe shell parce que cd doit update PWD et OLDPWD.
		return ;
	}
	else if (ft_strncmp(cmd->args[0], "exit", 5) == 0)
	{
		ft_exit(cmd, shell);
		// ft_exit ne revient pas : il appelle exit().
		return ;
	}
	else if (ft_strncmp(cmd->args[0], "unset", 6) == 0)
	{
		i = 1;
		// args[0] = "unset", donc on commence aux vrais noms de variables.
		shell->exit_code = 0;
		// On part du principe que tout va bien.
		// Si un seul argument est invalide, on passera $? a 1.
		while (cmd->args[i])
		{
			if (ft_unset(shell, cmd->args[i]))
				shell->exit_code = 1;
			// ft_unset retourne 1 si le nom est invalide.
			// Exemple : unset 1BAD doit mettre $? a 1.
			// On continue quand meme avec les arguments suivants.
			i++;
		}
		return ;
	}
	else if (ft_strncmp(cmd->args[0], "export", 7) == 0)
	{
		if (!cmd->args[1])
		{
			ft_export_print(shell);
			shell->exit_code = 0;
			return ;
		}
		i = 1;
		shell->exit_code = 0;
		// On part du principe que tout va bien.
		// Si un export echoue, on mettra exit_code a 1.
		while (cmd->args[i])
		{
			if (ft_export(shell, cmd->args[i]))
				shell->exit_code = 1;
			// Meme si un argument est invalide, on continue avec les suivants.
			// Exemple :
			//   export 1BAD=ko GOOD=ok
			// Bash refuse 1BAD mais exporte quand meme GOOD.
			i++;
		}
		return ;
	}
	else if (ft_strncmp(cmd->args[0], "env", 4) == 0)
	{
		if (cmd->args[1])
		{
			ft_putstr_fd("minishell: env: too many arguments\n", 2);
			// Le sujet demande env sans options et sans arguments.
			// Donc si args[1] existe, l'utilisateur a donne quelque chose apres "env".
			// Exemple :
			//   env foo
			// Ici "foo" est interdit.
			shell->exit_code = 1;
			return ;
		}
		ft_env(shell);  /* affiche toutes les variables d'environnement */
		shell->exit_code = 0;
		return ;
	}
	else if (ft_strncmp(cmd->args[0], "echo", 5) == 0)
	{
		ft_echo(cmd);
		shell->exit_code = 0;
		return ;
	}
}
