#include "minishell.h"
/*
** is_var_start() dit si un caractere peut commencer un nom de variable.
**
** Exemple :
**   'U' et '_' sont valides, '1' ne l'est pas.
*/
int	is_var_start(char c)
{
	return (ft_isalpha(c) || c == '_');
}

/*
** is_var_char() dit si un caractere peut faire partie d'un nom de variable.
**
** Exemple :
**   dans USER_42, tous les caracteres sont valides.
*/
int	is_var_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

/*
** get_env_value() cherche la valeur d'une variable dans shell->env.
**
** Exemple :
**   avec USER=krimi, get_env_value("USER") retourne "krimi".
*/
char	*get_env_value(char *name, t_shell *shell)
{
	unsigned int	i;
	unsigned int	len;

	i = 0;
	len = ft_strlen(name);
	while (shell->env && shell->env[i])
	{
		if (ft_strncmp(name, shell->env[i], len) == 0
			&& shell->env[i][len] == '=')
			return (shell->env[i] + len + 1);
		i++;
	}
	return (NULL);
}

/*
** append_exit_code() ajoute shell->exit_code a result.
**
** Exemple :
**   result = "code:", exit_code = 127 -> "code:127".
*/
char	*append_exit_code(char *result, t_shell *shell)
{
	char	*code;

	code = ft_itoa(shell->exit_code);
	if (!code)
	{
		free(result);
		return (NULL);
	}
	result = safe_strjoin(result, code);
	free(code);
	return (result);
}

/*
** append_env_var() lit un nom de variable depuis arg et ajoute sa valeur.
**
** Exemple :
**   dans "$HOME/a", lit HOME puis ajoute sa valeur a result.
*/
char	*append_env_var(char *result, char *arg, int *i, t_shell *shell)
{
	int		start;
	char	*name;
	char	*value;

	start = *i;
	while (is_var_char(arg[*i]))
		(*i)++;
	name = ft_substr(arg, start, *i - start);
	if (!name)
	{
		free(result);
		return (NULL);
	}
	value = get_env_value(name, shell);
	if (value)
		result = safe_strjoin(result, value);
	free(name);
	return (result);
}
