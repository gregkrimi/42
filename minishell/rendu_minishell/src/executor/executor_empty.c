#include "minishell.h"
/*
** execute_empty_command() gere le cas d'une commande sans args[0],
** mais avec des redirections.
**
** Exemple :
**   > out
**
** Il n'y a aucun programme a lancer, mais le shell doit quand meme :
**   - ouvrir/tronquer out
**   - appliquer les redirections dans l'ordre
**   - restaurer stdin/stdout du shell apres
**
** Pourquoi sauvegarder/restaurer ?
** Parce qu'ici on travaille dans le parent.
** Si on fait dup2() sur stdout sans restaurer, le prompt suivant peut partir
** dans le fichier redirige.
*/
int	execute_empty_command(t_cmd *cmd, t_shell *shell)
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
	restore_std_fds(saved_stdin, saved_stdout);
	shell->exit_code = 0;
	return (0);
}
