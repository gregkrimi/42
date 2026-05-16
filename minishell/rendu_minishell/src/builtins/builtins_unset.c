#include "minishell.h"
/*
** remove_env_entry() libere une entree puis decale le tableau vers la gauche.
**
** Exemple :
**   ["A=1", "B=2", NULL] avec i=0 devient ["B=2", NULL].
*/
static int	remove_env_entry(t_shell *shell, unsigned int i)
{
	free(shell->env[i]);
	while (shell->env[i + 1])
	{
		shell->env[i] = shell->env[i + 1];
		i++;
	}
	shell->env[i] = NULL;
	return (0);
}

/*
** ft_unset() supprime une variable d'environnement de shell->env.
**
** Exemple :
**   unset PATH retire PATH si elle existe.
**   unset DOES_NOT_EXIST ne change rien et retourne 0.
*/
int	ft_unset(t_shell *shell, char *var)
{
	unsigned int	key_len;
	unsigned int	i;

	if (!is_valid_unset_name(var))
		return (print_identifier_error("unset", var));
	i = 0;
	key_len = ft_strlen(var);
	while (shell->env && shell->env[i])
	{
		if (env_name_match(shell->env[i], var, key_len))
			return (remove_env_entry(shell, i));
		i++;
	}
	return (0);
}
