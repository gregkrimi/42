#include <stdlib.h>
#include <stdio.h>

/*
** Le piege principal de cet exercice n'est PAS la recursion elle-meme.
**
** Le vrai piege, c'est l'ordre alphabetique.
**
** Une idee naive serait :
** - trier la chaine
** - faire des swaps recursifs
**
** Mais meme avec une chaine triee, cette methode ne garantit pas toujours
** l'ordre lexicographique.
**
** Exemple avec "abc" :
**   abc
**   acb
**   bac
**   bca
**   cba
**   cab
**
** Les deux dernieres lignes sont dans le mauvais ordre.
**
** La bonne strategie ici est donc :
** 1. trier les caracteres une seule fois
** 2. construire la permutation caractere par caractere
** 3. a chaque position, choisir le plus petit caractere encore inutilise
**
** Comme on choisit toujours dans l'ordre croissant, les resultats sortent
** directement dans le bon ordre.
*/

/*
** strlen() n'est pas dans les fonctions autorisees, donc on la reecrit.
*/
static size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (len);
}

/*
** Trie la chaine sur place dans l'ordre croissant.
**
** Ici un simple tri a bulles suffit largement :
** - l'exercice est petit
** - on le fait une seule fois
** - le code reste tres facile a relire en examen
*/
static void	sort_string(char *s, size_t len)
{
	size_t	i;
	size_t	j;
	char	tmp;

	i = 0;
	while (i < len)
	{
		j = 0;
		while (j + 1 < len - i)
		{
			if (s[j] > s[j + 1])
			{
				tmp = s[j];
				s[j] = s[j + 1];
				s[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

/*
** Alloue une copie modifiable de la chaine d'entree puis la trie.
**
** Pourquoi une copie ?
** - argv[1] ne doit pas etre modifie directement
** - on veut une zone a nous, propre, stable, et facile a reutiliser
*/
static char	*build_sorted_letters(const char *input, size_t len)
{
	char	*letters;
	size_t	i;

	letters = malloc(len + 1);
	if (letters == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		letters[i] = input[i];
		i++;
	}
	letters[len] = '\0';
	sort_string(letters, len);
	return (letters);
}

/*
** Genere toutes les permutations en ordre alphabetique.
**
** Parametres :
** - letters : les caracteres tries une fois pour toutes
** - current : la permutation en cours de construction
** - used    : used[i] vaut 1 si letters[i] est deja place dans current
** - len     : longueur totale de la chaine
** - depth   : position qu'on est en train de remplir
**
** Idee :
** - si depth == len, la permutation est complete : on l'affiche
** - sinon, on parcourt les lettres de gauche a droite
** - la premiere lettre libre est forcement la plus petite disponible
** - on l'utilise, on recurse, puis on annule ce choix
**
** Ce "je choisis / j'explore / j'annule" est le schema classique
** du backtracking.
*/
static int	generate_permutations(const char *letters, char *current,
	char *used, size_t len, size_t depth)
{
	size_t	i;

	if (depth == len)
	{
		if (puts(current) == EOF)
			return (1);
		return (0);
	}
	i = 0;
	while (i < len)
	{
		if (!used[i])
		{
			used[i] = 1;
			current[depth] = letters[i];
			if (generate_permutations(letters, current, used, len, depth + 1) != 0)
			{
				used[i] = 0;
				return (1);
			}
			used[i] = 0;
		}
		i++;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	char	*letters;
	char	*current;
	char	*used;
	size_t	len;
	int		status;

	if (argc != 2)
		return (1);
	len = ft_strlen(argv[1]);
	if (len == 0)
		return (puts("") == EOF);
	letters = build_sorted_letters(argv[1], len);
	current = malloc(len + 1);
	used = calloc(len, sizeof(char));
	if (letters == NULL || current == NULL || used == NULL)
	{
		free(letters);
		free(current);
		free(used);
		return (1);
	}
	current[len] = '\0';
	status = generate_permutations(letters, current, used, len, 0);
	free(letters);
	free(current);
	free(used);
	return (status);
}
