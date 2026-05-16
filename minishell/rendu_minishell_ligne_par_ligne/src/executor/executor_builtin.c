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
** Exemple complet avec l'evolution des variables :
**   name = "cd"
**
**   ft_strncmp(name, "pwd", 4) retourne non-zero
**   ft_strncmp(name, "cd", 3) retourne 0
**     la fonction retourne 1
**
**   avec name = "ls":
**     aucune comparaison ne correspond
**     la fonction retourne 0
**
** Important :
**   Dans un pipeline, meme les builtins tournent dans un enfant.
**   Mais on a quand meme besoin de les reconnaitre pour appeler
**   execute_builtin().
*/
/*
** LOGIQUE DE LA FONCTION is_builtin()
**
** Role: reconnaitre les builtins obligatoires.
** Pourquoi: ils ne doivent pas tous passer par execve; certains changent l
** etat du shell.
** Liste: echo, cd, pwd, export, unset, env, exit.
** Exemple: is_builtin("ls") retourne 0, is_builtin("cd") retourne 1.
*/
int	is_builtin(char *name)
{
	if (!name)
		return (0);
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
}

/*
** execute_builtin() lance le builtin deja reconnu par is_builtin().
**
** Cette fonction ne cherche pas de chemin dans PATH et ne fait pas execve().
** Elle appelle directement la fonction C correspondant au builtin.
**
** Pourquoi separer en plusieurs helpers ?
** Pour garder une fonction courte malgre les sept builtins obligatoires.
**
** Exemple :
**   si cmd->args[0] vaut "echo", execute ft_echo().
**   si cmd->args[0] vaut "export", execute_export_builtin() prend le relais.
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["export", "A=1", NULL]
**
**   execute_basic_builtin(cmd, shell)
**     retourne 0, car export n'est pas dans ce helper
**
**   ft_strncmp(cmd->args[0], "export", 7) == 0
**     execute_export_builtin(cmd, shell) est appelee
**
**   shell->env est modifie par ft_export
*/
/*
** LOGIQUE DE LA FONCTION execute_builtin()
**
** Role: appeler la bonne fonction C pour un builtin deja reconnu.
** Pourquoi: separer la reconnaissance et l execution garde executor lisible.
** Elle delegue unset/export/env a des helpers pour rester courte.
** Exemple: cmd echo -> ft_echo, cmd export -> execute_export_builtin.
*/
void	execute_builtin(t_cmd *cmd, t_shell *shell)
{
	if (execute_basic_builtin(cmd, shell))
		return ;
	if (ft_strncmp(cmd->args[0], "unset", 6) == 0)
	{
		execute_unset_builtin(cmd, shell);
		return ;
	}
	if (ft_strncmp(cmd->args[0], "export", 7) == 0)
	{
		execute_export_builtin(cmd, shell);
		return ;
	}
	if (ft_strncmp(cmd->args[0], "env", 4) == 0)
	{
		execute_env_builtin(cmd, shell);
	}
}
