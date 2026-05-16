#include "minishell.h"
/*
** new_token() cree un maillon de la liste de tokens.
**
** Le lexer transforme la ligne brute en petits morceaux classes par type.
** Chaque morceau devient un t_token :
**   - type  : TK_WORD, TK_PIPE, TK_REDIR_IN, etc.
**   - value : le texte correspondant ("echo", "|", ">", "file", etc.)
**   - next  : le token suivant dans la liste chainee
**
** Exemple :
**   echo hello > out
**
** Donne une liste comme :
**   [TK_WORD:"echo"] -> [TK_WORD:"hello"] -> [TK_REDIR_OUT:">"]
**   -> [TK_WORD:"out"] -> NULL
**
** Important :
**   Pour TK_WORD, value vient souvent de ft_substr(), donc elle est malloc.
**   Pour les operateurs comme "|" ou ">", value est une string litterale.
*/
t_token	*new_token(t_token_type type, char *value)
{
	t_token	*token;
	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->type = type;
	token->value = value;
	token->next = NULL;
	return (token);
}
/*
** add_token() ajoute un token a la fin de la liste chainee.
**
** Pourquoi une liste chainee ?
** Le lexer lit la ligne de gauche a droite et ne sait pas a l'avance
** combien de tokens il va produire. Une liste permet d'ajouter facilement
** un element apres l'autre.
**
** Exemple :
**   liste actuelle : [echo] -> [hello] -> NULL
**   new           : [>] -> NULL
**
** Apres add_token :
**   [echo] -> [hello] -> [>] -> NULL
*/
void	add_token(t_token **list, t_token *new)
{
	t_token	*current;
	if (!*list)
	{
		*list = new;
		return;
	}
	current = *list;
	while (current->next)
		current = current->next;
	current->next = new;
}

/*
** add_operator_token() ajoute pipe ou redirection et avance l'index.
**
** Exemple :
**   line[*i] = '|' ajoute un token TK_PIPE et avance i de 1.
**   line[*i] = '<' suivi de '<' ajoute TK_HEREDOC et avance i de 2.
*/
static void	add_operator_token(t_token **tokens, char *line, int *i)
{
	if (line[*i] == '|')
	{
		add_token(tokens, new_token(TK_PIPE, "|"));
		(*i)++;
	}
	else if (line[*i] == '<' && line[*i + 1] == '<')
	{
		add_token(tokens, new_token(TK_HEREDOC, "<<"));
		*i += 2;
	}
	else if (line[*i] == '<')
	{
		add_token(tokens, new_token(TK_REDIR_IN, "<"));
		(*i)++;
	}
	else if (line[*i] == '>' && line[*i + 1] == '>')
	{
		add_token(tokens, new_token(TK_APPEND, ">>"));
		*i += 2;
	}
	else
	{
		add_token(tokens, new_token(TK_REDIR_OUT, ">"));
		(*i)++;
	}
}

/*
** Parcourt la ligne caractere par caractere.
** Cree un token pour chaque morceau :
** - espaces/tabulations : ignorés (séparateurs)
** - |                   : token PIPE
** - <<                  : token HEREDOC   (testé avant < pour ne pas confondre)
** - <                   : token REDIR_IN
** - >>                  : token APPEND    (testé avant > pour ne pas confondre)
** - >                   : token REDIR_OUT
** - autre               : token WORD
**                         word_len calcule, ft_substr extrait
**
** Role exact du lexer :
**   Il ne comprend pas encore le sens complet de la commande.
**   Il fait seulement le decoupage lexical.
**
** Exemple :
**   echo "hello world" | wc -c
**
** Le lexer doit produire :
**   WORD("echo")
**   WORD("\"hello world\"")
**   PIPE("|")
**   WORD("wc")
**   WORD("-c")
**
** Important :
**   Les quotes restent dans le WORD.
**   Elles seront retirees plus tard par l'expander.
*/
t_token	*lexer(char *line)
{
	t_token	*tokens;
	int		i;
	int		len;

	tokens = NULL;
	i = 0;
	while (line[i])
	{
		if (line[i] == ' ' || line[i] == '\t')
			i++;
		else if (line[i] == '|' || line[i] == '<' || line[i] == '>')
			add_operator_token(&tokens, line, &i);
		else
		{
			len = word_len(line, i);
			add_token(&tokens, new_token(TK_WORD, ft_substr(line, i, len)));
			i += len;
		}
	}
	return (tokens);
}
