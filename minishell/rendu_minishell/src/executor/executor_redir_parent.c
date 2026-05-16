#include "minishell.h"
/*
** save_std_fds() sauvegarde stdin et stdout avant d'appliquer des
** redirections dans le parent.
**
** Pourquoi ?
** Les builtins simples tournent dans le processus parent du shell.
** Les commandes vides comme "> out" aussi.
** Donc si on fait dup2() directement sur stdin/stdout,
** on modifie le shell lui-meme.
**
** Exemple :
**   echo hi > file
**   > file
**
** Sans sauvegarde :
**   stdout reste branche sur file apres echo.
**   Le prompt suivant s'ecrirait dans file.
**
** On sauvegarde donc :
**   stdin  avec dup(0)
**   stdout avec dup(1)
*/
int	save_std_fds(int *saved_stdin, int *saved_stdout)
{
	*saved_stdin = dup(0);
	if (*saved_stdin == -1)
		return (perror("minishell: dup"), 1);
	*saved_stdout = dup(1);
	if (*saved_stdout == -1)
	{
		close(*saved_stdin);
		return (perror("minishell: dup"), 1);
	}
	return (0);
}

/*
** restore_std_fds() restaure stdin et stdout apres un builtin.
**
** On remet :
**   fd 0 -> saved_stdin
**   fd 1 -> saved_stdout
**
** Puis on ferme les copies sauvegardees.
**
** Exemple :
**   apres echo hi > out, stdout est restaure pour le prompt suivant.
*/
void	restore_std_fds(int saved_stdin, int saved_stdout)
{
	if (saved_stdin != -1)
	{
		dup2(saved_stdin, 0);
		close(saved_stdin);
	}
	if (saved_stdout != -1)
	{
		dup2(saved_stdout, 1);
		close(saved_stdout);
	}
}

/*
** apply_redirections_builtin() applique les redirections dans le parent.
**
** On l'utilise pour :
**   - un builtin simple : echo hi > file
**   - une commande vide : > file
**
** Contrairement aux commandes externes, on ne fait pas exit(1).
** On retourne 1 au caller pour qu'il mette shell->exit_code = 1
** et qu'il n'execute pas la suite.
**
** Cette fonction peut reutiliser la logique child :
**   apply_redirections_child()
**
** Pourquoi c'est acceptable ?
** apply_redirections_child() fait open + dup2 + close.
** Elle ne fait pas exit elle-meme, elle retourne 1 en cas d'erreur.
**
** Donc elle marche aussi pour le parent, a condition d'avoir sauvegarde
** stdin/stdout avant, puis de restaurer apres.
**
** Exemple :
**   echo hi > out applique la redirection avant d'appeler le builtin.
*/
int	apply_redirections_builtin(t_cmd *cmd)
{
	if (apply_redirections_child(cmd))
		return (1);
	return (0);
}
