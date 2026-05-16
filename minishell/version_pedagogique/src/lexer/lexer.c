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
	// On alloue un seul maillon de liste chainee.
	// Si malloc echoue, on retourne NULL pour signaler l'erreur.
	if (!token)
		return (NULL);
	token->type = type;
	// On stocke le type pour que le parser sache comment interpreter ce token.
	token->value = value;
	// On stocke le texte associe au token.
	token->next = NULL;
	// Le nouveau token est seul au debut, donc il ne pointe vers rien.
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

	if (!*list)          /* liste vide : le nouveau token devient le premier */
	{
		*list = new;
		// Si la liste est vide, pas besoin de parcourir.
		// Le nouveau token devient la tete de liste.
		return;
	}
	current = *list;
	// current sert a avancer sans perdre l'adresse du premier token.
	while (current->next) /* on avance jusqu'au dernier token */
		current = current->next;
	current->next = new; /* on accroche le nouveau à la fin */
}

/*
** Parcourt la ligne caractère par caractère et crée un token pour chaque morceau :
** - espaces/tabulations : ignorés (séparateurs)
** - |                   : token PIPE
** - <<                  : token HEREDOC   (testé avant < pour ne pas confondre)
** - <                   : token REDIR_IN
** - >>                  : token APPEND    (testé avant > pour ne pas confondre)
** - >                   : token REDIR_OUT
** - autre               : token WORD (word_len calcule la longueur, ft_substr extrait)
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
	// La liste commence vide. On ajoutera les tokens un par un.
	i = 0;
	// i est l'index du caractere qu'on lit dans la ligne.
	while (line[i])
	{
		if (line[i] == ' ' || line[i] == '\t')
			i++;
		// Les espaces et tabs servent juste a separer les mots.
		// Ils ne deviennent pas des tokens.
		else if (line[i] == '|')
		{
			add_token(&tokens, new_token(TK_PIPE, "|"));
			// Le pipe est un token seul : il separera deux commandes au parser.
			i++;
		}
		else if (line[i] == '<')
		{
			if (line[i + 1] == '<')
			{
				add_token(&tokens, new_token(TK_HEREDOC, "<<"));
				// On teste << avant < pour ne pas couper "<<"
				// en deux tokens "<" puis "<".
				i += 2;
			}
			else
			{
				add_token(&tokens, new_token(TK_REDIR_IN, "<"));
				// Redirection d'entree simple.
				i++;
			}
		}
		else if (line[i] == '>')
		{
			if (line[i + 1] == '>')
			{
				add_token(&tokens, new_token(TK_APPEND, ">>"));
				// Redirection de sortie en append.
				// Meme logique : on teste >> avant >.
				i += 2;
			}
			else
			{
				add_token(&tokens, new_token(TK_REDIR_OUT, ">"));
				// Redirection de sortie simple.
				i++;
			}
		}
		else
		{
			/* mot normal : on calcule sa longueur puis on l'extrait */
			len = word_len(line, i);
			// word_len avance jusqu'a un separateur hors quotes.
			// Exemple : dans echo "hello world", le mot garde l'espace
			// parce qu'il est entre quotes.
			add_token(&tokens, new_token(TK_WORD, ft_substr(line, i, len)));
			// ft_substr copie le mot dans une nouvelle string malloc.
			i += len;
			// On saute tout le mot qu'on vient de transformer en token.
		}
	}
	return (tokens);
	// Le parser recevra cette liste pour construire les t_cmd.
}
