#include "minishell.h"
/*
** parse_redir() ajoute une redirection puis avance sur sa cible.
**
** Exemple complet avec l'evolution des variables :
**   *tok = TK_REDIR_OUT(">") -> TK_WORD("out") -> NULL
**   type = R_OUT
**
**   check_redir_target(*tok)
**     verifie que TK_WORD("out") existe apres ">"
**
**   add_redir(current, type, (*tok)->next->value)
**     ajoute une redirection R_OUT avec file = "out"
**
**   *tok = (*tok)->next
**     *tok pointe maintenant sur TK_WORD("out")
**     la boucle parser avancera ensuite au token suivant
*/
/*
** LOGIQUE DE LA FONCTION parse_redir()
**
** Role: convertir un token de redirection + son mot suivant en t_redir.
** Pourquoi: le nom du fichier ne doit pas devenir un argument normal de la
** commande.
** La fonction avance donc tok sur la cible pour que la boucle principale la
** saute ensuite.
** Exemple: > out devient redir R_OUT file="out".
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
** Exemple complet avec l'evolution des variables :
**   *current = cmd1 avec args ["echo", "hi", NULL]
**   tok = TK_PIPE("|") -> TK_WORD("wc")
**
**   check_pipe_syntax(*current, tok)
**     verifie qu'il y a une commande avant et apres le pipe
**
**   (*current)->next = new_cmd()
**     cmd1->next pointe sur cmd2 vide
**
**   *current = (*current)->next
**     current pointe maintenant sur cmd2
**     les prochains WORD seront ajoutes dans cmd2
*/
/*
** LOGIQUE DE LA FONCTION parse_pipe()
**
** Role: terminer la commande courante et creer la commande suivante.
** Pourquoi: un pipe separe deux commandes qui seront reliees plus tard par
** execute_pipes().
** Avant de creer next, on verifie la syntaxe du pipe.
** Exemple: echo hi | wc cree cmd1 puis cmd2.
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
** Exemple complet avec l'evolution des variables :
**   *tok = TK_WORD("echo")
**     add_arg(*current, ft_strdup("echo"))
**     current->args devient ["echo", NULL]
**
**   *tok = TK_REDIR_OUT(">") -> TK_WORD("out")
**     parse_redir ajoute R_OUT file="out"
**     *tok avance sur TK_WORD("out")
**
**   *tok = TK_PIPE("|")
**     parse_pipe cree current->next et deplace current dessus
*/
/*
** LOGIQUE DE LA FONCTION parse_token()
**
** Role: dispatcher un token vers le bon traitement.
** Un WORD devient un argument, une redirection devient t_redir, un PIPE cree
** une nouvelle commande.
** Pourquoi: parser() reste une boucle simple qui delegue selon le type du
** token.
** Exemple: WORD echo appelle add_arg, TK_PIPE appelle parse_pipe.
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
** Exemple complet avec l'evolution des variables :
**   tokens = WORD("echo") -> WORD("hi") -> PIPE -> WORD("wc") -> NULL
**
**   head = new_cmd()
**   current = head
**   tok = tokens
**
**   tok WORD("echo"):
**     current->args devient ["echo", NULL]
**
**   tok WORD("hi"):
**     current->args devient ["echo", "hi", NULL]
**
**   tok PIPE:
**     current->next devient une nouvelle commande
**     current pointe sur cette nouvelle commande
**
**   tok WORD("wc"):
**     current->args devient ["wc", NULL]
**
**   return (head)
**     retourne cmd1 -> cmd2 -> NULL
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
