#include "minishell.h"
/*
** set_env_value() construit une string "NAME=value" puis appelle ft_export().
**
** Exemple :
**   set_env_value(shell, "PWD", "/tmp") ajoute ou remplace PWD=/tmp.
*/
static int	set_env_value(t_shell *shell, char *name, char *value)
{
	char	*prefix;
	char	*entry;
	int		ret;

	prefix = ft_strjoin(name, "=");
	if (!prefix)
		return (1);
	entry = ft_strjoin(prefix, value);
	free(prefix);
	if (!entry)
		return (1);
	ret = ft_export(shell, entry);
	free(entry);
	return (ret);
}

/*
** check_cd_args() verifie les erreurs d'arguments de cd.
**
** Exemple :
**   cd sans argument retourne une erreur.
**   cd a b retourne "too many arguments" avec le code 2.
*/
static int	check_cd_args(t_cmd *cmds)
{
	if (!cmds->args[1])
	{
		ft_putstr_fd("minishell: cd: expected argument\n", 2);
		return (1);
	}
	if (cmds->args[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (2);
	}
	return (0);
}

/*
** get_old_pwd() recupere le dossier courant ou l'ancien PWD de l'env.
**
** Exemple :
**   avant cd /tmp, cette fonction peut retourner le dossier actuel.
*/
static char	*get_old_pwd(t_shell *shell)
{
	char	*old_pwd;
	char	*env_pwd;

	old_pwd = getcwd(NULL, 0);
	if (!old_pwd)
	{
		env_pwd = get_env_value("PWD", shell);
		if (env_pwd)
			old_pwd = ft_strdup(env_pwd);
	}
	return (old_pwd);
}

/*
** finish_cd() met a jour OLDPWD/PWD puis libere les chemins temporaires.
**
** Exemple :
**   apres cd /tmp, OLDPWD prend l'ancien chemin et PWD vaut /tmp.
*/
static int	finish_cd(t_shell *shell, char *old_pwd, char *new_pwd)
{
	int	ret;

	ret = 0;
	if (old_pwd && set_env_value(shell, "OLDPWD", old_pwd))
		ret = 1;
	if (set_env_value(shell, "PWD", new_pwd))
		ret = 1;
	free(old_pwd);
	free(new_pwd);
	return (ret);
}

/*
** ft_cd() change le repertoire courant du shell parent.
**
** Exemple :
**   cd /tmp change vraiment le dossier du minishell.
*/
int	ft_cd(t_cmd *cmds, t_shell *shell)
{
	char	*old_pwd;
	char	*new_pwd;
	int		ret;

	ret = check_cd_args(cmds);
	if (ret)
		return (ret);
	old_pwd = get_old_pwd(shell);
	if (chdir(cmds->args[1]) == -1)
	{
		perror("minishell: cd");
		free(old_pwd);
		return (1);
	}
	new_pwd = getcwd(NULL, 0);
	if (!new_pwd)
	{
		perror("minishell: cd");
		free(old_pwd);
		return (1);
	}
	return (finish_cd(shell, old_pwd, new_pwd));
}
