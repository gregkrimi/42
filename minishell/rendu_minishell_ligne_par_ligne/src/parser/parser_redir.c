#include "minishell.h"
/*
** has_quote_char() regarde si une string contient ' ou ".
**
** Exemple complet avec l'evolution des variables :
**   str = "'EOF'"
**   i = 0
**
**   str[i] vaut '\'':
**     la fonction retourne 1 directement
**
**   avec str = "EOF":
**     i avance sur E, O, F
**     aucune quote n'est trouvee
**     la fonction retourne 0.
*/
/*
** LOGIQUE DE LA FONCTION has_quote_char()
**
** Role: detecter si un delimiter de heredoc etait quote.
** Pourquoi: dans bash, un delimiter quote desactive l expansion du contenu
** heredoc.
** Exemple: << EOF expanse $USER, mais << 'EOF' garde $USER litteral.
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
** Exemple complet avec l'evolution des variables :
**   type = R_HEREDOC
**   file = "'EOF'"
**
**   redir = malloc(sizeof(t_redir))
**   redir->ambiguous = 0
**   redir->heredoc_fd = -1
**   redir->heredoc_expand = 1
**
**   type est R_HEREDOC et file contient des quotes:
**     redir->heredoc_expand devient 0
**
**   redir->type = R_HEREDOC
**   redir->file = ft_strdup(file), donc "'EOF'"
**   redir->next = NULL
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
** Exemple complet avec l'evolution des variables :
**   cmd->redirs = [R_OUT, "a"] -> NULL
**   type = R_APPEND
**   file = "b"
**
**   new = new_redir(type, file)
**     new = [R_APPEND, "b"] -> NULL
**
**   current = cmd->redirs
**     current pointe sur [R_OUT, "a"]
**
**   while (current->next)
**     ne tourne pas, car current->next vaut NULL
**
**   current->next = new
**     cmd->redirs = [R_OUT, "a"] -> [R_APPEND, "b"] -> NULL
*/
/*
** LOGIQUE DE LA FONCTION add_redir()
**
** Role: ajouter une redirection a la fin de cmd->redirs.
** Pourquoi: l ordre est important; echo hi > a > b doit ouvrir a puis b, b
** gagnant a la fin.
** Exemple: echo hi > a >> b stocke deux redirections dans cet ordre.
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
