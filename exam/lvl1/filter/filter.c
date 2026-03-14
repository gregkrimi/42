#define _GNU_SOURCE

#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>

#define READ_SIZE 1024

/*
** Cet exercice a un piege important :
** on ne peut PAS supposer qu'un motif complet arrive en une seule lecture.
**
** Exemple :
**   motif = "bonjour"
**   stdin arrive en morceaux : "bon" puis "jour"
**
** Si on traitait chaque read() separement, on raterait l'occurrence.
**
** La solution consiste donc a garder un "tampon d'attente" contenant :
** - ce qu'on vient de lire
** - plus la petite fin de l'ancien tampon qui pourrait encore former
**   un motif complet avec la lecture suivante
**
** Ensuite :
** 1. on cherche les occurrences completes du motif avec memmem()
** 2. on ecrit ce qui est sur a ecrire
** 3. on garde seulement la fin potentiellement utile pour la prochaine lecture
*/

/*
** Ecrit un message d'erreur conforme au sujet.
**
** Pourquoi une fonction separee ?
** - pour centraliser le format "Error: ..."
** - pour eviter de reecrire la meme logique partout
** - pour garder un main() plus lisible
**
** perror("Error") produit exactement :
**   Error: <message systeme>
*/
static int	print_errno_error(void)
{
	perror("Error");
	return (1);
}

/*
** write() n'a PAS l'obligation d'ecrire tout ce qu'on lui demande d'un coup.
** Il peut ecrire seulement une partie, meme sur stdout.
**
** Exemple :
** - on veut ecrire 100 octets
** - write() en ecrit 40
** - il faut rappeler write() pour les 60 restants
**
** Cette fonction garantit donc que "len" octets seront vraiment envoyes,
** sauf si une erreur se produit.
*/
static int	write_all(const char *buffer, size_t len)
{
	size_t	written;
	ssize_t	current_write;

	written = 0;
	while (written < len)
	{
		current_write = write(STDOUT_FILENO, buffer + written, len - written);
		if (current_write < 0)
			return (print_errno_error());
		if (current_write == 0)
		{
			errno = EIO;
			return (print_errno_error());
		}
		written += (size_t)current_write;
	}
	return (0);
}

/*
** Construit une chaine remplie uniquement de '*', de la meme longueur
** que le motif a masquer.
**
** Pourquoi preconstruire ce buffer ?
** - parce qu'a chaque occurrence trouvee, on doit ecrire N etoiles
** - c'est plus simple et plus efficace de les preparer une seule fois
**   plutot que de refaire une boucle a chaque remplacement
**
** Exemple :
**   needle = "abcde"
**   stars  = "*****"
*/
static char	*build_stars(size_t len)
{
	char	*stars;
	size_t	i;

	stars = malloc(len);
	if (stars == NULL)
	{
		errno = ENOMEM;
		return (NULL);
	}
	i = 0;
	while (i < len)
	{
		stars[i] = '*';
		i++;
	}
	return (stars);
}

/*
** Ajoute les nouvelles donnees lues a la fin du tampon d'attente.
**
** Pourquoi realloc() ?
** - parce que la taille utile du tampon change a chaque lecture
** - on veut garder ce qui restait de la lecture precedente
** - puis coller les nouvelles donnees a la suite
**
** Pourquoi memmove() et pas memcpy() ?
** - memcpy() n'est pas dans les fonctions autorisees
** - memmove() l'est
** - ici les zones ne se chevauchent pas, donc memmove() fonctionne tres bien
*/
static int	append_chunk(char **stash, size_t *stash_len,
	const char *chunk, size_t chunk_len)
{
	char	*new_stash;

	if (chunk_len == 0)
		return (0);
	if (chunk_len > ((size_t)-1) - *stash_len)
	{
		errno = ENOMEM;
		return (print_errno_error());
	}
	new_stash = realloc(*stash, *stash_len + chunk_len);
	if (new_stash == NULL)
	{
		errno = ENOMEM;
		return (print_errno_error());
	}
	memmove(new_stash + *stash_len, chunk, chunk_len);
	*stash = new_stash;
	*stash_len += chunk_len;
	return (0);
}

/*
** Supprime les "count" premiers octets du tampon d'attente.
**
** Pourquoi deplacer le contenu restant vers le debut ?
** - parce que le debut du tampon correspond a ce qui vient d'etre traite
** - on veut conserver seulement la partie encore utile
** - le prochain traitement doit toujours recommencer a l'indice 0
**
** Exemple :
**   stash     = "abcXYZ"
**   count     = 3
**   resultat  = "XYZ"
**
** On utilise memmove() parce que la source et la destination se chevauchent.
*/
static void	remove_prefix(char *stash, size_t *stash_len, size_t count)
{
	if (count >= *stash_len)
	{
		*stash_len = 0;
		return ;
	}
	memmove(stash, stash + count, *stash_len - count);
	*stash_len -= count;
}

/*
** Traite le contenu actuel du tampon d'attente.
**
** Cette fonction fait toute la logique "intelligente" du programme.
**
** Elle travaille en deux temps :
**
** 1. Tant qu'on trouve une occurrence complete du motif :
**    - on ecrit la partie avant l'occurrence telle quelle
**    - on ecrit les etoiles a la place du motif
**    - on retire du tampon tout ce qu'on vient de consommer
**
** 2. Quand il n'y a plus d'occurrence complete dans le tampon :
**    - si on n'est PAS a la fin du fichier, on ne peut pas tout ecrire
**      car la fin du tampon pourrait etre le debut d'une occurrence coupee
**      entre deux read()
**    - on garde donc les (needle_len - 1) derniers octets
**      et on ecrit seulement le debut "sur"
**
** Pourquoi garder exactement (needle_len - 1) octets ?
** - parce qu'une occurrence future du motif pourrait commencer au plus
**   dans les (needle_len - 1) derniers caracteres deja lus
** - plus tot que ca, il faudrait deja avoir tout le motif dans le tampon
**   actuel, et memmem() l'aurait forcement trouve
**
** Exemple avec motif "abc" :
**   stash = "zzab"
**   aucune occurrence complete pour l'instant
**   on peut ecrire "zz"
**   on doit garder "ab", car la prochaine lecture pourrait commencer par "c"
**
** Le parametre flush_all vaut :
** - 0 pendant la lecture normale
** - 1 a la fin du fichier, quand on sait qu'il n'y aura plus de read()
**
** Quand flush_all == 1, on peut tout vider sans garder de reserve.
*/
static int	process_stash(char **stash, size_t *stash_len,
	const char *needle, size_t needle_len, const char *stars, int flush_all)
{
	char	*match;
	size_t	prefix_len;
	size_t	safe_len;

	while (*stash_len >= needle_len)
	{
		match = memmem(*stash, *stash_len, needle, needle_len);
		if (match == NULL)
			break ;
		prefix_len = (size_t)(match - *stash);
		if (write_all(*stash, prefix_len) != 0)
			return (1);
		if (write_all(stars, needle_len) != 0)
			return (1);
		remove_prefix(*stash, stash_len, prefix_len + needle_len);
	}
	if (flush_all)
		safe_len = *stash_len;
	else if (*stash_len >= needle_len)
		safe_len = *stash_len - (needle_len - 1);
	else
		safe_len = 0;
	if (safe_len > 0)
	{
		if (write_all(*stash, safe_len) != 0)
			return (1);
		remove_prefix(*stash, stash_len, safe_len);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	char	buffer[READ_SIZE];
	char	*stash;
	char	*stars;
	char	*needle;
	size_t	needle_len;
	size_t	stash_len;
	ssize_t	bytes_read;

	/*
	** Validation demandee par le sujet :
	** - un seul argument exactement
	** - argument non vide
	**
	** argc doit donc valoir 2 :
	**   argv[0] = nom du programme
	**   argv[1] = chaine a filtrer
	*/
	if (argc != 2 || argv[1][0] == '\0')
		return (1);
	needle = argv[1];
	needle_len = strlen(needle);
	stash = NULL;
	stash_len = 0;
	stars = build_stars(needle_len);
	if (stars == NULL)
		return (print_errno_error());
	bytes_read = read(STDIN_FILENO, buffer, READ_SIZE);
	while (bytes_read > 0)
	{
		if (append_chunk(&stash, &stash_len, buffer, (size_t)bytes_read) != 0)
		{
			free(stars);
			free(stash);
			return (1);
		}
		if (process_stash(&stash, &stash_len, needle, needle_len, stars, 0) != 0)
		{
			free(stars);
			free(stash);
			return (1);
		}
		bytes_read = read(STDIN_FILENO, buffer, READ_SIZE);
	}
	if (bytes_read < 0)
	{
		free(stars);
		free(stash);
		return (print_errno_error());
	}
	if (process_stash(&stash, &stash_len, needle, needle_len, stars, 1) != 0)
	{
		free(stars);
		free(stash);
		return (1);
	}
	free(stars);
	free(stash);
	return (0);
}
