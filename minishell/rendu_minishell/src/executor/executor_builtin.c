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
**   Mais on a quand meme besoin de les reconnaitre pour appeler
**   execute_builtin().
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
