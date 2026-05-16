#include "minishell.h"
/*
** set_exit_from_status() transforme le status brut de waitpid()
** en vrai exit code utilisable dans shell->exit_code.
**
** waitpid() ne donne pas directement 0, 1, 127, etc.
** Il donne un entier encode qui contient plusieurs informations :
**   - est-ce que le process a fini avec exit() ?
**   - est-ce qu'il a ete tue par un signal ?
**   - quel est le vrai code de sortie ?
**
** Exemple :
**   si un child fait exit(1)
**   waitpid() remplit status avec une valeur encodee
**   WEXITSTATUS(status) permet de recuperer 1
**
** Exemple avec signal :
**   si un child est interrompu par Ctrl-C
**   le signal est SIGINT, donc 2
**   bash met $? a 128 + 2 = 130
**
** Meme logique pour Ctrl-\ :
**   SIGQUIT vaut 3
**   bash met $? a 128 + 3 = 131
**
** Pourquoi 128 ?
** C'est la base conventionnelle utilisee par les shells pour indiquer :
**   "le programme s'est termine a cause d'un signal".
**
** Cette fonction sert donc a mettre shell->exit_code au bon format.
**
** Exemple complet avec l'evolution des variables :
**   status vient de waitpid()
**
**   si WIFEXITED(status) est vrai:
**     WEXITSTATUS(status) donne le code de exit()
**     shell->exit_code prend cette valeur
**
**   si WIFSIGNALED(status) est vrai:
**     WTERMSIG(status) donne le signal
**     shell->exit_code devient 128 + signal
**
**   exemple Ctrl-C:
**     signal = SIGINT = 2
**     shell->exit_code = 130
*/
/*
** LOGIQUE DE LA FONCTION set_exit_from_status()
**
** Role: convertir le status brut de waitpid en shell->exit_code.
** Pourquoi: waitpid encode plusieurs infos, ce n est pas directement $? .
** Si le child exit normalement, on prend WEXITSTATUS; s il meurt par signal,
** 128 + signal.
** Exemple: Ctrl-C sur sleep donne SIGINT=2, donc $? = 130.
*/
void	set_exit_from_status(t_shell *shell, int status)
{
	if (WIFEXITED(status))
		shell->exit_code = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		shell->exit_code = 128 + WTERMSIG(status);
}
