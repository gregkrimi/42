#include "minishell.h"
/*
** expand_redirs() applique l'expansion sur les fichiers de redirection.
**
** Exemple complet avec l'evolution des variables :
**   cmd->redirs = [R_OUT, file="$FILE"] -> [R_IN, file="$EMPTY"] -> NULL
**   shell->env contient "FILE=out" et EMPTY n'existe pas
**
**   redir = premiere redirection:
**     old = "$FILE"
**     new = expand_arg(old, shell), donc "out"
**     redir->file devient "out", puis old est libere
**
**   redir = deuxieme redirection:
**     old = "$EMPTY"
**     new = expand_arg(old, shell), donc ""
**     new est vide et old n'avait pas de quotes
**     redir->ambiguous devient 1
**
**   cas heredoc:
**     old = "'EOF'"
**     new = remove_quotes_arg(old), donc "EOF"
**     il n'y a pas d'expansion classique du delimiter.
*/
/*
** LOGIQUE DE LA FONCTION expand_redirs()
**
** Role: expanser les noms de fichiers des redirections.
** Elle traite heredoc a part: delimiter sans quotes, mais sans expansion
** classique.
** Elle marque ambiguous si une redirection devient vide non quotee.
** Exemple: > "$FILE" utilise FILE, mais > $EMPTY devient ambiguous redirect.
*/
void	expand_redirs(t_cmd *cmd, t_shell *shell)
{
	t_redir	*redir;
	char	*old;
	char	*new;

	redir = cmd->redirs;
	while (redir)
	{
		old = redir->file;
		if (redir->type == R_HEREDOC)
			new = remove_quotes_arg(old);
		else
			new = expand_arg(old, shell);
		if (!new)
			return ;
		if (redir->type != R_HEREDOC && new[0] == '\0'
			&& !arg_has_quotes(old))
			redir->ambiguous = 1;
		redir->file = new;
		free(old);
		redir = redir->next;
	}
}
