#include "minishell.h"
/*
** handle_dollar() gere le cas ou expand_arg rencontre un '$'.
**
** Exemple complet avec l'evolution des variables :
**   arg = "$USER/test"
**   result = "path="
**   *i = 0, donc arg[*i] = '$'
**
**   (*i)++
**     *i = 1, donc arg[*i] = 'U'
**
**   is_var_start(arg[*i]) est vrai:
**     append_env_var lit USER, ajoute sa valeur a result
**     *i pointe ensuite sur '/'
**
**   si arg = "$?":
**     apres (*i)++, arg[*i] = '?'
**     append_exit_code ajoute shell->exit_code a result
**
**   si arg = "$-":
**     '-' ne demarre pas une variable, donc on copie seulement '$'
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
