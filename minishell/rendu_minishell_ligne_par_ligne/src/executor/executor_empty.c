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
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = NULL
**   cmd->redirs = [R_OUT, "out"] -> NULL
**
**   save_std_fds remplit saved_stdin et saved_stdout
**
**   apply_redirections_builtin(cmd)
**     ouvre/tronque out et branche stdout dessus
**
**   restore_std_fds(saved_stdin, saved_stdout)
**     stdout revient sur le terminal
**
**   shell->exit_code = 0
**   return (0)
*/
/*
** LOGIQUE DE LA FONCTION execute_empty_command()
**
** Role: gerer une commande sans args mais avec redirections.
** Pourquoi: > out doit creer/tronquer out meme sans programme a lancer.
** Comme ca se fait dans le parent, stdin/stdout sont sauvegardes puis
** restaures.
** Exemple: minishell$ > file cree file et revient au prompt.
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
