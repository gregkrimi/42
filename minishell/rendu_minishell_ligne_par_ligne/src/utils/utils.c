#include "minishell.h"
/*
** skip_quoted_word() saute le contenu d'une zone quotee.
**
** Exemple complet avec l'evolution des variables :
**   line = "echo \"hello world\" | wc"
**   i = 5, donc line[i] = '"'
**   quote = '"'
**
**   i++:
**     i = 6, premier caractere apres la quote ouvrante
**
**   while (line[i] && line[i] != quote)
**     i avance sur hello world
**
**   line[i] vaut quote:
**     i avance encore pour pointer apres la quote fermante
**
**   return (i)
**     retourne l'index de l'espace avant le pipe
*/
/*
** LOGIQUE DE LA FONCTION skip_quoted_word()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
*/
static int	skip_quoted_word(char *line, int i, char quote)
{
	i++;
	while (line[i] && line[i] != quote)
		i++;
	if (line[i] == quote)
		i++;
	return (i);
}

/*
** word_len() calcule la taille du prochain WORD dans la ligne.
**
** Exemple complet avec l'evolution des variables :
**   line = "\"hello world\" | wc"
**   i = 0
**   start = 0
**
**   line[i] vaut '"':
**     skip_quoted_word saute jusqu'apres la quote fermante
**     i pointe sur l'espace avant le pipe
**
**   line[i] vaut espace:
**     la boucle s'arrete
**
**   return (i - start)
**     retourne 13, la taille de "\"hello world\""
*/
/*
** LOGIQUE DE LA FONCTION word_len()
**
** Role: calculer la longueur du prochain WORD pour le lexer.
** Pourquoi: les espaces et operateurs coupent un mot, mais pas ceux entre
** quotes.
** La fonction saute les zones quotees sans les supprimer.
** Exemple: "hello world" reste un seul WORD.
*/
int	word_len(char *line, int i)
{
	int	start;

	start = i;
	while (line[i])
	{
		if (line[i] == '\'')
			i = skip_quoted_word(line, i, '\'');
		else if (line[i] == '"')
			i = skip_quoted_word(line, i, '"');
		else if (line[i] == ' ' || line[i] == '\t'
			|| line[i] == '|' || line[i] == '<' || line[i] == '>')
			break ;
		else
			i++;
	}
	return (i - start);
}

/*
** ft_copy_env() copie envp dans un nouveau tableau modifiable.
**
** envp est l'environnement recu par main().
** Il appartient au processus au lancement du programme.
**
** Pourquoi le copier ?
** Les builtins export/unset doivent modifier l'environnement du minishell.
** Si on travaillait directement sur envp, ce serait moins propre :
**   - on ne sait pas comment il a ete alloue
**   - on veut pouvoir agrandir/reduire notre tableau
**
** Exemple :
**   envp = ["PATH=/bin", "HOME=/home/krimi", NULL]
**
** Apres ft_copy_env :
**   shell.env = nouvelle copie malloc avec les memes strings dupliquees
**
** Exemple complet avec l'evolution des variables :
**   envp = ["PATH=/bin", "HOME=/home/krimi", NULL]
**
**   premiere boucle:
**     i passe de 0 a 2 pour compter les entrees
**
**   new_env = malloc(sizeof(char *) * (i + 1))
**     alloue 3 cases: deux variables + NULL
**
**   deuxieme boucle:
**     new_env[0] = ft_strdup("PATH=/bin")
**     new_env[1] = ft_strdup("HOME=/home/krimi")
**
**   new_env[2] = NULL
**   return (new_env)
**
** Important :
**   Chaque string est dupliquee avec ft_strdup().
**   A la fin du programme, ft_free_tab(shell.env) doit tout liberer.
*/
char	**ft_copy_env(char **envp)
{
	char			**new_env;
	unsigned int	i;

	i = 0;
	while (envp && (envp)[i])
	{
		i++;
	}
	new_env = malloc(sizeof(char *) * (i + 1));
	if (!new_env)
		return (NULL);
	i = 0;
	while (envp && (envp)[i])
	{
		new_env[i] = ft_strdup((envp)[i]);
		i++;
	}
	new_env[i] = NULL;
	return (new_env);
}

/*
** safe_strjoin() concatene s1 + s2 puis libere s1.
**
** Cette fonction est pratique dans l'expander.
** L'expander construit une string resultat petit a petit :
**   result = ""
**   result = result + "h"
**   result = result + "e"
**   result = result + "llo"
**
** A chaque ft_strjoin(), une nouvelle string est malloc.
** L'ancienne string result doit donc etre liberee pour eviter une fuite.
**
** Exemple :
**   s1 = "hello "
**   s2 = "krimi"
**
** safe_strjoin retourne :
**   "hello krimi"
**
** Et libere l'ancien s1.
**
** Exemple complet avec l'evolution des variables :
**   s1 = "hello "
**   s2 = "krimi"
**
**   res = ft_strjoin(s1, s2)
**     res = "hello krimi"
**
**   free(s1)
**     l'ancien "hello " est libere
**
**   return (res)
**     retourne la nouvelle string
**
** Important :
**   s2 n'est pas liberee ici.
**   Parfois s2 pointe dans shell->env, donc il ne faut surtout pas la free.
*/
char	*safe_strjoin(char *s1, char *s2)
{
	char	*res;

	res = ft_strjoin(s1, s2);
	if (!res)
	{
		free(s1);
		return (NULL);
	}
	free(s1);
	return (res);
}
