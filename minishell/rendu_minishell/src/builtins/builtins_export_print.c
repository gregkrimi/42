#include "minishell.h"
/*
** export_strcmp() compare deux strings comme strcmp().
**
** Exemple :
**   export_strcmp("A=1", "B=2") retourne une valeur negative.
*/
int	export_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

/*
** copy_env_ptrs() copie seulement les pointeurs de shell->env.
**
** Pourquoi ne pas dupliquer les strings ?
** On veut juste trier l'affichage de export, pas modifier l'environnement.
** Copier les pointeurs suffit et evite plein de malloc inutiles.
**
** Exemple :
**   cree un tableau temporaire pour trier sans modifier shell->env.
*/
char	**copy_env_ptrs(char **env)
{
	unsigned int	i;
	char			**copy;

	i = 0;
	while (env && env[i])
		i++;
	copy = malloc(sizeof(char *) * (i + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (env && env[i])
	{
		copy[i] = env[i];
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

/*
** sort_env_ptrs() trie le tableau temporaire utilise par export.
**
** Le tri se fait sur la copie des pointeurs.
** shell->env garde donc son ordre original, ce qui evite de modifier l'etat
** du shell juste pour un affichage.
**
** Exemple :
**   ["B=2", "A=1"] devient ["A=1", "B=2"].
*/
void	sort_env_ptrs(char **tab)
{
	unsigned int	i;
	unsigned int	j;
	char			*tmp;

	i = 0;
	while (tab && tab[i])
	{
		j = i + 1;
		while (tab[j])
		{
			if (export_strcmp(tab[i], tab[j]) > 0)
			{
				tmp = tab[i];
				tab[i] = tab[j];
				tab[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

/*
** print_export_entry() affiche une seule entree au format bash.
**
** Si la variable contient '=', on affiche la valeur entre guillemets.
** Si elle n'a pas de '=', elle est exportee sans valeur et env ne l'affiche
** pas, mais export doit quand meme l'afficher.
**
** Exemple :
**   USER=krimi devient declare -x USER="krimi".
**   EMPTY devient declare -x EMPTY.
*/
void	print_export_entry(char *entry)
{
	unsigned int	j;

	j = 0;
	ft_putstr_fd("declare -x ", 1);
	while (entry[j] && entry[j] != '=')
	{
		ft_putchar_fd(entry[j], 1);
		j++;
	}
	if (entry[j] == '=')
	{
		ft_putstr_fd("=\"", 1);
		j++;
		while (entry[j])
		{
			if (entry[j] == '"' || entry[j] == '\\')
				ft_putchar_fd('\\', 1);
			ft_putchar_fd(entry[j], 1);
			j++;
		}
		ft_putstr_fd("\"", 1);
	}
	ft_putstr_fd("\n", 1);
}

/*
** ft_export_print() affiche les variables exportees sans argument.
**
** Exemple :
**   export seul affiche shell->env trie avec le prefixe declare -x.
*/
void	ft_export_print(t_shell *shell)
{
	unsigned int	i;
	char			**sorted;

	i = 0;
	sorted = copy_env_ptrs(shell->env);
	if (!sorted)
		return ;
	sort_env_ptrs(sorted);
	while (sorted[i])
	{
		print_export_entry(sorted[i]);
		i++;
	}
	free(sorted);
}
