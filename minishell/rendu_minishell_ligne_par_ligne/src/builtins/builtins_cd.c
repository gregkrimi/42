#include "minishell.h"
/*
** set_env_value() construit une string "NAME=value" puis appelle ft_export().
**
** Exemple complet avec l'evolution des variables :
**   name = "PWD"
**   value = "/tmp"
**
**   prefix = ft_strjoin(name, "=")
**     prefix = "PWD="
**
**   entry = ft_strjoin(prefix, value)
**     entry = "PWD=/tmp"
**
**   ret = ft_export(shell, entry)
**     ajoute ou remplace PWD dans shell->env
**
**   free(entry)
**   return (ret)
*/
/*
** LOGIQUE DE LA FONCTION set_env_value()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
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
** prepare_cd_target() verifie les arguments et choisit la cible de cd.
**
** Exemple complet avec l'evolution des variables :
**   cmds->args = ["cd", NULL]
**     cmds->args[1] n'existe pas
**     *target recoit la valeur de HOME
**     retourne 0 si HOME existe
**
**   cmds->args = ["cd", "a", "b", NULL]
**     cmds->args[2] existe
**     affiche "too many arguments"
**     retourne 2
**
**   cmds->args = ["cd", "/tmp", NULL]
**     cmds->args[1] existe
**     *target recoit "/tmp"
**     retourne 0
**
**   si HOME existe mais vaut "":
**     *target recoit "." pour garder le dossier courant et reussir
**
**   si HOME n'existe pas:
**     affiche "HOME not set"
**     retourne 1 pour signaler l'erreur
*/
/*
** LOGIQUE DE LA FONCTION prepare_cd_target()
**
** Role: refuser les arguments en trop et preparer le chemin cible.
** Pourquoi: cd sans argument doit utiliser HOME, mais cd a b reste une
** erreur. Si HOME est vide, "." permet de faire un cd sans deplacement.
** Exemple: avec HOME=/home/krimi, cd seul met *target sur /home/krimi.
*/
static int	prepare_cd_target(t_cmd *cmds, t_shell *shell, char **target)
{
	*target = cmds->args[1];
	if (cmds->args[1] && cmds->args[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (2);
	}
	if (*target)
		return (0);
	*target = get_env_value("HOME", shell);
	if (!*target)
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", 2);
		return (1);
	}
	if ((*target)[0] == '\0')
		*target = ".";
	return (0);
}

/*
** get_old_pwd() recupere le dossier courant ou l'ancien PWD de l'env.
**
** Exemple complet avec l'evolution des variables :
**   old_pwd = getcwd(NULL, 0)
**     si getcwd reussit, old_pwd contient le chemin courant
**
**   si getcwd echoue:
**     env_pwd = get_env_value("PWD", shell)
**     si PWD existe, old_pwd = ft_strdup(env_pwd)
**
**   return (old_pwd)
**     retourne une string malloc ou NULL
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
** Exemple complet avec l'evolution des variables :
**   old_pwd = "/home/krimi"
**   new_pwd = "/tmp"
**   ret = 0
**
**   set_env_value(shell, "OLDPWD", old_pwd)
**     shell->env recoit OLDPWD=/home/krimi
**
**   set_env_value(shell, "PWD", new_pwd)
**     shell->env recoit PWD=/tmp
**
**   free(old_pwd)
**   free(new_pwd)
**   return (ret)
*/
/*
** LOGIQUE DE LA FONCTION finish_cd()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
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
** Exemple complet avec l'evolution des variables :
**   cmds->args = ["cd", "/tmp", NULL]
**
**   ret = prepare_cd_target(cmds, shell, &target)
**     target vaut "/tmp", ou HOME si la commande etait juste "cd"
**     ret = 0 si les arguments sont valides
**
**   old_pwd = get_old_pwd(shell)
**     old_pwd contient l'ancien dossier
**
**   chdir(target)
**     change le dossier courant du minishell
**
**   new_pwd = getcwd(NULL, 0)
**     new_pwd contient "/tmp"
**
**   finish_cd(shell, old_pwd, new_pwd)
**     met a jour OLDPWD et PWD, puis libere les deux chemins
*/
/*
** LOGIQUE DE LA FONCTION ft_cd()
**
** Role: changer le repertoire courant du minishell.
** Pourquoi: cd doit s executer dans le parent; sinon le changement
** disparaitrait avec le child.
** La fonction met a jour OLDPWD et PWD apres chdir.
** Exemple: cd /tmp change vraiment le dossier des prochains prompts.
** Exemple: cd sans argument change vers HOME.
*/
int	ft_cd(t_cmd *cmds, t_shell *shell)
{
	char	*old_pwd;
	char	*new_pwd;
	char	*target;
	int		ret;

	ret = prepare_cd_target(cmds, shell, &target);
	if (ret)
		return (ret);
	old_pwd = get_old_pwd(shell);
	if (chdir(target) == -1)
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
