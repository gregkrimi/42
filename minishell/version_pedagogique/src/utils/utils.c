#include "minishell.h"

/*
** word_len() calcule la taille du prochain WORD dans la ligne.
**
** Le lexer appelle cette fonction quand il est sur un caractere normal,
** c'est-a-dire pas sur un pipe ou une redirection.
**
** Elle avance jusqu'a rencontrer un separateur hors quotes :
**   - espace
**   - tab
**   - |
**   - <
**   - >
**
** Mais si un separateur est entre quotes, il fait partie du mot.
**
** Exemple :
**   echo "hello world" | cat
**
** Quand i pointe sur le premier ", word_len doit retourner toute la taille
** de "\"hello world\"", avec l'espace inclus.
**
** Important :
**   Cette fonction ne retire pas les quotes.
**   Elle aide seulement le lexer a ne pas couper un mot au milieu de quotes.
*/
int	word_len(char *line, int i)
{
	int	start;

	start = i; /* On mémorise où le mot commence, pour calculer la longueur à la fin */
	while (line[i])
	{
		if (line[i] == '\'') /* On rencontre un single quote ouvrant */
		{
			i++; /* On saute le quote ouvrant lui-même */
			while (line[i] && line[i] != '\'') /* On avance jusqu'au quote fermant */
				i++;
			if (line[i] == '\'') /* On saute le quote fermant (s'il existe) */
				i++;
		}
		else if (line[i] == '"') /* Même logique pour les double quotes */
		{
			i++;
			while (line[i] && line[i] != '"')
				i++;
			if (line[i] == '"')
				i++;
		}
		else if (line[i] == ' ' || line[i] == '\t' /* Hors des quotes, un séparateur = fin du mot */
			|| line[i] == '|' || line[i] == '<' || line[i] == '>')
			break ;
		else
			i++; /* Caractère normal, on avance */
	}
	return (i - start); /* Longueur = position actuelle - position de départ */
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
	// On compte combien de variables il y a dans envp.
	new_env = malloc(sizeof(char *) * (i + 1));
	// +1 pour le NULL final du tableau.
	if (!new_env)
		return (NULL);
	i = 0;
	while (envp && (envp)[i])
	{
		new_env[i] = ft_strdup((envp)[i]);
		// On duplique chaque "KEY=value" pour que shell.env possede ses strings.
		i++;
	}
	new_env[i] = NULL;
	// Tableau termine par NULL, comme envp.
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
	// ft_strjoin alloue une nouvelle string contenant s1 + s2.
	if (!res)
	{
		free(s1);
		return (NULL);
	}
	// Si ft_strjoin echoue, on libere l'ancien result et on retourne NULL.
	// Comme ca l'appelant peut arreter proprement au lieu de continuer
	// avec une string invalide.
	free(s1);
	// s1 etait l'ancien result : on le libere apres l'avoir copie dans res.
	return (res);
}
