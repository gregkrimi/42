#include "minishell.h"
/*
** execute_basic_builtin() gere pwd, cd, exit et echo.
**
** Pourquoi ces builtins sont ici ?
** Ce sont les cas directs : une seule fonction a appeler, puis un
** exit_code simple a mettre a jour.
**
** cd et exit sont particuliers :
**   - cd doit modifier le processus parent
**   - exit peut quitter le minishell
**
** Exemple :
**   "pwd" affiche le dossier courant et met exit_code a 0.
**   "cd src" appelle ft_cd() car il doit modifier le parent.
*/
int	execute_basic_builtin(t_cmd *cmd, t_shell *shell)
{
	if (ft_strncmp(cmd->args[0], "pwd", 4) == 0)
	{
		ft_pwd();
		shell->exit_code = 0;
		return (1);
	}
	if (ft_strncmp(cmd->args[0], "cd", 3) == 0)
	{
		shell->exit_code = ft_cd(cmd, shell);
		return (1);
	}
	if (ft_strncmp(cmd->args[0], "exit", 5) == 0)
	{
		ft_exit(cmd, shell);
		return (1);
	}
	if (ft_strncmp(cmd->args[0], "echo", 5) == 0)
	{
		ft_echo(cmd);
		shell->exit_code = 0;
		return (1);
	}
	return (0);
}

/*
** execute_unset_builtin() applique unset sur tous ses arguments.
**
** Si un seul argument est invalide, on continue quand meme les suivants,
** mais le code retour final devient 1, comme dans bash.
**
** Exemple :
**   unset A B supprime A puis B de shell->env si elles existent.
*/
void	execute_unset_builtin(t_cmd *cmd, t_shell *shell)
{
	unsigned int	i;

	i = 1;
	shell->exit_code = 0;
	while (cmd->args[i])
	{
		if (ft_unset(shell, cmd->args[i]))
			shell->exit_code = 1;
		i++;
	}
}

/*
** execute_export_builtin() affiche export ou applique tous les arguments.
**
** export sans argument n'ajoute rien : il affiche la liste des variables
** exportees au format declare -x.
**
** Avec des arguments, on tente chaque export dans l'ordre. Si un argument
** est invalide, on garde le code retour a 1 mais on continue.
**
** Exemple :
**   export affiche l'environnement trie.
**   export A=1 B=2 ajoute ou remplace A puis B.
*/
void	execute_export_builtin(t_cmd *cmd, t_shell *shell)
{
	unsigned int	i;

	if (!cmd->args[1])
	{
		ft_export_print(shell);
		shell->exit_code = 0;
		return ;
	}
	i = 1;
	shell->exit_code = 0;
	while (cmd->args[i])
	{
		if (ft_export(shell, cmd->args[i]))
			shell->exit_code = 1;
		i++;
	}
}

/*
** execute_env_builtin() execute env sans option ni argument.
**
** Le sujet demande env sans options ni arguments.
** On refuse donc les arguments pour eviter d'imiter des comportements bonus.
**
** Exemple :
**   env affiche les variables contenant '='.
**   env test retourne une erreur, car le sujet ne demande pas d'argument.
*/
void	execute_env_builtin(t_cmd *cmd, t_shell *shell)
{
	if (cmd->args[1])
	{
		ft_putstr_fd("minishell: env: too many arguments\n", 2);
		shell->exit_code = 1;
		return ;
	}
	ft_env(shell);
	shell->exit_code = 0;
}
