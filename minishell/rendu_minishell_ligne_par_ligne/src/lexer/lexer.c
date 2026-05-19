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
** Exemple complet avec l'evolution des variables :
**   type = TK_WORD
**   value = "echo"
**
**   token = malloc(sizeof(t_token))
**     token pointe sur un nouveau maillon
**
**   token->type = type
**     token->type = TK_WORD
**
**   token->value = value
**     token->value = "echo"
**
**   token->next = NULL
**     le maillon n'est encore relie a aucun autre token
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
**
** Exemple complet avec l'evolution des variables :
**   *list = [echo] -> [hello] -> NULL
**   new = [>] -> NULL
**
**   current = *list
**     current pointe sur [echo]
**
**   while (current->next)
**     current avance sur [hello]
**
**   current->next = new
**     [hello]->next pointe maintenant sur [>]
*/
/*
** LOGIQUE DE LA FONCTION add_token()
**
** Role: ajouter un token a la fin de la liste chainee.
** Pourquoi: garder exactement l ordre tape par l utilisateur est essentiel
** pour parser ensuite.
** Cas important: si la liste est vide, le nouveau token devient la tete.
** Exemple: echo hi ajoute WORD echo puis WORD hi.
*/
void	add_token(t_token **list, t_token *new)
{
	t_token	*current;

	if (!*list)
	{
		*list = new;
		return ;
	}
	current = *list;
	while (current->next)
		current = current->next;
	current->next = new;
}

/*
** add_operator_token() ajoute pipe ou redirection et avance l'index.
**
** Exemple complet avec l'evolution des variables :
**   line = "cat << EOF"
**   *i = 4, donc line[*i] = '<' et line[*i + 1] = '<'
**
**   la fonction ajoute:
**     new_token(TK_HEREDOC, "<<")
**
**   puis:
**     *i += 2
**     *i = 6, donc line[*i] pointe sur l'espace avant EOF
**
**   avec line[*i] = '|':
**     ajoute TK_PIPE et fait seulement (*i)++.
*/
/*
** LOGIQUE DE LA FONCTION add_operator_token()
**
** Role: reconnaitre les operateurs shell et avancer l index.
** Pourquoi: << et >> doivent etre testes avant < et >, sinon on couperait un
** operateur en deux.
** Les operateurs deviennent des tokens separes des mots.
** Exemple: cat << EOF cree TK_HEREDOC puis WORD EOF.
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
** Exemple complet avec l'evolution des variables :
**   line = "echo hi > out"
**   tokens = NULL, i = 0
**
**   i = 0:
**     word_len retourne 4
**     ajoute WORD("echo"), puis i = 4
**
**   i = 5:
**     word_len retourne 2
**     ajoute WORD("hi"), puis i = 7
**
**   i = 8:
**     add_operator_token ajoute TK_REDIR_OUT, puis i = 9
**
**   i = 10:
**     word_len retourne 3
**     ajoute WORD("out"), puis i = 13
**
**   return (tokens)
**     retourne WORD echo -> WORD hi -> REDIR_OUT -> WORD out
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
