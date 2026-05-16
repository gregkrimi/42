#include "minishell.h"
/*
** append_expanded_char() copie un caractere normal dans le resultat.
**
** Exemple complet avec l'evolution des variables :
**   *result = "ec"
**   c = 'h'
**
**   append_char(*result, c)
**     libere "ec" et retourne "ech"
**
**   *result = "ech"
**   la fonction retourne 0 si malloc a reussi.
*/
/*
** LOGIQUE DE LA FONCTION append_expanded_char()
**
** Role: copier un caractere normal pendant l expansion.
** Pourquoi: separer ce petit cas permet de gerer proprement l erreur malloc.
** Exemple: dans echo, les lettres e, c, h, o sont simplement copiees.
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
** Exemple complet avec l'evolution des variables :
**   state->arg = "\"$USER\""
**   state->i = 0, state->quote = Q_NONE, state->result = ""
**
**   au premier '"':
**     copy = 1 puis update_quote met quote = Q_DOUBLE et copy = 0
**     la quote n'est pas copiee, puis state->i devient 1
**
**   sur '$':
**     quote = Q_DOUBLE, donc l'expansion est autorisee
**     handle_dollar lit USER, ajoute sa valeur a result
**     state->i pointe ensuite apres USER
**
**   au dernier '"':
**     update_quote remet quote = Q_NONE et copy = 0
**     la quote n'est pas copiee.
*/
/*
** LOGIQUE DE LA FONCTION process_expand_char()
**
** Role: traiter un caractere d argument selon le contexte.
** Il met a jour les quotes, expanse $ hors quote simple, ou copie le
** caractere.
** Pourquoi: l expansion depend de l etat courant: hors quote, quote simple
** ou quote double.
** Exemple: "$USER" expanse USER, mais '$USER' garde $USER.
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
** Exemple complet avec l'evolution des variables :
**   arg = "\"$USER\""
**   shell->env contient "USER=krimi"
**
**   state.arg = arg
**   state.i = 0
**   state.quote = Q_NONE
**   state.result = ""
**
**   boucle:
**     '"' ouvre Q_DOUBLE et n'est pas copiee
**     '$USER' devient "krimi"
**     '"' ferme Q_DOUBLE et n'est pas copiee
**
**   return (state.result)
**     retourne "krimi"
**
**   avec arg = "'$USER'", quote = Q_SINGLE bloque l'expansion.
**   le resultat devient "$USER".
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
