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
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["echo", "hi", NULL]
**
**   tests pwd/cd/exit:
**     ne correspondent pas
**
**   test echo:
**     ft_echo(cmd) affiche "hi\n"
**     shell->exit_code devient 0
**     retourne 1 pour dire que le builtin a ete traite
**
**   avec cmd->args[0] = "export":
**     aucun cas ne correspond, la fonction retourne 0
*/
/*
** LOGIQUE DE LA FONCTION execute_basic_builtin()
**
** Role: gerer pwd, cd, exit et echo.
** Pourquoi: ces builtins ont une logique directe et mettent eux-memes
** shell->exit_code.
** cd et exit sont speciaux car ils modifient le parent ou quittent le shell.
** Exemple: cd .. appelle ft_cd, echo hi appelle ft_echo.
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
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["unset", "A", "B", NULL]
**   shell->exit_code = 0
**   i = 1
**
**   i = 1:
**     ft_unset(shell, "A") est appelee
**
**   i = 2:
**     ft_unset(shell, "B") est appelee
**
**   si un appel retourne 1:
**     shell->exit_code devient 1, mais la boucle continue
*/
/*
** LOGIQUE DE LA FONCTION execute_unset_builtin()
**
** Role: appliquer unset a tous ses arguments.
** Pourquoi: unset A B doit tenter A puis B meme si l un est invalide.
** Si un nom est invalide, le code final devient 1.
** Exemple: unset HOME PATH retire les deux variables si elles existent.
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
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["export", "A=1", "B=2", NULL]
**   shell->exit_code = 0
**   i = 1
**
**   i = 1:
**     ft_export(shell, "A=1") ajoute ou remplace A
**
**   i = 2:
**     ft_export(shell, "B=2") ajoute ou remplace B
**
**   si un argument est invalide:
**     shell->exit_code devient 1, mais les suivants sont traites
**
**   avec cmd->args = ["export", NULL]:
**     ft_export_print(shell) affiche les variables triees
*/
/*
** LOGIQUE DE LA FONCTION execute_export_builtin()
**
** Role: gerer export avec ou sans arguments.
** Sans argument, export affiche les variables triees.
** Avec arguments, il ajoute/remplace chaque variable et garde $? = 1 si au
** moins une est invalide.
** Exemple: export A=1 B=2 modifie shell->env.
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
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["env", NULL]
**
**   cmd->args[1] n'existe pas:
**     ft_env(shell) affiche les entrees contenant '='
**     shell->exit_code devient 0
**
**   avec cmd->args = ["env", "test", NULL]:
**     affiche "too many arguments"
**     shell->exit_code devient 1
*/
/*
** LOGIQUE DE LA FONCTION execute_env_builtin()
**
** Role: executer env dans le scope obligatoire du sujet.
** Pourquoi: le sujet demande env sans options ni arguments.
** Avec un argument, on affiche une erreur plutot que d imiter env complet.
** Exemple: env affiche seulement les entrees contenant =.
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
