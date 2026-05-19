#include "libft.h"
/*
** LOGIQUE DE LA FONCTION count_words()
**
** Role: helper interne de ft_split.
** Il compte combien de morceaux seront crees.
**
** Exemple complet avec l'evolution des variables :
**   s = "a:b", c = ':'
**   count = 0, inword = 0
**   'a' lance un mot, count devient 1
**   ':' remet inword a 0
**   'b' lance un mot, count devient 2
**   retourne 2
*/
static int	count_words(const char *s, char c)
{
	int	count;
	int	i;
	int	inword;

	count = 0;
	i = 0;
	inword = 0;
	while (s[i] != '\0')
	{
		if (s[i] == c)
			inword = 0;
		if (s[i] != c && inword == 0)
		{
			inword = 1;
			count++;
		}
		i++;
	}
	return (count);
}

/*
** LOGIQUE DE LA FONCTION size_of_words()
**
** Role: helper interne de ft_split.
** Il mesure la taille du prochain morceau.
**
** Exemple complet avec l'evolution des variables :
**   s = "abc:def", c = ':'
**   len = 0
**   avance sur a, b, c
**   s[3] vaut ':', la boucle s'arrete
**   retourne 3
*/
static size_t	size_of_words(char const *s, char c)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0' && s[len] != c)
	{
		len++;
	}
	return (len);
}

/*
** LOGIQUE DE LA FONCTION free_split()
**
** Role: helper interne de ft_split.
** Il libere les morceaux deja alloues en cas d erreur.
**
** Exemple complet avec l'evolution des variables :
**   tab = ["a", "b", ...]
**   i = 2
**   i-- puis free(tab[1])
**   i-- puis free(tab[0])
**   free(tab)
*/
static void	free_split(char **tab, size_t i)
{
	while (i > 0)
	{
		i--;
		free(tab[i]);
	}
	free (tab);
	return ;
}

/*
** ft_split() decoupe une string selon le separateur c.
**
** Exemple complet avec l'evolution des variables :
**   s = "a:b", c = ':'
**   count = count_words(s, c), donc 2
**   tab_string = malloc pour 3 cases
**   i = 0, j = 0 -> ft_substr(s, 0, 1) donne "a"
**   j avance apres "a", puis saute ':'
**   i = 1 -> ft_substr(s, 2, 1) donne "b"
**   tab_string[2] = NULL, retourne ["a", "b", NULL]
*/
char	**ft_split(char const *s, char c)
{
	size_t	i;
	size_t	j;
	size_t	count;
	char	**tab_string;

	i = 0;
	j = 0;
	if (s == NULL)
		return (NULL);
	count = count_words(s, c);
	tab_string = malloc(sizeof(char *) * (count + 1));
	if (tab_string == NULL)
		return (NULL);
	while (i < count)
	{
		while (s[j] != '\0' && s[j] == c)
			j++;
		tab_string[i] = ft_substr(s, j, size_of_words(s + j, c));
		if (tab_string[i] == NULL)
			return (free_split(tab_string, i), NULL);
		j += size_of_words(s + j, c);
		i++;
	}
	tab_string[i] = NULL;
	return (tab_string);
}
