#include "minishell.h"
/*
** print_command_not_found() affiche la bonne erreur quand find_path()
** ne trouve pas de chemin executable.
**
** Deux cas :
**   nosuchcommand    -> command not found
**   ./doesnotexist   -> No such file or directory
**
** Pourquoi faire la difference ?
** Bash ne donne pas le meme message quand l'utilisateur donne un chemin
** explicite avec '/'.
**
** Exemple :
**   nosuchcmd affiche "command not found".
**   ./missing affiche "No such file or directory".
**
** Exemple complet avec l'evolution des variables :
**   cmd = "./missing"
**
**   ft_strchr(cmd, '/') trouve '/'
**     affiche "minishell: ./missing: No such file or directory"
**     return
**
**   avec cmd = "nosuchcmd":
**     aucun '/' n'est trouve
**     affiche "minishell: nosuchcmd: command not found"
*/
/*
** LOGIQUE DE LA FONCTION print_command_not_found()
**
** Role: afficher l erreur adaptee quand find_path echoue.
** Pourquoi: bash differencie une commande simple introuvable et un chemin
** explicite manquant.
** Exemple: nosuchcmd -> command not found, ./missing -> No such file or
** directory.
*/
void	print_command_not_found(char *cmd)
{
	if (ft_strchr(cmd, '/'))
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		return ;
	}
	ft_putstr_fd("minishell: ", 2);
	if (cmd)
		ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": command not found\n", 2);
}

/*
** build_path_candidate() construit "dossier/commande".
**
** Exemple complet avec l'evolution des variables :
**   dir = "/bin"
**   cmd = "ls"
**
**   tmp = ft_strjoin(dir, "/")
**     tmp = "/bin/"
**
**   full_path = ft_strjoin(tmp, cmd)
**     full_path = "/bin/ls"
**
**   free(tmp)
**     libere la string intermediaire
**
**   return (full_path)
*/
static char	*build_path_candidate(char *dir, char *cmd)
{
	char	*tmp;
	char	*full_path;

	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	full_path = ft_strjoin(tmp, cmd);
	free(tmp);
	return (full_path);
}

/*
** test_path_candidate() garde le premier chemin existant non executable.
**
** Exemple complet avec l'evolution des variables :
**   full_path = "/bin/ls"
**   *permission_path = NULL
**
**   access(full_path, X_OK) == 0
**     le fichier existe et est executable
**     retourne full_path
**
**   avec full_path = "./script" sans droit X:
**     X_OK echoue mais F_OK reussit
**     *permission_path devient full_path
**     retourne NULL pour continuer la recherche
*/
static char	*test_path_candidate(char *full_path, char **permission_path)
{
	if (access(full_path, X_OK) == 0)
		return (full_path);
	if (!*permission_path && access(full_path, F_OK) == 0)
		*permission_path = full_path;
	else
		free(full_path);
	return (NULL);
}

/*
** search_path_dirs() cherche la commande dans les dossiers du PATH.
**
** Exemple complet avec l'evolution des variables :
**   dirs = ["/bin", "/usr/bin", NULL]
**   cmd = "ls"
**   permission_path = NULL
**   i = 0
**
**   i = 0:
**     full_path = build_path_candidate("/bin", "ls")
**     full_path = "/bin/ls"
**     test_path_candidate retourne "/bin/ls" si executable
**
**   si rien n'est trouve:
**     i avance dans tous les dossiers
**     ft_free_tab(dirs) libere le tableau de PATH
**     retourne permission_path ou NULL
*/
static char	*search_path_dirs(char **dirs, char *cmd)
{
	char			*full_path;
	char			*permission_path;
	char			*found;
	unsigned int	i;

	i = 0;
	permission_path = NULL;
	while (dirs[i])
	{
		full_path = build_path_candidate(dirs[i], cmd);
		if (!full_path)
			return (ft_free_tab(dirs), free(permission_path), NULL);
		found = test_path_candidate(full_path, &permission_path);
		if (found)
			return (ft_free_tab(dirs), free(permission_path), found);
		i++;
	}
	ft_free_tab(dirs);
	return (permission_path);
}

/*
** find_path() cherche le chemin executable d'une commande.
**
** Exemple complet avec l'evolution des variables :
**   cmd = "ls"
**   shell->env contient "PATH=/bin:/usr/bin"
**
**   ft_strchr(cmd, '/') retourne NULL
**     ce n'est pas un chemin explicite
**
**   path = get_env_value("PATH", shell)
**     path = "/bin:/usr/bin"
**
**   dirs = ft_split(path, ':')
**     dirs = ["/bin", "/usr/bin", NULL]
**
**   search_path_dirs(dirs, cmd)
**     retourne par exemple "/bin/ls"
**
**   avec cmd = "./script.sh":
**     le '/' est detecte, donc access(cmd, F_OK) est teste directement
*/
char	*find_path(char *cmd, t_shell *shell)
{
	char	*path;
	char	**dirs;

	if (!cmd || cmd[0] == '\0')
		return (NULL);
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, F_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	path = get_env_value("PATH", shell);
	if (!path)
		return (NULL);
	dirs = ft_split(path, ':');
	if (!dirs)
		return (NULL);
	return (search_path_dirs(dirs, cmd));
}
