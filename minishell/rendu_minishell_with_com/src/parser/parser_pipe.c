#include "minishell.h"
/*
** is_redir_token() dit si un token est une redirection.
**
** Exemple complet avec l'evolution des variables :
**   tok->type = TK_REDIR_IN
**     la comparaison avec TK_REDIR_IN est vraie, retourne 1
**
**   tok->type = TK_WORD
**     aucune comparaison de redirection ne correspond, retourne 0
**
**   tok = NULL
**     la fonction retourne 0 directement
*/
/*
** LOGIQUE DE LA FONCTION is_redir_token()
**
** Role: reconnaitre rapidement les tokens de redirection.
** Pourquoi: la verification de syntaxe des pipes doit pouvoir sauter des
** redirections valides.
** Exemple: apres un pipe, > out wc peut etre accepte comme redirection avant
** la commande wc.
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
** Exemple complet avec l'evolution des variables :
**   echo | | wc
**   check_pipe_syntax voit un deuxieme pipe apres le premier
**
**   syntax_error()
**     affiche "minishell: syntax error" sur stderr
**     retourne 1 pour signaler l'erreur au parser
*/
/*
** LOGIQUE DE LA FONCTION syntax_error()
**
** Role: afficher une erreur de syntaxe simple et retourner 1.
** Pourquoi: plusieurs controles du parser utilisent le meme message.
** Exemple: echo | | wc appelle cette fonction.
*/
static int	syntax_error(void)
{
	ft_putstr_fd("minishell: syntax error\n", 2);
	return (1);
}

/*
** skip_pipe_redirs() saute les redirections apres un pipe.
**
** Exemple complet avec l'evolution des variables :
**   *next = TK_REDIR_OUT(">") -> TK_WORD("out") -> TK_WORD("wc")
**   *redir_seen = 0
**
**   boucle:
**     *next est une redirection
**     sa cible TK_WORD("out") existe
**     *redir_seen devient 1
**     *next avance de deux maillons
**
**   apres la boucle:
**     *next pointe sur TK_WORD("wc")
**     la fonction retourne 0
*/
/*
** LOGIQUE DE LA FONCTION skip_pipe_redirs()
**
** Role: avancer apres les redirections placees juste apres un pipe.
** Pourquoi: bash accepte des redirections avant le nom de commande.
** Chaque redirection doit quand meme avoir une cible WORD.
** Exemple: echo hi | > out wc est traite en sautant > out pour verifier wc.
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
** Exemple complet avec l'evolution des variables :
**   current->args = ["echo", "hi", NULL]
**   tok = TK_PIPE("|") -> TK_WORD("wc")
**
**   current a des args:
**     le cote gauche du pipe est valide
**
**   next = tok->next
**     next pointe sur TK_WORD("wc")
**
**   redir_seen = 0
**   skip_pipe_redirs ne change pas next
**
**   next->type == TK_WORD
**     le cote droit est valide, retourne 0
**
**   avec tok = TK_PIPE("|") -> NULL:
**     next vaut NULL, syntax_error retourne 1.
*/
/*
** LOGIQUE DE LA FONCTION check_pipe_syntax()
**
** Role: verifier qu un pipe a une commande valide avant et apres.
** Pourquoi: | au debut, | a la fin, ou deux pipes consecutifs sont
** invalides.
** La fonction autorise aussi certains cas avec redirections autour du pipe.
** Exemple valide: echo hi | wc. Exemple invalide: echo hi |.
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
