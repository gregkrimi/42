#include "minishell.h"
/*
** parse_redir() ajoute une redirection puis avance sur sa cible.
**
** Exemple :
**   pour les tokens ">" puis "out", ajoute R_OUT avec file = "out".
**   tok avance ensuite sur "out" pour ne pas le traiter comme argument.
*/
static int	parse_redir(t_cmd *current, t_token **tok, t_redir_type type,
		t_cmd **head)
{
	if (check_redir_target(*tok))
	{
		free_cmds(head);
		return (1);
	}
	add_redir(current, type, (*tok)->next->value);
	*tok = (*tok)->next;
	return (0);
}

/*
** parse_pipe() cree la commande suivante apres un pipe valide.
**
** Exemple :
**   echo hi | wc
**   apres le pipe, cree une nouvelle t_cmd pour "wc".
*/
static int	parse_pipe(t_cmd **current, t_token *tok, t_cmd **head)
{
	if (check_pipe_syntax(*current, tok))
	{
		free_cmds(head);
		return (1);
	}
	(*current)->next = new_cmd();
	*current = (*current)->next;
	return (0);
}

/*
** parse_token() dispatch un token vers argument, redirection ou pipe.
**
** Exemple :
**   TK_WORD devient un argument.
**   TK_PIPE declenche la creation de la commande suivante.
*/
static int	parse_token(t_cmd **current, t_token **tok, t_cmd **head)
{
	if ((*tok)->type == TK_WORD)
		add_arg(*current, ft_strdup((*tok)->value));
	else if ((*tok)->type == TK_HEREDOC)
		return (parse_redir(*current, tok, R_HEREDOC, head));
	else if ((*tok)->type == TK_REDIR_OUT)
		return (parse_redir(*current, tok, R_OUT, head));
	else if ((*tok)->type == TK_APPEND)
		return (parse_redir(*current, tok, R_APPEND, head));
	else if ((*tok)->type == TK_REDIR_IN)
		return (parse_redir(*current, tok, R_IN, head));
	else if ((*tok)->type == TK_PIPE)
		return (parse_pipe(current, *tok, head));
	return (0);
}

/*
** parser() transforme les tokens en liste de commandes.
**
** Exemple :
**   echo hi | wc -c devient deux t_cmd chainees.
*/
t_cmd	*parser(t_token *tokens)
{
	t_cmd	*head;
	t_cmd	*current;
	t_token	*tok;

	head = new_cmd();
	current = head;
	tok = tokens;
	while (tok)
	{
		if (parse_token(&current, &tok, &head))
			return (NULL);
		tok = tok->next;
	}
	return (head);
}
