#include "minishell.h"
/*
** handle_dollar() gere le cas ou expand_arg rencontre un '$'.
**
** Exemple :
**   "$?" ajoute le dernier code retour.
**   "$USER" ajoute la valeur de USER.
*/
char	*handle_dollar(char *result, char *arg, int *i, t_shell *shell)
{
	(*i)++;
	if (arg[*i] == '?')
	{
		(*i)++;
		return (append_exit_code(result, shell));
	}
	if (is_var_start(arg[*i]))
		return (append_env_var(result, arg, i, shell));
	return (append_char(result, '$'));
}
