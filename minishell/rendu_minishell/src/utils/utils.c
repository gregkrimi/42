#include "minishell.h"
/*
** skip_quoted_word() saute le contenu d'une zone quotee.
**
** Exemple :
**   dans echo "hello world", saute jusqu'au deuxieme ".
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
** Exemple :
**   pour echo "hello world" | wc, le WORD apres echo inclut les quotes.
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
** Important :
**   s2 n'est pas liberee ici.
**   Parfois s2 pointe dans shell->env, donc il ne faut surtout pas la free.
*/
char *safe_strjoin(char *s1, char *s2)
{
	char *res;
	res = ft_strjoin(s1, s2);
	if (!res)
	{
		free(s1);
		return (NULL);
	}
	free(s1);
	return (res);
}
