#include "minishell.h"
/*
** print_identifier_error() affiche l'erreur commune a export et unset.
**
** Pourquoi une fonction commune ?
** export et unset utilisent le meme style d'erreur bash quand le nom de
** variable est invalide.
**
** Exemple :
**   export 1ABC affiche "not a valid identifier" sur stderr.
*/
int	print_identifier_error(char *cmd, char *var)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": `", 2);
	ft_putstr_fd(var, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
	return (1);
}

/*
** is_valid_export_name() verifie que le nom donne a export est valide.
**
** Pour export, la partie avant '=' doit etre un nom de variable valide.
** La valeur apres '=' peut contenir presque n'importe quoi, donc on s'arrete
** au premier '='.
**
** Exemple :
**   "A=1" est valide.
**   "1A=1" est invalide.
*/
int	is_valid_export_name(char *var)
{
	int	i;

	if (!var || (!ft_isalpha(var[0]) && var[0] != '_'))
		return (0);
	i = 1;
	while (var[i] && var[i] != '=')
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

/*
** is_valid_unset_name() verifie le nom donne a unset.
**
** Pour unset, il n'y a pas de valeur. Toute la string doit donc etre un nom
** de variable valide.
**
** Exemple :
**   "HOME" est valide.
**   "HOME=/tmp" est invalide pour unset.
*/
int	is_valid_unset_name(char *var)
{
	int	i;

	if (!var || (!ft_isalpha(var[0]) && var[0] != '_'))
		return (0);
	i = 1;
	while (var[i])
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

/*
** env_name_match() compare un nom de variable avec une entree de l'env.
**
** On accepte deux formes stockees dans shell->env :
**   - NAME=value
**   - NAME
**
** On refuse NAME2 quand on cherche NAME, d'ou le test sur env[len].
**
** Exemple :
**   env="PATH=/bin", name="PATH", len=4 retourne 1.
**   env="PATH2=/bin", name="PATH", len=4 retourne 0.
*/
int	env_name_match(char *env, char *name, unsigned int len)
{
	if (ft_strncmp(env, name, len) == 0 && (env[len] == '='
			|| env[len] == '\0'))
		return (1);
	return (0);
}

/*
** get_export_key_len() recupere la longueur du nom avant '='.
**
** Cette longueur sert a savoir quelle variable remplacer dans shell->env.
** export A=1 doit remplacer A, mais pas AB.
**
** Exemple :
**   "USER=krimi" retourne 4.
**   "EMPTY" retourne 5.
*/
unsigned int	get_export_key_len(char *var)
{
	char	*equal;

	equal = ft_strchr(var, '=');
	if (equal)
		return (equal - var);
	return (ft_strlen(var));
}
