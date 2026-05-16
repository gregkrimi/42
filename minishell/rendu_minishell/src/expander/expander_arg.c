#include "minishell.h"
/*
** append_expanded_char() copie un caractere normal dans le resultat.
**
** Exemple :
**   result = "ec", c = 'h' -> result devient "ech".
*/
static int	append_expanded_char(char **result, char c)
{
	*result = append_char(*result, c);
	if (!*result)
		return (1);
	return (0);
}

/*
** process_expand_char() traite un caractere de l'argument brut.
**
** Exemple :
**   dans "$USER", le '$' est envoye vers handle_dollar().
**   dans "'$USER'", les caracteres sont copies sans expansion.
*/
static int	process_expand_char(t_expand_state *state)
{
	int	copy;

	copy = 1;
	if (state->arg[state->i] == '\'' || state->arg[state->i] == '"')
		update_quote(state->arg[state->i], &state->quote, &copy);
	if (copy && state->arg[state->i] == '$' && state->quote != Q_SINGLE)
	{
		state->result = handle_dollar(state->result, state->arg,
				&state->i, state->shell);
		if (!state->result)
			return (1);
		return (0);
	}
	if (copy && append_expanded_char(&state->result, state->arg[state->i]))
		return (1);
	state->i++;
	return (0);
}

/*
** expand_arg() transforme un argument brut en argument pret a executer.
**
** Exemple :
**   "$USER" devient "krimi".
**   "'$USER'" devient "$USER".
*/
char	*expand_arg(char *arg, t_shell *shell)
{
	t_expand_state	state;

	state.arg = arg;
	state.i = 0;
	state.shell = shell;
	state.quote = Q_NONE;
	state.result = ft_strdup("");
	if (!state.result)
		return (NULL);
	while (state.arg && state.arg[state.i])
	{
		if (process_expand_char(&state))
			return (NULL);
	}
	return (state.result);
}
