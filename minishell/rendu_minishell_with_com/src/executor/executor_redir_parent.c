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
**
** Exemple complet avec l'evolution des variables :
**   avant:
**     fd 0 = terminal en lecture
**     fd 1 = terminal en ecriture
**
**   *saved_stdin = dup(0)
**     saved_stdin devient une copie de stdin
**
**   *saved_stdout = dup(1)
**     saved_stdout devient une copie de stdout
**
**   return (0)
**     le caller pourra restaurer les deux fd plus tard
*/
/*
** LOGIQUE DE LA FONCTION save_std_fds()
**
** Role: sauvegarder stdin et stdout du parent.
** Pourquoi: un builtin simple tourne dans le parent; ses redirections ne
** doivent pas rester apres.
** Les copies sauvegardees permettront restore_std_fds.
** Exemple: echo hi > out ne doit pas envoyer le prompt suivant dans out.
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
**
** Exemple complet avec l'evolution des variables :
**   saved_stdin = copie de l'ancien fd 0
**   saved_stdout = copie de l'ancien fd 1
**
**   dup2(saved_stdin, 0)
**     stdin revient sur son ancienne cible
**   close(saved_stdin)
**
**   dup2(saved_stdout, 1)
**     stdout revient sur son ancienne cible
**   close(saved_stdout)
*/
/*
** LOGIQUE DE LA FONCTION restore_std_fds()
**
** Role: restaurer stdin/stdout apres redirections dans le parent.
** Pourquoi: le prompt doit rester connecte au terminal.
** La fonction fait dup2 des copies sauvegardees puis les ferme.
** Exemple: apres pwd > file, le prompt revient a l ecran.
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
**
** Exemple complet avec l'evolution des variables :
**   cmd->redirs = [R_OUT, "out"] -> NULL
**
**   apply_redirections_child(cmd)
**     ouvre out et branche stdout dessus
**
**   si une redirection echoue:
**     retourne 1 au caller
**
**   sinon:
**     retourne 0, le builtin peut s'executer avec ses redirections
*/
/*
** LOGIQUE DE LA FONCTION apply_redirections_builtin()
**
** Role: appliquer les redirections d un builtin execute dans le parent.
** Pourquoi: on peut reutiliser la logique child car elle fait
** open/dup2/close sans exit direct.
** Le caller doit avoir sauvegarde stdin/stdout avant.
** Exemple: export A=1 > log redirige seulement la sortie eventuelle du
** builtin.
*/
int	apply_redirections_builtin(t_cmd *cmd)
{
	if (apply_redirections_child(cmd))
		return (1);
	return (0);
}
