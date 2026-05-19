#include "minishell.h"
/*
** remove_env_entry() libere une entree puis decale le tableau vers la gauche.
**
** Exemple complet avec l'evolution des variables :
**   shell->env = ["A=1", "B=2", NULL]
**   i = 0
**
**   free(shell->env[i])
**     libere "A=1"
**
**   boucle de decalage:
**     shell->env[0] = shell->env[1], donc "B=2"
**     i devient 1
**
**   shell->env[1] = NULL
**     shell->env devient ["B=2", NULL]
*/
/*
** LOGIQUE DE LA FONCTION remove_env_entry()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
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
** Exemple complet avec l'evolution des variables :
**   shell->env = ["PATH=/bin", "HOME=/home/krimi", NULL]
**   var = "PATH"
**
**   is_valid_unset_name(var)
**     retourne 1
**
**   key_len = ft_strlen(var)
**     key_len = 4
**
**   i = 0:
**     env_name_match("PATH=/bin", "PATH", 4) retourne 1
**     remove_env_entry(shell, 0) supprime PATH
**
**   avec var = "DOES_NOT_EXIST":
**     la boucle ne trouve rien et retourne 0
*/
/*
** LOGIQUE DE LA FONCTION ft_unset()
**
** Role: supprimer une variable de shell->env.
** Pourquoi: les commandes futures et les expansions ne doivent plus la voir.
** La fonction valide le nom puis decale le tableau vers la gauche.
** Exemple: unset HOME retire HOME si elle existe.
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
