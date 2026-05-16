#include "minishell.h"
/*
** expand_redirs() applique l'expansion sur les fichiers de redirection.
**
** Exemple :
**   echo hi > "$FILE" remplace FILE par sa valeur.
**   echo hi > $EMPTY marque la redirection comme ambiguous.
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
