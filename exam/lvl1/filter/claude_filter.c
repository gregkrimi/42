#define _GNU_SOURCE  // necesaire pour que memmem soit disponible
#include <unistd.h>  // read, write
#include <stdlib.h>  // malloc, realloc, free
#include <string.h>  // strlen, memmem, memmove
#include <errno.h>   // perror
#include <stdio.h>

int	main(int argc, char **argv)
{
	char	tmp[1024]; // buffer temporaire ou read() verse les octets lus
	char	*stash;    // accumule TOUT ce qu'on a lu jusqu'a present
	char	*ns;       // pointeur temporaire pour le realloc (evite de perdre stash si realloc echoue)
	char	*p;        // pointe sur la position courante dans stash pendant le traitement
	char	*m;        // pointe sur le debut d'une occurrence trouvee par memmem
	char	*needle;   // le motif a remplacer (argv[1])
	size_t	nlen;      // longueur du motif
	size_t	slen;      // nombre d'octets actuellement dans stash
	ssize_t	r;         // valeur de retour de read() : nb octets lus, 0=EOF, -1=erreur
	size_t	i;         // compteur pour ecrire les etoiles

	// verifie qu'on a exactement 1 argument et qu'il n'est pas vide
	if (argc != 2 || !argv[1][0])
		return (1);
	needle = argv[1];
	nlen = strlen(needle); // longueur du motif, utile partout
	stash = NULL;          // stash vide au depart
	slen = 0;              // 0 octets dans stash

	// PHASE 1 : lire tout stdin et tout accumuler dans stash
	while ((r = read(0, tmp, sizeof(tmp))) > 0)
	{
		// on agrandit stash pour accueillir les r nouveaux octets
		ns = realloc(stash, slen + r);
		if (!ns) // realloc a echoue
		{
			free(stash);
			perror("Error");
			return (1);
		}
		stash = ns; // stash pointe maintenant sur le nouveau bloc memoire
		memmove(stash + slen, tmp, r); // copie les r octets lus a la fin de stash
		slen += r; // on met a jour la taille de stash
	}
	if (r < 0) // read() a retourne -1 : erreur de lecture
	{
		free(stash);
		perror("Error");
		return (1);
	}

	// PHASE 2 : chercher et remplacer dans stash
	p = stash; // on commence au debut de stash
	// tant qu'il reste assez d'octets pour contenir le motif ET qu'on trouve une occurrence
	while (slen >= nlen && (m = memmem(p, slen, needle, nlen)))
	{
		write(1, p, m - p); // ecrit tout ce qui est avant l'occurrence
		i = 0;
		while (i < nlen) // ecrit autant d'etoiles que la longueur du motif
		{
			write(1, "*", 1);
			i++;
		}
		slen -= (m - p) + nlen; // reduit slen : on a consomme le prefixe + le motif
		p = m + nlen;           // on avance p juste apres l'occurrence
	}
	write(1, p, slen); // ecrit ce qui reste apres la derniere occurrence (ou tout si aucune)
	free(stash);
	return (0);
}
