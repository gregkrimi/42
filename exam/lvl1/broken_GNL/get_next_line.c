#include "get_next_line.h"

/*
** L'idee centrale de get_next_line est de conserver un "stash" statique.
**
** Ce stash contient ce qu'on a deja lu mais qu'on n'a pas encore rendu.
**
** Exemple :
** - on lit "bonjour\ncom"
** - on retourne "bonjour\n"
** - on garde "com" dans le stash pour l'appel suivant
**
** A l'appel suivant, on reprend donc a partir de "com" et on continue
** les read() jusqu'a avoir une ligne complete ou atteindre EOF.
*/

static size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s != NULL && s[len] != '\0')
		len++;
	return (len);
}

static char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	if (s == NULL)
		return (NULL);
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return ((char *)(s + i));
		i++;
	}
	if ((char)c == '\0')
		return ((char *)(s + i));
	return (NULL);
}

/*
** Ajoute les donnees fraichement lues a la fin du stash.
**
** Pourquoi allouer une nouvelle zone a chaque fois ?
** - parce qu'on ne connait pas a l'avance la taille finale de la ligne
** - on doit donc reconstruire progressivement une grande chaine
**
** En cas d'echec d'allocation, on libere l'ancien stash pour ne pas fuir.
*/
static int	append_buffer(char **stash, char *buffer, size_t buffer_len)
{
	char	*new_stash;
	size_t	stash_len;
	size_t	i;

	stash_len = ft_strlen(*stash);
	new_stash = malloc(stash_len + buffer_len + 1);
	if (new_stash == NULL)
	{
		free(*stash);
		*stash = NULL;
		return (0);
	}
	i = 0;
	while (i < stash_len)
	{
		new_stash[i] = (*stash)[i];
		i++;
	}
	while (i < stash_len + buffer_len)
	{
		new_stash[i] = buffer[i - stash_len];
		i++;
	}
	new_stash[i] = '\0';
	free(*stash);
	*stash = new_stash;
	return (1);
}

/*
** Continue a lire tant qu'on n'a pas encore trouve de '\n' dans le stash.
**
** On s'arrete dans deux cas :
** - on a enfin une ligne complete
** - read() renvoie 0, donc EOF
**
** En cas d'erreur de read(), on libere le stash statique et on signale l'echec.
*/
static int	fill_stash(int fd, char **stash)
{
	char	buffer[BUFFER_SIZE + 1];
	ssize_t	bytes_read;

	while (ft_strchr(*stash, '\n') == NULL)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(*stash);
			*stash = NULL;
			return (0);
		}
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		if (!append_buffer(stash, buffer, (size_t)bytes_read))
			return (0);
	}
	return (1);
}

/*
** Construit la ligne a retourner :
** - jusqu'au '\n' inclus si on le trouve
** - sinon jusqu'a la fin du stash
**
** C'est cette chaine que l'utilisateur devra free().
*/
static char	*extract_line(char *stash)
{
	char	*line;
	size_t	len;
	size_t	i;

	len = 0;
	while (stash[len] != '\0' && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (line == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

/*
** Apres avoir extrait la ligne courante, il faut preparer l'appel suivant.
**
** Si le stash etait :
**   "bonjour\nreste"
**
** alors la ligne retournee est :
**   "bonjour\n"
**
** et le nouveau stash doit devenir :
**   "reste"
**
** S'il ne reste rien, on libere tout et on remet le stash a NULL.
*/
static int	update_stash(char **stash)
{
	char	*new_stash;
	size_t	start;
	size_t	len;
	size_t	i;

	start = 0;
	while ((*stash)[start] != '\0' && (*stash)[start] != '\n')
		start++;
	if ((*stash)[start] == '\0')
	{
		free(*stash);
		*stash = NULL;
		return (1);
	}
	start++;
	len = ft_strlen(*stash + start);
	if (len == 0)
	{
		free(*stash);
		*stash = NULL;
		return (1);
	}
	new_stash = malloc(len + 1);
	if (new_stash == NULL)
	{
		free(*stash);
		*stash = NULL;
		return (0);
	}
	i = 0;
	while (i < len)
	{
		new_stash[i] = (*stash)[start + i];
		i++;
	}
	new_stash[i] = '\0';
	free(*stash);
	*stash = new_stash;
	return (1);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	if (!fill_stash(fd, &stash))
		return (NULL);
	if (stash == NULL || stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = extract_line(stash);
	if (line == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	if (!update_stash(&stash))
	{
		free(line);
		return (NULL);
	}
	return (line);
}
