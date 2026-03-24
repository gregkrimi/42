# permutations

Ce `README` est une fiche de revision pour l'exercice `permutations`.

L'objectif n'est pas seulement d'avoir une solution qui marche.
L'objectif ici est surtout de comprendre :

- ce que demande vraiment le sujet
- pourquoi une recursion naive peut produire un mauvais ordre
- comment garantir l'ordre alphabetique simplement
- a quoi sert chaque tableau dans l'algorithme
- comment raisonner proprement pendant l'examen

Le code explique ici est celui de [permutations.c](/home/krimi/Documents/42github/exam/lvl2/permutations/permutations.c#L1).

## 1. Ce que demande le sujet

Le programme prend une seule chaine en argument :

```bash
./permutations abc
```

Puis il doit afficher toutes les permutations possibles de cette chaine.

Exemple :

```text
abc
acb
bac
bca
cab
cba
```

Le sujet impose aussi une contrainte tres importante :

> The solutions must be given in alphabetical order.

Et le sujet precise qu'il n'y aura pas de doublons dans la chaine d'entree.

Ca veut dire :

- on n'a pas besoin de dedoublonner les permutations
- mais on doit faire tres attention a l'ordre de generation

## 2. Pourquoi une recursion naive peut etre piegeuse

Beaucoup de gens pensent a cette strategie :

1. trier la chaine
2. faire des swaps recursifs
3. afficher chaque resultat

Cette idee marche pour generer des permutations, mais pas toujours pour
l'ordre alphabetique.

Exemple avec `abc` :

- on fixe `a` devant, on obtient `abc`, puis `acb`
- on fixe `b` devant, on obtient `bac`, puis `bca`
- on fixe `c` devant, on peut obtenir `cba`, puis `cab`

On a alors :

```text
abc
acb
bac
bca
cba
cab
```

Le probleme est a la fin :

- `cab` devrait apparaitre avant `cba`

Conclusion :

Trier au debut ne suffit pas si on fait ensuite des swaps "bruts".

## 3. Idee generale de la bonne solution

La bonne idee est de construire la permutation caractere par caractere.

On utilise :

- `letters` : la chaine triee une seule fois
- `current` : la permutation en cours de construction
- `used` : un tableau qui dit quels caracteres de `letters` sont deja utilises

Principe :

1. on trie les lettres
2. on remplit `current[0]`, puis `current[1]`, puis `current[2]`, etc.
3. a chaque position, on choisit la plus petite lettre encore disponible
4. on recurse
5. quand on revient, on "annule" le choix pour essayer la suivante

Comme les lettres disponibles sont parcourues de gauche a droite dans
une chaine triee, les permutations sortent directement dans le bon ordre.

## 4. Petit exemple visuel

Avec `abc` :

Au debut :

```text
letters = abc
used    = 000
current = ???
```

### Etape 1

Pour la premiere position, on essaie dans l'ordre :

- `a`
- puis `b`
- puis `c`

On commence donc par :

```text
current = a??
used    = 100
```

### Etape 2

Pour la deuxieme position, parmi les lettres restantes, on essaie :

- `b`
- puis `c`

On obtient d'abord :

```text
current = ab?
used    = 110
```

Puis la troisieme position vaut forcement `c` :

```text
current = abc
```

On affiche `abc`.

Ensuite on revient en arriere, on remplace le `b` par `c`, puis on remet `b`
a la fin :

```text
acb
```

Puis on recommence avec `b` en premiere position, puis `c`.

Au final, l'ordre affiche est naturellement :

```text
abc
acb
bac
bca
cab
cba
```

## 5. Vue d'ensemble des fonctions

Le fichier contient les fonctions suivantes :

- `ft_strlen`
- `sort_string`
- `build_sorted_letters`
- `generate_permutations`
- `main`

Leur role global est :

- `main` orchestre tout
- `generate_permutations` contient le coeur du backtracking
- `sort_string` garantit l'ordre de depart
- les autres fonctions servent a preparer les donnees proprement

## 6. Explication detaillee de chaque fonction

## 6.1 `ft_strlen`

Reference : [permutations.c](/home/krimi/Documents/42github/exam/lvl2/permutations/permutations.c#L32)

Code :

```c
static size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (len);
}
```

### Ce que fait cette fonction

Elle calcule la longueur de la chaine.

### Pourquoi elle existe

Parce que `strlen()` n'est pas dans les fonctions autorisees.

## 6.2 `sort_string`

Reference : [permutations.c](/home/krimi/Documents/42github/exam/lvl2/permutations/permutations.c#L50)

Code :

```c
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
```

### Ce que fait cette fonction

Elle trie les caracteres dans l'ordre croissant.

### Pourquoi c'est important

Sans tri initial, on ne peut pas garantir que la generation se fera dans
l'ordre alphabetique.

### Pourquoi un tri simple suffit

L'entree est une petite chaine.
On ne cherche pas la performance absolue ici.
On cherche surtout un code tres simple a reecrire en exam.

## 6.3 `build_sorted_letters`

Reference : [permutations.c](/home/krimi/Documents/42github/exam/lvl2/permutations/permutations.c#L78)

Code :

```c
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
```

### Ce que fait cette fonction

Elle cree une copie modifiable de la chaine d'entree puis la trie.

### Pourquoi une copie

- pour ne pas modifier `argv[1]`
- pour avoir notre propre buffer
- pour separer clairement la preparation des donnees et l'algo principal

## 6.4 `generate_permutations`

Reference : [permutations.c](/home/krimi/Documents/42github/exam/lvl2/permutations/permutations.c#L112)

Code :

```c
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
```

### Ce que fait cette fonction

C'est le coeur du programme.
Elle construit toutes les permutations par backtracking.

### Comment la lire

Si `depth == len` :

- on a rempli toute la permutation
- on peut l'afficher

Sinon :

- on parcourt toutes les lettres triees
- si une lettre n'est pas encore utilisee, on la place
- on recurse pour remplir la position suivante
- puis on l'"annule" pour essayer une autre possibilite

### Pourquoi l'ordre alphabetique est garanti

Parce qu'a chaque profondeur :

- `letters` est triee
- on parcourt `i` de gauche a droite
- on choisit donc toujours la plus petite lettre libre d'abord

C'est cette propriete qui remplace les swaps et donne un ordre correct.

## 6.5 `main`

Reference : [permutations.c](/home/krimi/Documents/42github/exam/lvl2/permutations/permutations.c#L140)

Code :

```c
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
```

### Ce que fait cette fonction

Elle :

1. verifie les arguments
2. mesure la longueur de la chaine
3. prepare la copie triee
4. alloue les buffers de travail
5. lance la recursion
6. libere toute la memoire

### A quoi servent les deux tableaux de travail

`current`

- contient la permutation en cours
- sa taille est `len + 1` pour garder le `'\0'`

`used`

- indique quelles lettres ont deja ete prises
- `used[i] == 1` signifie : `letters[i]` est deja placee

## 7. Pourquoi cette solution est propre en exam

Elle est tres interessante parce qu'elle est :

- simple a expliquer
- facile a debugger
- naturellement correcte pour l'ordre alphabetique
- sans magie inutile

Le schema mental a retenir est :

1. je trie
2. je choisis une lettre libre
3. je recurse
4. j'annule

Si tu retiens ce schema, tu peux rebatir l'exercice meme sous stress.

## 8. Complexite

Il y a `n!` permutations pour une chaine de longueur `n`.

On ne peut pas faire mieux que les afficher toutes, donc la croissance est
forcement tres rapide.

Ce n'est pas un probleme ici : c'est la nature meme du sujet.

## 9. Tests utiles

```bash
cc -Wall -Wextra -Werror permutations.c -o permutations
```

```bash
./permutations a | cat -e
```

Doit produire :

```text
a$
```

```bash
./permutations ab | cat -e
```

Doit produire :

```text
ab$
ba$
```

```bash
./permutations abc | cat -e
```

Doit produire :

```text
abc$
acb$
bac$
bca$
cab$
cba$
```

## 10. Ce qu'il faut retenir

Le point cle de l'exercice n'est pas juste "faire de la recursion".

Le vrai point cle est :

- generer les permutations
- tout en respectant l'ordre alphabetique

La methode la plus simple pour y arriver est :

- trier d'abord
- construire la reponse caractere par caractere
- utiliser un tableau `used`

C'est cette idee qu'il faut garder en tete pour l'examen.
