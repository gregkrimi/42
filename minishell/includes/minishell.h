#ifndef MINISHELL_H
#	define MINISHELL_H

#	include <stdio.h>
#	include <stdlib.h>
#	include <unistd.h>
#	include <string.h>
#	include <readline/readline.h>
#	include <readline/history.h>

#	include "libft.h"

/* Types de morceaux d'une ligne de commande */
typedef	enum	e_token_type
{
	TK_WORD,
	TK_PIPE,
	TK_REDIR_IN,
	TK_REDIR_OUT,
	TK_HEREDOC,
	TK_APPEND,
}	t_token_type;

/* Un morceau de la ligne : son type (WORD, PIPE...) et sa valeur ("ls", "|") */
typedef	struct s_token
{
	t_token_type	type;
	char			*value;
	struct s_token	*next;
}	t_token;

/* Structure principale : l'environnement et le code de retour de la derniere commande */
typedef	struct s_shell
{
	char	**env;
	int		exit_code;
}	t_shell;


/* FUNCTIONS */
int	word_len(char *line, int i);
t_token	*lexer(char *line);


#endif