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
** Exemple :
**   dir = "/bin", cmd = "ls" -> "/bin/ls".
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
** Exemple :
**   "/bin/ls" executable est retourne.
**   un fichier existant sans droit X est garde pour l'erreur 126.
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
** Exemple :
**   avec PATH=/bin:/usr/bin, cherche ls dans /bin puis /usr/bin.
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
** Exemple :
**   "ls" peut retourner "/bin/ls".
**   "./script.sh" est teste directement car il contient '/'.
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
