#include "minishell.h"
/*
** update_quote() met a jour l'etat de quote pendant l'expansion.
**
** Exemple :
**   au premier '"' on passe en Q_DOUBLE.
**   au deuxieme '"' on revient en Q_NONE.
*/
void	update_quote(char c, t_quote *quote, int *copy)
{
	*copy = 0;
	if (c == '\'' && *quote == Q_NONE)
		*quote = Q_SINGLE;
	else if (c == '\'' && *quote == Q_SINGLE)
		*quote = Q_NONE;
	else if (c == '"' && *quote == Q_NONE)
		*quote = Q_DOUBLE;
	else if (c == '"' && *quote == Q_DOUBLE)
		*quote = Q_NONE;
	else
		*copy = 1;
}

/*
** has_unclosed_quotes() verifie si la ligne contient une quote non fermee.
**
** Exemple :
**   echo "hello retourne 1.
**   echo "hello" retourne 0.
*/
int	has_unclosed_quotes(char *line)
{
	int		i;
	t_quote	quote;

	i = 0;
	quote = Q_NONE;
	while (line && line[i])
	{
		if (line[i] == '\'' && quote == Q_NONE)
			quote = Q_SINGLE;
		else if (line[i] == '\'' && quote == Q_SINGLE)
			quote = Q_NONE;
		else if (line[i] == '"' && quote == Q_NONE)
			quote = Q_DOUBLE;
		else if (line[i] == '"' && quote == Q_DOUBLE)
			quote = Q_NONE;
		i++;
	}
	return (quote != Q_NONE);
}

/*
** arg_has_quotes() dit si l'argument brut contenait des quotes.
**
** Exemple :
**   "\"$EMPTY\"" retourne 1.
**   "$EMPTY" retourne 0.
*/
int	arg_has_quotes(char *arg)
{
	int	i;

	i = 0;
	while (arg && arg[i])
	{
		if (arg[i] == '\'' || arg[i] == '"')
			return (1);
		i++;
	}
	return (0);
}

/*
** remove_quotes_arg() retire seulement les quotes syntaxiques.
**
** Exemple :
**   "'hello world'" devient "hello world".
**   "\"$USER\"" garde le contenu deja expanse sans les quotes.
*/
char	*remove_quotes_arg(char *arg)
{
	int		i;
	int		copy;
	char	*result;
	t_quote	quote;

	i = 0;
	quote = Q_NONE;
	result = ft_strdup("");
	if (!result)
		return (NULL);
	while (arg && arg[i])
	{
		copy = 1;
		if (arg[i] == '\'' || arg[i] == '"')
			update_quote(arg[i], &quote, &copy);
		if (copy)
		{
			result = append_char(result, arg[i]);
			if (!result)
				return (NULL);
		}
		i++;
	}
	return (result);
}
