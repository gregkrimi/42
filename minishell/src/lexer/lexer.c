#include "minishell.h"

/* Cree un nouveau token avec son type et sa valeur */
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

/* Ajoute un token a la fin de la liste */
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

/* Lit la ligne et retourne la liste de tokens */
t_token	*lexer(char *line)
{
	t_token	*tokens;
	int		i;
	int	len;


	tokens = NULL;
	i = 0;
	while(line[i])
	{
		if (line[i] == ' ' || line[i] == '\t')
			i++;
		else if (line[i] == '|')
		{
			add_token(&tokens, new_token(TK_PIPE, "|"));
			i++;
		}
		else if (line[i] == '<')
		{
			if (line[i + 1] == '<')
			{
				add_token(&tokens, new_token(TK_HEREDOC, "<<"));
				i += 2;
			}
			else
			{
				add_token(&tokens, new_token(TK_REDIR_IN, "<"));
				i++;
			}
		}
		else if (line[i] == '>')
		{
			if (line[i + 1] == '>')
			{
				add_token(&tokens, new_token(TK_APPEND, ">>"));
				i += 2;
			}
			else
			{
				add_token(&tokens, new_token(TK_REDIR_OUT, ">"));
				i++;
			}
		}
		else 
		{

			len = word_len(line, i);
			add_token(&tokens, new_token(TK_WORD, ft_substr(line, i, len)));
			i += len;
		}
	}
	return (tokens);
}