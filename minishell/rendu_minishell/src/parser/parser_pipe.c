#include "minishell.h"
/*
** is_redir_token() dit si un token est une redirection.
**
** Exemple :
**   TK_REDIR_IN et TK_HEREDOC retournent 1.
**   TK_WORD retourne 0.
*/
static int	is_redir_token(t_token *tok)
{
	if (!tok)
		return (0);
	return (tok->type == TK_REDIR_IN || tok->type == TK_REDIR_OUT
		|| tok->type == TK_APPEND || tok->type == TK_HEREDOC);
}

/*
** syntax_error() affiche une erreur de syntaxe simple.
**
** Exemple :
**   echo | | wc appelle cette fonction.
*/
static int	syntax_error(void)
{
	ft_putstr_fd("minishell: syntax error\n", 2);
	return (1);
}

/*
** skip_pipe_redirs() saute les redirections apres un pipe.
**
** Exemple :
**   dans echo hi | > out wc, saute "> out" pour verifier "wc".
*/
static int	skip_pipe_redirs(t_token **next, int *redir_seen)
{
	while (*next && is_redir_token(*next))
	{
		if (!(*next)->next || (*next)->next->type != TK_WORD)
			return (syntax_error());
		*redir_seen = 1;
		*next = (*next)->next->next;
	}
	return (0);
}

/*
** check_pipe_syntax() verifie les deux cotes d'un pipe.
**
** Exemple :
**   echo hi | wc est valide.
**   | wc ou echo hi | sont invalides.
*/
int	check_pipe_syntax(t_cmd *current, t_token *tok)
{
	t_token	*next;
	int		redir_seen;

	if (!current->args && !current->redirs)
		return (syntax_error());
	next = tok->next;
	if (!next)
		return (syntax_error());
	redir_seen = 0;
	if (skip_pipe_redirs(&next, &redir_seen))
		return (1);
	if (!next && redir_seen)
		return (0);
	if (next && next->type == TK_PIPE && redir_seen)
		return (0);
	if (!next || next->type != TK_WORD)
		return (syntax_error());
	return (0);
}
