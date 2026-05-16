#include "minishell.h"
/*
** replace_export_var() remplace une variable existante si besoin.
**
** Exemple :
**   si PATH existe, export PATH=/tmp remplace son ancienne valeur.
**   export PATH sans '=' ne remplace pas une valeur existante.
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
** Exemple :
**   ["A=1", "B=2", NULL] retourne 2.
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
** Exemple :
**   copie A=1 et B=2 avant d'ajouter une nouvelle variable.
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
** Exemple :
**   export NEW=42 agrandit shell->env et ajoute "NEW=42".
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
** Exemple :
**   export A=1 ajoute A si elle n'existe pas.
**   export A=2 remplace sa valeur.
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
