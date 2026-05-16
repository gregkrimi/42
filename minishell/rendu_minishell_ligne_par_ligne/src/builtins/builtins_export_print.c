#include "minishell.h"
/*
** export_strcmp() compare deux strings comme strcmp().
**
** Exemple complet avec l'evolution des variables :
**   s1 = "A=1"
**   s2 = "B=2"
**   i = 0
**
**   s1[0] vaut 'A' et s2[0] vaut 'B'
**     la boucle ne tourne pas car les caracteres different
**
**   return ((unsigned char)s1[i] - (unsigned char)s2[i])
**     retourne 'A' - 'B', donc une valeur negative
*/
/*
** LOGIQUE DE LA FONCTION export_strcmp()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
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
**
** Exemple complet avec l'evolution des variables :
**   env = ["B=2", "A=1", NULL]
**
**   premiere boucle:
**     i passe de 0 a 2 pour compter les entrees
**
**   copy = malloc(sizeof(char *) * (i + 1))
**     alloue 3 cases
**
**   deuxieme boucle:
**     copy[0] = env[0], donc pointe sur "B=2"
**     copy[1] = env[1], donc pointe sur "A=1"
**
**   copy[2] = NULL
**   return (copy)
**     les strings ne sont pas dupliquees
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
**
** Exemple complet avec l'evolution des variables :
**   tab = ["B=2", "A=1", NULL]
**   i = 0, j = 1
**
**   export_strcmp(tab[0], tab[1]) > 0
**     "B=2" est apres "A=1"
**
**   tmp = tab[0]
**   tab[0] = tab[1]
**   tab[1] = tmp
**
**   tab devient ["A=1", "B=2", NULL]
*/
/*
** LOGIQUE DE LA FONCTION sort_env_ptrs()
**
** Role: trier le tableau temporaire pour export.
** Pourquoi: bash affiche export par ordre alphabetique.
** Le tri echange seulement les pointeurs, pas les strings.
** Exemple: B=2, A=1 devient A=1, B=2.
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
**
** Exemple complet avec l'evolution des variables :
**   entry = "USER=krimi"
**   j = 0
**
**   affiche "declare -x "
**
**   boucle avant '=':
**     affiche U, S, E, R
**     j pointe ensuite sur '='
**
**   entry[j] == '=':
**     affiche "=\""
**     j avance sur k
**
**   boucle valeur:
**     affiche k, r, i, m, i
**
**   affiche "\"" puis "\n"
*/
/*
** LOGIQUE DE LA FONCTION print_export_entry()
**
** Role: afficher une entree au format declare -x.
** Pourquoi: export sans argument n a pas le meme affichage que env.
** Les valeurs sont mises entre guillemets et les guillemets/backslashs sont
** echappes.
** Exemple: USER=krimi devient declare -x USER="krimi".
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
**
** Exemple complet avec l'evolution des variables :
**   shell->env = ["B=2", "A=1", NULL]
**
**   sorted = copy_env_ptrs(shell->env)
**     sorted = ["B=2", "A=1", NULL]
**
**   sort_env_ptrs(sorted)
**     sorted devient ["A=1", "B=2", NULL]
**
**   boucle:
**     print_export_entry("A=1")
**     print_export_entry("B=2")
**
**   free(sorted)
**     libere seulement le tableau temporaire
*/
/*
** LOGIQUE DE LA FONCTION ft_export_print()
**
** Role: afficher export sans argument.
** Pourquoi: bash affiche les variables triees au format declare -x.
** La fonction trie une copie des pointeurs pour ne pas changer l ordre reel
** de shell->env.
** Exemple: USER=krimi devient declare -x USER="krimi".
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
