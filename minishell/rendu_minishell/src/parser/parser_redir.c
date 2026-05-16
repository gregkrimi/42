#include "minishell.h"
/*
** has_quote_char() regarde si une string contient ' ou ".
**
** Exemple :
**   "EOF" retourne 0.
**   "'EOF'" retourne 1.
*/
static int	has_quote_char(char *str)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		if (str[i] == '\'' || str[i] == '"')
			return (1);
		i++;
	}
	return (0);
}

/*
** new_redir() cree un maillon de redirection.
**
** Exemple :
**   new_redir(R_OUT, "out") cree une redirection > out.
**   new_redir(R_HEREDOC, "'EOF'") desactive l'expansion du heredoc.
*/
static t_redir	*new_redir(t_redir_type type, char *file)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->ambiguous = 0;
	redir->heredoc_fd = -1;
	redir->heredoc_expand = 1;
	if (type == R_HEREDOC && has_quote_char(file))
		redir->heredoc_expand = 0;
	redir->type = type;
	redir->file = ft_strdup(file);
	if (!redir->file)
	{
		free(redir);
		return (NULL);
	}
	redir->next = NULL;
	return (redir);
}

/*
** add_redir() ajoute une redirection a la fin de cmd->redirs.
**
** Exemple :
**   echo hi > a >> b stocke deux redirections dans l'ordre.
*/
void	add_redir(t_cmd *cmd, t_redir_type type, char *file)
{
	t_redir	*new;
	t_redir	*current;

	new = new_redir(type, file);
	if (!new)
		return ;
	if (!cmd->redirs)
	{
		cmd->redirs = new;
		return ;
	}
	current = cmd->redirs;
	while (current->next)
		current = current->next;
	current->next = new;
}
