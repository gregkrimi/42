# filter

Ce `README` est une fiche de revision pour l'exercice `filter`.

L'objectif n'est pas seulement d'avoir une solution qui marche.
L'objectif ici est surtout de comprendre :

- ce que demande vraiment le sujet
- pourquoi une solution naive ne suffit pas
- a quoi sert chaque fonction
- pourquoi certaines fonctions autorisees sont particulierement utiles
- comment raisonner proprement pendant l'examen

Le code explique ici est celui de [filter.c](/home/krimi/Documents/42github/exam/lvl1/filter/filter.c#L1).

## 1. Ce que demande le sujet

Le programme prend un seul argument :

```bash
./filter abc
```

Ensuite il lit tout ce qui arrive sur `stdin`, et il recopie ce contenu sur `stdout`, sauf que chaque occurrence du motif fourni en argument doit etre remplacee par des `*`.

Exemple :

```bash
echo 'abcdefaaaabcdeabcabcdabc' | ./filter abc
```

Doit produire :

```text
***defaaa***de******d***
```

En gros :

- si on lit `abc`, on ecrit `***`
- si on lit autre chose, on l'ecrit tel quel
- on doit tout traiter en flux, c'est-a-dire pendant qu'on lit l'entree

Le sujet dit aussi quelque chose de tres important :

> Your program will be tested with random buffer sizes, using a custom read function.

Ca veut dire :

- on ne peut pas supposer que `read()` remplira toujours notre buffer entier
- on ne peut pas supposer qu'un mot complet arrive en une seule fois
- une occurrence du motif peut etre coupee entre deux lectures

C'est LE vrai piege de l'exercice.

## 2. Pourquoi une solution naive echoue

Une solution naive serait :

1. lire un buffer
2. chercher le motif dans ce buffer
3. remplacer ce qu'on trouve
4. passer au `read()` suivant

Pourquoi c'est faux ?

Prenons :

- motif : `bonjour`
- entree reelle : `xxbonjouryy`

Mais imaginons que `read()` renvoie :

- 1ere lecture : `xxbon`
- 2eme lecture : `jouryy`

Si tu traites chaque buffer separement :

- dans `xxbon`, tu ne vois pas `bonjour`
- dans `jouryy`, tu ne vois pas `bonjour`

Donc tu rates un remplacement qui existe pourtant dans le flux global.

Conclusion :

Il faut conserver une partie de la fin du buffer precedent pour pouvoir la combiner avec la lecture suivante.

## 3. Idee generale de la solution

La solution repose sur un tampon dynamique qu'on appelle ici `stash`.

Le principe est :

1. on lit un morceau avec `read()`
2. on l'ajoute a la fin de `stash`
3. on cherche toutes les occurrences completes du motif dans `stash`
4. on ecrit ce qu'on est certain de pouvoir ecrire
5. on garde a la fin de `stash` seulement la petite partie qui pourrait encore former un motif avec le prochain `read()`

Cette "petite partie" correspond a :

```text
needle_len - 1
```

Pourquoi ?

Parce que si le motif a une longueur `N`, alors une occurrence future qui commence avant les `N - 1` derniers caracteres serait deja completement contenue dans le tampon actuel, donc on l'aurait deja trouvee.

Exemple avec le motif `abc` :

Si `stash` contient :

```text
zzab
```

On ne peut pas encore ecrire `ab`, car la prochaine lecture pourrait apporter `c` et former `abc`.

En revanche, on peut ecrire `zz` sans risque.

Donc :

- on ecrit la partie "sure"
- on garde la fin "dangereuse"

## 4. Vue d'ensemble des fonctions

Le fichier contient les fonctions suivantes :

- `print_errno_error`
- `write_all`
- `build_stars`
- `append_chunk`
- `remove_prefix`
- `process_stash`
- `main`

Leur role global est :

- `main` orchestre le programme
- `process_stash` contient l'algorithme principal
- les autres fonctions sont des aides techniques pour garder le code clair et robuste

## 5. Explication detaillee de chaque fonction

## 5.1 `print_errno_error`

Reference : [filter.c](/home/krimi/Documents/42github/exam/lvl1/filter/filter.c#L44)

Code :

```c
static int	print_errno_error(void)
{
	perror("Error");
	return (1);
}
```

### Ce que fait cette fonction

Elle affiche un message d'erreur sur `stderr` au format voulu par le sujet :

```text
Error: <message systeme>
```

Puis elle retourne `1`.

### Pourquoi elle existe

Le sujet dit :

- en cas d'erreur de `read`
- ou en cas d'erreur de `malloc`

Il faut ecrire :

```text
Error: ...
```

sur `stderr` puis retourner `1`.

La fonction `perror("Error")` fait exactement ca :

- elle ecrit `Error`
- puis `: `
- puis le message correspondant a `errno`
- puis un saut de ligne

Exemples possibles :

```text
Error: Cannot allocate memory
Error: Bad address
Error: Input/output error
```

### Pourquoi faire une fonction a part

Pour trois raisons :

1. Eviter de reecrire la meme chose partout.
2. Garder le reste du code plus lisible.
3. Uniformiser le comportement d'erreur.

### Pourquoi la fonction retourne `int`

Parce que ca permet d'ecrire des choses comme :

```c
return (print_errno_error());
```

Ca simplifie la logique du programme.

## 5.2 `write_all`

Reference : [filter.c](/home/krimi/Documents/42github/exam/lvl1/filter/filter.c#L62)

Code :

```c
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
```

### Ce que fait cette fonction

Elle essaye d'ecrire exactement `len` octets sur `stdout`.

### Pourquoi ne pas faire juste un seul `write()`

Parce que `write()` ne garantit pas qu'il ecrira tout d'un seul coup.

Beaucoup d'etudiants pensent :

```c
write(1, buffer, len);
```

et c'est fini.

En pratique, `write()` peut :

- ecrire tout
- ecrire une partie seulement
- echouer

Exemple :

Tu veux ecrire `10` octets.

Le premier `write()` peut n'en ecrire que `4`.
Il reste alors `6` octets a ecrire.

Si tu ne geres pas ce cas :

- ta sortie est incomplete
- ton programme devient incorrect

### Explication ligne par ligne

```c
size_t written;
ssize_t current_write;
```

- `written` = combien d'octets on a deja envoyes
- `current_write` = valeur de retour du `write()` courant

Pourquoi `ssize_t` pour `current_write` ?

Parce que `write()` retourne :

- un nombre positif ou nul si tout va bien
- `-1` en cas d'erreur

Il faut donc un type signe.

```c
written = 0;
while (written < len)
```

On boucle tant qu'on n'a pas tout ecrit.

```c
current_write = write(STDOUT_FILENO, buffer + written, len - written);
```

Ici on dit :

- commence a ecrire a partir de `buffer + written`
- ecris ce qu'il reste, donc `len - written`

Si on a deja ecrit les 4 premiers octets, on reprend au 5eme.

```c
if (current_write < 0)
	return (print_errno_error());
```

Si `write()` echoue, on affiche l'erreur et on retourne `1`.

```c
if (current_write == 0)
{
	errno = EIO;
	return (print_errno_error());
}
```

Normalement, sur une sortie correcte, `write()` ne devrait pas renvoyer `0` ici alors qu'il reste quelque chose a ecrire.

On traite donc ca comme une anomalie d'E/S en mettant `errno = EIO`.

Ce n'est pas strictement le coeur du sujet, mais c'est une protection propre.

```c
written += (size_t)current_write;
```

On avance de ce qui vient d'etre reellement ecrit.

### Pourquoi cette fonction est importante dans l'exercice

Parce qu'on fait beaucoup de petites ecritures :

- le texte avant une occurrence
- les `*`
- la partie sure du tampon

Si l'ecriture n'est pas robuste, meme un bon algorithme de recherche devient faux.

## 5.3 `build_stars`

Reference : [filter.c](/home/krimi/Documents/42github/exam/lvl1/filter/filter.c#L96)

Code :

```c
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
```

### Ce que fait cette fonction

Elle alloue une zone memoire de taille `len` et la remplit avec des `*`.

Si le motif vaut :

```text
abcde
```

alors cette fonction cree :

```text
*****
```

### Pourquoi faire ca

A chaque fois qu'on trouve une occurrence du motif, il faut ecrire exactement autant d'etoiles que la longueur du motif.

Par exemple :

- motif `abc` -> `***`
- motif `bonjour` -> `*******`

Deux strategies possibles :

1. a chaque remplacement, faire une boucle qui ecrit des `*`
2. preparer une fois un buffer rempli d'etoiles, puis le reutiliser

Le code choisit la deuxieme solution.

### Pourquoi c'est un bon choix

Parce que :

- c'est simple
- c'est clair
- ca evite de refaire le meme travail a chaque occurrence

### Pourquoi pas une chaine C terminee par `\0`

Ici on n'a pas besoin d'une vraie "string" C.

On n'utilise pas `printf("%s", stars)`.
On utilise `write_all(stars, needle_len)`.

Donc ce qu'on veut, c'est juste :

- une zone memoire de `needle_len` octets
- tous remplis par `*`

Pas besoin d'ajouter un `\0`.

### Pourquoi mettre `errno = ENOMEM`

Quand `malloc()` echoue, la valeur d'`errno` n'est pas toujours ce sur quoi on veut compter implicitement dans un exercice.

Ici on force clairement :

```c
errno = ENOMEM;
```

pour que `perror("Error")` affiche un message coherent de type :

```text
Error: Cannot allocate memory
```

## 5.4 `append_chunk`

Reference : [filter.c](/home/krimi/Documents/42github/exam/lvl1/filter/filter.c#L129)

Code :

```c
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
```

### Ce que fait cette fonction

Elle ajoute les donnees qu'on vient de lire a la fin du `stash`.

Visuellement :

Avant :

```text
stash = "ab"
```

Nouveau morceau lu :

```text
chunk = "cdef"
```

Apres :

```text
stash = "abcdef"
```

### Pourquoi on a besoin de cette fonction

Parce qu'on ne veut pas traiter chaque `read()` de facon isolee.

On veut reconstruire un flux logique continu.

Le `stash` sert justement a ca :

- il contient ce qu'on n'a pas encore pu traiter completement
- on y ajoute chaque nouvelle lecture

### Explication du prototype

```c
char **stash, size_t *stash_len
```

Pourquoi des pointeurs sur pointeurs et sur tailles ?

Parce que la fonction doit modifier :

- l'adresse du tampon `stash` lui-meme
- sa longueur actuelle `stash_len`

Si on passait seulement :

```c
char *stash
```

alors `realloc()` pourrait renvoyer une nouvelle adresse, mais `main()` ne la recupererait pas correctement.

### Pourquoi `realloc()`

Parce que la taille du `stash` varie en permanence.

Au debut :

- `stash = NULL`
- `stash_len = 0`

Puis a chaque lecture :

- on veut agrandir la zone memoire
- sans perdre ce qui etait deja stocke

C'est exactement le role de `realloc()`.

### Pourquoi ce test

```c
if (chunk_len > ((size_t)-1) - *stash_len)
```

Ce test verifie qu'on ne deborde pas lors du calcul :

```c
*stash_len + chunk_len
```

Si cette addition depasse la valeur maximale representable par `size_t`, alors la taille calculee serait invalide.

C'est une securite de robustesse.

### Pourquoi `memmove()`

Une fois le `realloc()` reussi, on a de la place a la fin du tampon.

Il faut y copier le nouveau bloc :

```c
memmove(new_stash + *stash_len, chunk, chunk_len);
```

Ca signifie :

- destination = fin actuelle du `stash`
- source = ce qu'on vient de lire
- taille = `chunk_len`

Le sujet autorise `memmove()` et `memmem()`, mais pas `memcpy()`.
Donc `memmove()` est le choix naturel.

### Pourquoi cette fonction retourne `int`

Comme pour d'autres fonctions utilitaires :

- `0` = succes
- `1` = erreur deja geree et affichee

Ca rend le flux de controle tres simple dans `main`.

## 5.5 `remove_prefix`

Reference : [filter.c](/home/krimi/Documents/42github/exam/lvl1/filter/filter.c#L168)

Code :

```c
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
```

### Ce que fait cette fonction

Elle retire les `count` premiers octets du `stash`.

Exemple :

Avant :

```text
stash = "abcdef"
count = 2
```

Apres :

```text
stash = "cdef"
stash_len = 4
```

### Pourquoi on a besoin de cette fonction

Dans l'algorithme, on consomme progressivement le debut du tampon.

Par exemple, si on trouve :

```text
xxabczz
```

et que le motif est `abc`, alors :

- `xx` peut etre ecrit tel quel
- `abc` doit etre remplace par `***`

Apres ca, tout le debut :

```text
xxabc
```

nous a deja servi.

Il ne faut garder que :

```text
zz
```

`remove_prefix` sert exactement a ca.

### Pourquoi `memmove()` et pas juste un indice

On pourrait imaginer une autre strategie :

- garder un indice de debut logique
- ne pas deplacer les octets

Mais ici, deplacer les donnees est simple et rend le reste du code tres lisible :

- ce qui reste utile est toujours au debut du `stash`
- `memmem()` peut toujours travailler sur `stash` directement

### Pourquoi `memmove()` est necessaire ici

Cette fois les zones se chevauchent vraiment.

Exemple :

```c
memmove(stash, stash + count, *stash_len - count);
```

La source et la destination sont dans le meme buffer, avec recouvrement.

`memmove()` est prevu pour ca.

### Pourquoi on ne fait pas de `realloc()` pour retrecir

Parce que ce n'est pas necessaire pour cet exercice.

Le `stash_len` logique suffit.
Le buffer peut rester un peu plus grand physiquement.

Ca simplifie le code et evite des reallocations inutiles.

## 5.6 `process_stash`

Reference : [filter.c](/home/krimi/Documents/42github/exam/lvl1/filter/filter.c#L216)

Code :

```c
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
```

### C'est la fonction la plus importante

Si tu dois vraiment comprendre une seule fonction a fond, c'est celle-ci.

Elle contient la logique centrale de l'exercice.

### Son but

Prendre le contenu actuel du `stash` et :

- remplacer toutes les occurrences completes du motif deja visibles
- ecrire tout ce qu'on peut ecrire sans risque
- garder seulement la fin qui pourrait encore servir avec la lecture suivante

### Les parametres

```c
char **stash
size_t *stash_len
```

Comme avant :

- on manipule le tampon lui-meme
- on modifie sa longueur logique

```c
const char *needle
size_t needle_len
```

Le motif qu'on cherche et sa longueur.

```c
const char *stars
```

Le buffer deja rempli de `*`, de meme longueur que le motif.

```c
int flush_all
```

Ce parametre indique si on est :

- en lecture normale (`0`)
- ou a la fin du fichier (`1`)

Quand on est en fin de fichier, on sait qu'il n'y aura plus de suite possible.
Donc tout ce qui reste dans le `stash` peut etre vide.

### Premiere partie : chercher les occurrences completes

```c
while (*stash_len >= needle_len)
```

Pourquoi cette condition ?

Si le `stash` est plus court que le motif, il est impossible de contenir une occurrence complete.

Donc ca ne sert a rien d'appeler `memmem()`.

```c
match = memmem(*stash, *stash_len, needle, needle_len);
if (match == NULL)
	break ;
```

`memmem()` cherche la premiere occurrence du bloc `needle` dans le bloc `stash`.

Pourquoi `memmem()` est parfaite ici ?

Parce qu'elle travaille sur :

- des pointeurs memoire
- une taille explicite

Elle ne depend pas du `\0`.

C'est ideal pour manipuler des buffers lus avec `read()`.

### Pourquoi pas `strstr()`

Parce que `strstr()` attend des chaines C null-terminees.

Or notre `stash` n'est pas gere comme une chaine C classique :

- il a une taille logique `stash_len`
- il n'est pas force d'avoir un `\0` final

`memmem()` est donc plus adaptee.

### Calcul de `prefix_len`

```c
prefix_len = (size_t)(match - *stash);
```

Si `match` pointe sur l'occurrence trouvee, alors :

- `match - *stash` donne le nombre d'octets avant cette occurrence

Exemple :

```text
stash  = "zzabcxx"
needle = "abc"
```

Alors `match` pointe sur le `a`, donc :

```text
prefix_len = 2
```

### Ecriture de la partie avant le motif

```c
if (write_all(*stash, prefix_len) != 0)
	return (1);
```

Cette partie n'appartient pas au motif.
Elle doit donc sortir telle quelle.

Dans l'exemple :

```text
"zzabcxx"
```

on ecrit :

```text
"zz"
```

### Ecriture des etoiles a la place du motif

```c
if (write_all(stars, needle_len) != 0)
	return (1);
```

On remplace l'occurrence par autant d'etoiles que sa longueur.

### Suppression de ce qu'on vient de consommer

```c
remove_prefix(*stash, stash_len, prefix_len + needle_len);
```

On retire du `stash` :

- le prefixe qu'on vient d'ecrire
- le motif qu'on vient de remplacer

Ainsi, le `stash` ne contient plus que la suite non encore traitee.

### Pourquoi la boucle recommence

Parce qu'il peut y avoir plusieurs occurrences dans le tampon.

Exemple :

```text
abcXXabcYYabc
```

Il faut toutes les traiter.

Donc :

- on trouve la premiere
- on consomme ce qui precede + le motif
- on recommence sur le reste

### Deuxieme partie : que faire s'il ne reste plus de motif complet ?

Une fois la boucle terminee, deux possibilites :

1. on n'a plus d'occurrence complete dans le `stash`
2. ou le `stash` est devenu plus petit que le motif

Mais il reste peut-etre du contenu.

La question devient :

Peut-on tout ecrire ?

Reponse :

- si `flush_all == 1`, oui
- sinon, non, pas forcement

### Cas `flush_all == 1`

```c
if (flush_all)
	safe_len = *stash_len;
```

Si on est a la fin du fichier, plus rien n'arrivera.

Donc il n'y a plus de risque qu'une fin de `stash` soit completee plus tard.

On peut tout ecrire.

### Cas lecture normale

```c
else if (*stash_len >= needle_len)
	safe_len = *stash_len - (needle_len - 1);
else
	safe_len = 0;
```

Ici est l'idee cle.

On garde les `needle_len - 1` derniers octets.

Pourquoi ?

Parce qu'une occurrence future pourrait commencer dans cette zone de fin.

Exemple avec motif `abcde` :

Si le `stash` se termine par :

```text
abcd
```

alors la prochaine lecture pourrait commencer par `e`,
et on aurait une occurrence coupee entre deux `read()`.

Il faut donc conserver cette fin.

### Exemple concret pas a pas

Motif :

```text
abc
```

Supposons que le `stash` apres traitement des occurrences completes contienne :

```text
zzab
```

Il n'y a pas de `abc` complet.

Mais :

- `zz` est sur
- `ab` n'est pas sur

Pourquoi `ab` n'est pas sur ?

Parce que le prochain `read()` peut apporter `c`.

Donc :

```c
safe_len = 4 - (3 - 1) = 2
```

On ecrit les 2 premiers octets (`zz`), et on garde `ab`.

### Ecriture de la partie sure

```c
if (safe_len > 0)
{
	if (write_all(*stash, safe_len) != 0)
		return (1);
	remove_prefix(*stash, stash_len, safe_len);
}
```

On vide la partie "garantie sans danger" du debut du tampon.

Le reste demeure pour la prochaine lecture.

### Pourquoi cette fonction est la clef de l'exercice

Parce qu'elle gere exactement ce que le correcteur veut tester :

- les motifs presents
- les motifs coupes entre deux `read()`
- l'ecriture progressive du resultat
- la conservation minimale du contexte necessaire

## 5.7 `main`

Reference : [filter.c](/home/krimi/Documents/42github/exam/lvl1/filter/filter.c#L250)

Code :

```c
int	main(int argc, char **argv)
{
	char	buffer[READ_SIZE];
	char	*stash;
	char	*stars;
	char	*needle;
	size_t	needle_len;
	size_t	stash_len;
	ssize_t	bytes_read;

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
```

### Role general de `main`

`main` ne contient pas l'algorithme detaille de remplacement.

Son role est plutot :

1. verifier les arguments
2. initialiser les ressources
3. lire l'entree morceau par morceau
4. appeler les fonctions auxiliaires
5. gerer les erreurs et la liberation memoire

### Verification des arguments

```c
if (argc != 2 || argv[1][0] == '\0')
	return (1);
```

Le sujet impose :

- un seul argument exactement
- argument non vide

Donc :

- `argc != 2` -> erreur
- `argv[1][0] == '\0'` -> chaine vide -> erreur

Ici, le sujet ne demande pas de message d'erreur pour un mauvais appel.
Donc on retourne simplement `1`.

### Recuperation du motif

```c
needle = argv[1];
needle_len = strlen(needle);
```

On garde :

- le pointeur sur le motif
- sa longueur, calculee une seule fois

Pourquoi calculer la longueur une seule fois ?

Parce que cette information est reutilisee partout :

- pour `memmem`
- pour la taille des etoiles
- pour savoir combien garder dans le `stash`

Ce serait inutile de rappeler `strlen()` partout.

### Initialisation du `stash`

```c
stash = NULL;
stash_len = 0;
```

Au debut il n'y a rien en attente.

### Construction du buffer d'etoiles

```c
stars = build_stars(needle_len);
if (stars == NULL)
	return (print_errno_error());
```

On prepare une fois pour toutes la representation remplacee du motif.

### La boucle de lecture

```c
bytes_read = read(STDIN_FILENO, buffer, READ_SIZE);
while (bytes_read > 0)
{
	...
	bytes_read = read(STDIN_FILENO, buffer, READ_SIZE);
}
```

On lit dans un buffer fixe de taille `READ_SIZE`.

Pourquoi un buffer fixe ici, si le sujet parle de tailles aleatoires ?

Parce que la taille du buffer local n'est pas le probleme.
Le sujet veut dire que le `read()` utilise par le testeur peut decider de renvoyer :

- parfois 3 octets
- parfois 17
- parfois 1
- parfois 1024

meme si toi tu demandes 1024.

Donc le programme doit etre correct quelle que soit la taille reellement renvoyee.

### Que fait la boucle a chaque iteration

1. `append_chunk()` ajoute ce qu'on vient de lire au `stash`
2. `process_stash(..., 0)` traite tout ce qui peut l'etre, sans tout vider a la fin

Le `0` signifie :

- on n'est pas encore a la fin du fichier
- donc il faut garder une reserve de fin si necessaire

### Gestion des erreurs dans la boucle

Si `append_chunk()` ou `process_stash()` echoue :

- on libere `stars`
- on libere `stash`
- on retourne `1`

### Gestion d'une erreur de lecture

```c
if (bytes_read < 0)
{
	free(stars);
	free(stash);
	return (print_errno_error());
}
```

Si `read()` echoue :

- on nettoie la memoire
- on affiche l'erreur conforme au sujet
- on retourne `1`

### Traitement final apres EOF

```c
if (process_stash(&stash, &stash_len, needle, needle_len, stars, 1) != 0)
```

Quand `read()` renvoie `0`, on est a la fin du fichier.

La subtilite importante est ici :

Pendant la lecture normale, on gardait peut-etre une fin de `stash` "au cas ou".

Mais maintenant il n'y aura plus jamais de donnees supplementaires.

Donc cette fois on appelle :

```c
process_stash(..., 1)
```

Le `1` signifie :

- "tu peux maintenant tout vider"

### Liberation finale

```c
free(stars);
free(stash);
return (0);
```

On libere proprement ce qui a ete alloue.

## 6. Pourquoi cette solution gere correctement les motifs coupes

Prenons un exemple detaille.

Motif :

```text
abc
```

Entree logique :

```text
xxabczz
```

Mais `read()` renvoie :

```text
1ere lecture : "xxa"
2eme lecture : "bcz"
3eme lecture : "z"
```

### Apres la 1ere lecture

`stash = "xxa"`

Il n'y a pas `abc` complet.

Comme on n'est pas a la fin du fichier, on garde les `needle_len - 1 = 2` derniers caracteres :

- on peut ecrire `x`
- on garde `xa`

### Apres la 2eme lecture

On ajoute `"bcz"` :

```text
stash = "xabcz"
```

Cette fois `memmem()` trouve `abc`.

On ecrit :

- `x`
- puis `***`

Il reste :

```text
z
```

### Apres la 3eme lecture

On ajoute `"z"` :

```text
stash = "zz"
```

Pas de motif, fin de fichier ensuite, donc on vide tout.

Sortie totale :

```text
xx***zz
```

Ce qui est correct.

## 7. Pourquoi la solution remplace correctement sans chevauchement

Considere :

```bash
printf 'aaaaa\n' | ./filter aa
```

Le comportement attendu de type `sed 's/aa/**/g'` est :

```text
****a
```

Pas :

```text
*****
```

Pourquoi ?

Parce que les remplacements globaux standards se font de gauche a droite,
sans reutiliser les caracteres deja consommes dans une occurrence precedente.

Notre code respecte ca naturellement :

- on trouve la premiere occurrence
- on la consomme
- on continue apres elle

On ne cherche jamais des occurrences qui se recouvrent avec une occurrence deja remplacee.

## 8. Pourquoi `memmem()` est tres adaptee ici

Le sujet t'autorise :

- `memmem`
- `memmove`

Ce n'est pas un hasard.

`memmem()` est parfaite quand :

- tu manipules des buffers binaires ou semi-binaires
- tu as une taille explicite
- tu ne veux pas dependre d'un `\0`

Ici, le `stash` est justement un bloc memoire avec :

- une adresse
- une longueur

Pas forcement une vraie chaine C.

Donc `memmem(stash, stash_len, needle, needle_len)` est plus propre que d'essayer de bricoler avec des fonctions de chaine classiques.

## 9. Pourquoi `memmove()` est tres adaptee ici

On l'utilise a deux endroits :

1. pour copier les nouvelles donnees a la fin du `stash`
2. pour deplacer vers la gauche la partie restante du `stash`

Le cas le plus important est le deuxieme, parce qu'il y a chevauchement.

Exemple :

```text
abcdef
```

Si on retire les 2 premiers octets, on veut obtenir :

```text
cdef
```

Ca revient a recopier dans le meme buffer :

- source : a partir de `stash + 2`
- destination : `stash`

`memmove()` est faite pour ce cas.

## 10. Complexite de la solution

Pour un exercice d'examen, ce n'est pas le point principal, mais c'est utile a comprendre.

### Memoire

La memoire dynamique principale est le `stash`.

Il contient seulement :

- ce qui vient d'etre lu
- moins ce qu'on a deja pu ecrire

En pratique, on essaye de le garder petit en evacuant regulierement la partie sure.

### Temps

On fait regulierement des appels a :

- `memmem()`
- `memmove()`
- `write()`

Ce n'est pas une solution "theorique optimale" au sens algorithmique le plus pointu,
mais c'est une solution tres adaptee a l'exercice :

- claire
- robuste
- conforme aux fonctions autorisees

## 11. Les erreurs classiques a eviter en examen

Voici les erreurs les plus frequentes sur ce type de sujet.

### 1. Traiter chaque `read()` separement

Erreur la plus grave.

Ca casse tous les motifs coupes entre deux lectures.

### 2. Utiliser `strstr()` sur un buffer lu avec `read()`

Probleme :

- `read()` ne met pas de `\0`
- ton buffer n'est pas forcement une chaine C valide

### 3. Tout ecrire trop tot

Si tu ecris toute la fin du tampon apres chaque lecture,
tu peux detruire une occurrence qui commencait a la fin et devait se finir au `read()` suivant.

### 4. Garder trop peu de caracteres

Il faut garder `needle_len - 1`, pas moins.

### 5. Oublier de vider le tampon final a EOF

Ce qu'on gardait "au cas ou" doit etre ecrit a la fin.

### 6. Ne pas gerer les `write()` partiels

Rare en petits tests, mais techniquement faux.

### 7. Mauvaise gestion des arguments

Le sujet veut :

- exactement un argument
- non vide

## 12. Comment j'aurais raisonne a l'examen

Si je tombe sur ce sujet, mon raisonnement serait :

1. Le coeur du probleme n'est pas le remplacement de chaine.
2. Le coeur du probleme est la lecture par morceaux.
3. Donc il faut un tampon persistant entre les `read()`.
4. Dans ce tampon, je traite ce qui est certain.
5. Je garde a la fin juste assez de caracteres pour permettre une occurrence coupee.
6. A EOF, je vide tout.

C'est vraiment ca la cle mentale du sujet.

## 13. Resume ultra court a retenir

Si tu veux une version tres compacte a memoriser :

- `read()` peut couper le motif
- donc il faut un `stash`
- on ajoute chaque lecture au `stash`
- on remplace les occurrences completes
- on ecrit seulement la partie sure
- on garde `needle_len - 1` caracteres en fin de tampon
- a EOF, on vide tout

## 14. Tests utiles a connaitre

### Cas simple

```bash
printf 'abcdefaaaabcdeabcabcdabc\n' | ./filter abc | cat -e
```

Attendu :

```text
***defaaa***de******d***$
```

### Motif plus long

```bash
printf 'ababcabababc\n' | ./filter ababc | cat -e
```

Attendu :

```text
*****ab*****$
```

### Chevauchement logique

```bash
printf 'aaaaa\n' | ./filter aa | cat -e
```

Attendu :

```text
****a$
```

### Argument invalide

```bash
./filter
./filter ''
./filter a b
```

Attendu :

- code de retour `1`

## 15. Ce que tu dois surtout retenir pour progresser

Sur ce genre de sujet, la bonne question n'est pas seulement :

> "Comment remplacer une sous-chaine ?"

La vraie bonne question est :

> "Qu'est-ce qui peut etre casse par une lecture en plusieurs morceaux ?"

Dans `filter`, toute la difficulte est la.

Une fois que tu vois ca, le reste devient une organisation propre du tampon :

- ajouter
- chercher
- ecrire
- conserver la fin utile

Si tu veux, dans l'etape suivante je peux aussi te faire un deuxieme document plus "pedago examen", avec :

- une version simplifiee de l'algo
- un schema visuel lecture par lecture
- et une mini fiche "comment refaire seul au brouillon".
