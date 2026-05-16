#include "minishell.h"
/*
** is_var_start() dit si un caractere peut commencer un nom de variable.
**
** Exemple complet avec l'evolution des variables :
**   c = 'U'
**   ft_isalpha(c) retourne 1, donc la fonction retourne 1
**
**   c = '_'
**   c == '_' est vrai, donc la fonction retourne 1
**
**   c = '1'
**   ft_isalpha(c) retourne 0 et c != '_', donc retourne 0
*/
/*
** LOGIQUE DE LA FONCTION is_var_start()
**
** Role: dire si un caractere peut commencer une variable shell.
** Pourquoi: $1 ou $- ne sont pas lus comme $VAR dans cette implementation
** obligatoire.
** Exemple: U et _ sont valides, 1 ne l est pas.
*/
int	is_var_start(char c)
{
	return (ft_isalpha(c) || c == '_');
}

/*
** is_var_char() dit si un caractere peut faire partie d'un nom de variable.
**
** Exemple complet avec l'evolution des variables :
**   c = '4'
**   ft_isalnum(c) retourne 1, donc la fonction retourne 1
**
**   c = '_'
**   c == '_' est vrai, donc la fonction retourne 1
**
**   c = '-'
**   ft_isalnum(c) retourne 0 et c != '_', donc retourne 0
*/
/*
** LOGIQUE DE LA FONCTION is_var_char()
**
** Role: dire si un caractere peut continuer un nom de variable.
** Pourquoi: l expander doit savoir jusqu ou lire apres $.
** Exemple: dans USER_42, tous les caracteres apres U sont acceptes.
*/
int	is_var_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

/*
** get_env_value() cherche la valeur d'une variable dans shell->env.
**
** Exemple complet avec l'evolution des variables :
**   name = "USER"
**   shell->env = ["PATH=/bin", "USER=krimi", NULL]
**
**   len = ft_strlen(name)
**     len = 4
**
**   i = 0:
**     shell->env[0] = "PATH=/bin"
**     les 4 premiers caracteres ne valent pas USER
**
**   i = 1:
**     shell->env[1] = "USER=krimi"
**     ft_strncmp trouve USER et shell->env[1][4] vaut '='
**
**   return (shell->env[i] + len + 1)
**     retourne un pointeur vers "krimi"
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
** Exemple complet avec l'evolution des variables :
**   result = "code:"
**   shell->exit_code = 127
**
**   code = ft_itoa(shell->exit_code)
**     code = "127"
**
**   result = safe_strjoin(result, code)
**     l'ancien result est libere
**     result devient "code:127"
**
**   free(code)
**     code est libere, car ft_itoa l'avait malloc
**
**   return (result)
**     retourne "code:127"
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
** append_env_var() expanse une variable d'environnement.
**
** Exemple complet avec l'evolution des variables :
**   arg = "$HOME/a"
**   shell->env contient "HOME=/home/krimi"
**   result = "hello "
**   *i = 1, donc arg[*i] = 'H' (le '$' a deja ete saute)
**
**   start = *i
**     start = 1
**
**   while (is_var_char(arg[*i]))
**     *i avance sur H, O, M, E
**     *i = 5, donc arg[*i] = '/'
**
**   name = ft_substr(arg, start, *i - start)
**     name = "HOME"
**
**   value = get_env_value(name, shell)
**     value = "/home/krimi"
**
**   result = safe_strjoin(result, value)
**     result = "hello /home/krimi"
**
**   free(name)
**     name est libere
**
**   return (result)
**     renvoie "hello /home/krimi" et *i pointe toujours sur '/'
**
** Quand cette fonction est appelee, le '$' a deja ete saute.
** arg[*i] pointe donc sur le premier caractere du nom de variable.
** La fonction avance i jusqu'a la fin du nom, extrait ce nom, cherche sa
** valeur dans shell->env, puis ajoute cette valeur a result.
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
