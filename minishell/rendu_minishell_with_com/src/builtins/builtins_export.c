#include "minishell.h"
/*
** replace_export_var() remplace une variable existante si besoin.
**
** Exemple complet avec l'evolution des variables :
**   shell->env = ["PATH=/bin", "HOME=/home/krimi", NULL]
**   var = "PATH=/tmp"
**   key_len = 4
**   i = 0
**
**   env_name_match(shell->env[0], var, key_len)
**     trouve PATH
**
**   ft_strchr(var, '=')
**     trouve '=', donc on doit remplacer la valeur
**
**   new_var = ft_strdup(var)
**     new_var = "PATH=/tmp"
**
**   free(shell->env[i])
**   shell->env[i] = new_var
**     PATH=/bin devient PATH=/tmp
**
**   return (0)
**
**   si var = "PATH" sans '=':
**     la variable existe deja, on retourne 0 sans remplacer sa valeur
*/
/*
** LOGIQUE DE LA FONCTION replace_export_var()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
*/
static int	replace_export_var(t_shell *shell, char *var, unsigned int key_len)
{
	unsigned int	i;
	char			*new_var;

	i = 0;
	while (shell->env && shell->env[i])
	{
		if (env_name_match(shell->env[i], var, key_len))
		{
			if (!ft_strchr(var, '='))
				return (0);
			new_var = ft_strdup(var);
			if (!new_var)
				return (1);
			free(shell->env[i]);
			shell->env[i] = new_var;
			return (0);
		}
		i++;
	}
	return (-1);
}

/*
** count_env() compte les entrees du tableau d'environnement.
**
** Exemple complet avec l'evolution des variables :
**   env = ["A=1", "B=2", NULL]
**   i = 0
**
**   env[0] existe, i devient 1
**   env[1] existe, i devient 2
**   env[2] vaut NULL, la boucle s'arrete
**
**   return (i)
**     retourne 2
*/
/*
** LOGIQUE DE LA FONCTION count_env()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
*/
static unsigned int	count_env(char **env)
{
	unsigned int	i;

	i = 0;
	while (env && env[i])
		i++;
	return (i);
}

/*
** copy_env_to_new_tab() copie les anciens pointeurs vers le nouveau tableau.
**
** Exemple complet avec l'evolution des variables :
**   env = ["A=1", "B=2", NULL]
**   new_tab = tableau assez grand deja malloc
**   i = 0
**
**   premier tour:
**     new_tab[0] = env[0], donc "A=1"
**
**   deuxieme tour:
**     new_tab[1] = env[1], donc "B=2"
**
**   return (i)
**     retourne 2, l'index ou ajouter la nouvelle variable
*/
/*
** LOGIQUE DE LA FONCTION copy_env_to_new_tab()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
*/
static unsigned int	copy_env_to_new_tab(char **new_tab, char **env)
{
	unsigned int	i;

	i = 0;
	while (env && env[i])
	{
		new_tab[i] = env[i];
		i++;
	}
	return (i);
}

/*
** append_export_var() ajoute une nouvelle entree a shell->env.
**
** Exemple complet avec l'evolution des variables :
**   shell->env = ["A=1", NULL]
**   var = "NEW=42"
**
**   count_env(shell->env) retourne 1
**   new_tab = malloc(sizeof(char *) * 3)
**     place pour A=1, NEW=42 et NULL
**
**   i = copy_env_to_new_tab(new_tab, shell->env)
**     new_tab[0] = "A=1", i = 1
**
**   new_tab[i] = ft_strdup(var)
**     new_tab[1] = "NEW=42"
**
**   new_tab[i + 1] = NULL
**   free(shell->env)
**   shell->env = new_tab
*/
/*
** LOGIQUE DE LA FONCTION append_export_var()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
*/
static int	append_export_var(t_shell *shell, char *var)
{
	unsigned int	i;
	char			**new_tab;

	new_tab = malloc(sizeof(char *) * (count_env(shell->env) + 2));
	if (!new_tab)
		return (1);
	i = copy_env_to_new_tab(new_tab, shell->env);
	new_tab[i] = ft_strdup(var);
	if (!new_tab[i])
	{
		free(new_tab);
		return (1);
	}
	new_tab[i + 1] = NULL;
	free(shell->env);
	shell->env = new_tab;
	return (0);
}

/*
** ft_export() ajoute ou modifie une entree exportee dans shell->env.
**
** Exemple complet avec l'evolution des variables :
**   var = "A=1"
**
**   is_valid_export_name(var)
**     retourne 1 si le nom A est valide
**
**   key_len = get_export_key_len(var)
**     key_len = 1
**
**   ret = replace_export_var(shell, var, key_len)
**     si A existe deja, ret vaut 0 apres remplacement
**     si A n'existe pas, ret vaut -1
**
**   si ret == -1:
**     append_export_var(shell, var) ajoute "A=1"
*/
/*
** LOGIQUE DE LA FONCTION ft_export()
**
** Role: ajouter ou remplacer une variable exportee.
** Pourquoi: shell->env est le tableau donne ensuite a execve.
** export NAME sans = garde une variable exportee sans valeur, export
** NAME=value remplace ou ajoute.
** Exemple: export PATH=/tmp remplace PATH.
*/
int	ft_export(t_shell *shell, char *var)
{
	int				ret;
	unsigned int	key_len;

	if (!is_valid_export_name(var))
		return (print_identifier_error("export", var));
	key_len = get_export_key_len(var);
	ret = replace_export_var(shell, var, key_len);
	if (ret != -1)
		return (ret);
	return (append_export_var(shell, var));
}
