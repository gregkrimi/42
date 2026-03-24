# n_queens

Ce `README` est une fiche de revision pour l'exercice `n_queens`.

L'objectif n'est pas seulement d'avoir une solution qui marche.
L'objectif ici est surtout de comprendre :

- ce que demande vraiment le sujet
- pourquoi cet exercice est un backtracking classique
- comment tester tres vite si une case est attaquee
- a quoi servent les tableaux `rows`, `diag_down` et `diag_up`
- comment raisonner proprement pendant l'examen

Le code explique ici est celui de [n_queens.c](/home/krimi/Documents/42github/exam/lvl2/n_queens/n_queens.c#L1).

## 1. Ce que demande le sujet

Le programme prend un entier `n` en argument :

```bash
./n_queens 4
```

Il doit afficher toutes les solutions du probleme des `n` reines.

Une solution signifie :

- on place `n` reines sur un echiquier `n x n`
- aucune reine ne doit attaquer une autre

Une reine attaque :

- sa ligne
- sa colonne
- ses deux diagonales

Le format demande par le sujet est :

```text
<p1> <p2> <p3> ...
```

ou `pi` est la ligne de la reine placee dans la colonne `i`.

Exemple pour `n = 4` :

```text
1 3 0 2
2 0 3 1
```

Ca veut dire :

- colonne 0 -> ligne 1
- colonne 1 -> ligne 3
- colonne 2 -> ligne 0
- colonne 3 -> ligne 2

## 2. Pourquoi cet exercice est plus simple qu'il n'en a l'air

Le mot "echiquier" impressionne souvent, mais l'idee est tres proche de
`permutations`.

Dans `permutations`, on fait :

1. je choisis un caractere
2. je recurse
3. j'annule

Ici, c'est presque pareil :

1. je choisis une ligne pour la colonne courante
2. je recurse sur la colonne suivante
3. j'annule

La vraie difference est qu'ici on ne peut pas choisir n'importe quelle ligne :
il faut verifier qu'elle n'est pas attaquee.

## 3. Idee generale de la solution

On place les reines colonne par colonne.

Pourquoi colonne par colonne ?

Parce que le format de sortie demande justement :

- une valeur par colonne

Donc `positions[col] = row` est une representation tres naturelle.

Exemple :

```text
positions[0] = 1
positions[1] = 3
positions[2] = 0
positions[3] = 2
```

reprend exactement la solution :

```text
1 3 0 2
```

Ensuite, pour chaque colonne :

- on essaie chaque ligne de `0` a `n - 1`
- si la case est sure, on place la reine
- on recurse
- puis on retire la reine

## 4. Le vrai point cle : tester une case en O(1)

Si a chaque tentative on reparcourt toutes les reines deja posees, le code
devient plus lourd et plus difficile a ecrire proprement.

La bonne idee est de memoriser ce qui est deja occupe.

On garde trois tableaux :

- `rows[row]`
- `diag_down[index]`
- `diag_up[index]`

### 4.1 `rows`

`rows[row] == 1` signifie :

- une reine est deja sur cette ligne

Comme on place une seule reine par colonne, il suffit alors de verifier la ligne.

### 4.2 Diagonale `\`

Sur cette diagonale, la valeur importante est :

```text
row - col
```

Toutes les cases ayant le meme `row - col` sont sur la meme diagonale `\`.

Probleme :

- `row - col` peut etre negatif

Solution :

On ajoute `n - 1` pour ramener tout dans `[0 ; 2n - 2]`.

Donc l'indice devient :

```text
row - col + (n - 1)
```

### 4.3 Diagonale `/`

Sur cette diagonale, la valeur importante est :

```text
row + col
```

Ici pas de negatif.

L'indice est directement :

```text
row + col
```

Lui aussi reste dans `[0 ; 2n - 2]`.

## 5. Petit exemple visuel

Prenons `n = 4`.

Au debut :

```text
positions  = [?, ?, ?, ?]
rows       = [0, 0, 0, 0]
diag_down  = [0, 0, 0, 0, 0, 0, 0]
diag_up    = [0, 0, 0, 0, 0, 0, 0]
```

### Colonne 0

On essaie `row = 0`.

La case est libre, donc on place :

```text
positions[0] = 0
rows[0] = 1
diag_down[0 - 0 + 3] = diag_down[3] = 1
diag_up[0 + 0] = diag_up[0] = 1
```

Puis on passe a la colonne 1.

### Colonne 1

On essaie plusieurs lignes.

- `row = 0` est interdite car la ligne 0 est deja prise
- `row = 1` peut etre interdite par une diagonale
- on continue jusqu'a trouver une case sure

Si aucune ligne ne marche :

- on revient en arriere
- on retire la reine de la colonne precedente
- on essaie une autre ligne dans cette colonne precedente

C'est exactement le mecanisme du backtracking.

## 6. Vue d'ensemble des fonctions

Le fichier contient les fonctions suivantes :

- `print_solution`
- `solve_column`
- `main`

Leur role global est :

- `main` prepare les structures
- `solve_column` contient tout l'algorithme
- `print_solution` affiche une solution complete

## 7. Explication detaillee de chaque fonction

## 7.1 `print_solution`

Reference : [n_queens.c](/home/krimi/Documents/42github/exam/lvl2/n_queens/n_queens.c#L36)

Code :

```c
static int	print_solution(const int *positions, int n)
{
	int	col;

	col = 0;
	while (col < n)
	{
		if (col > 0 && fprintf(stdout, " ") < 0)
			return (1);
		if (fprintf(stdout, "%d", positions[col]) < 0)
			return (1);
		col++;
	}
	if (fprintf(stdout, "\n") < 0)
		return (1);
	return (0);
}
```

### Ce que fait cette fonction

Elle affiche une solution dans le format exact du sujet.

### Pourquoi `positions[col]`

Parce que le sujet demande la ligne de la reine pour chaque colonne.

Cette representation colle donc parfaitement au format final.

## 7.2 `solve_column`

Reference : [n_queens.c](/home/krimi/Documents/42github/exam/lvl2/n_queens/n_queens.c#L72)

Code :

```c
static int	solve_column(int col, int n, int *positions,
	char *rows, char *diag_down, char *diag_up)
{
	int		row;
	size_t	down_index;
	size_t	up_index;

	if (col == n)
		return (print_solution(positions, n));
	row = 0;
	while (row < n)
	{
		down_index = (size_t)(row - col + n - 1);
		up_index = (size_t)(row + col);
		if (!rows[row] && !diag_down[down_index] && !diag_up[up_index])
		{
			positions[col] = row;
			rows[row] = 1;
			diag_down[down_index] = 1;
			diag_up[up_index] = 1;
			if (solve_column(col + 1, n, positions,
					rows, diag_down, diag_up) != 0)
			{
				rows[row] = 0;
				diag_down[down_index] = 0;
				diag_up[up_index] = 0;
				return (1);
			}
			rows[row] = 0;
			diag_down[down_index] = 0;
			diag_up[up_index] = 0;
		}
		row++;
	}
	return (0);
}
```

### Ce que fait cette fonction

C'est le coeur du programme.
Elle tente de remplir une colonne entiere, puis passe a la suivante.

### Comment la lire

Si `col == n` :

- toutes les colonnes ont ete remplies
- on a donc une solution complete
- on l'affiche

Sinon :

- on essaie chaque ligne possible
- on verifie si la ligne et les diagonales sont libres
- si oui, on place la reine
- on recurse
- puis on annule ce placement

### Pourquoi c'est rapide

Parce qu'au lieu de reparcourir toutes les anciennes reines, on fait juste :

```c
!rows[row] && !diag_down[down_index] && !diag_up[up_index]
```

Donc trois acces memoire tres simples.

## 7.3 `main`

Reference : [n_queens.c](/home/krimi/Documents/42github/exam/lvl2/n_queens/n_queens.c#L108)

Code :

```c
int	main(int argc, char **argv)
{
	int		n;
	size_t	diag_count;
	int		*positions;
	char	*rows;
	char	*diag_down;
	char	*diag_up;
	int		status;

	if (argc != 2)
		return (1);
	n = atoi(argv[1]);
	if (n <= 0)
		return (0);
	diag_count = (size_t)(2 * n - 1);
	positions = malloc((size_t)n * sizeof(int));
	rows = calloc((size_t)n, sizeof(char));
	diag_down = calloc(diag_count, sizeof(char));
	diag_up = calloc(diag_count, sizeof(char));
	if (positions == NULL || rows == NULL || diag_down == NULL || diag_up == NULL)
	{
		free(positions);
		free(rows);
		free(diag_down);
		free(diag_up);
		return (1);
	}
	status = solve_column(0, n, positions, rows, diag_down, diag_up);
	free(positions);
	free(rows);
	free(diag_down);
	free(diag_up);
	return (status);
}
```

### Ce que fait cette fonction

Elle :

1. verifie le nombre d'arguments
2. lit `n`
3. alloue les tableaux de travail
4. lance le backtracking
5. libere tout

### Pourquoi les diagonales ont une taille `2n - 1`

Sur un echiquier `n x n`, il y a :

- `2n - 1` diagonales de type `\`
- `2n - 1` diagonales de type `/`

Donc cette taille suffit exactement.

## 8. Pourquoi cette solution est propre en exam

Cette version est interessante parce qu'elle est :

- courte
- facile a expliquer
- facile a debugger
- plus simple que de verifier toutes les reines deja posees a chaque fois

Le schema mental a retenir est :

1. une colonne a la fois
2. j'essaie chaque ligne
3. si ligne + diagonales libres, je place
4. je recurse
5. j'annule

## 9. Tests utiles

```bash
cc -Wall -Wextra -Werror n_queens.c -o n_queens
```

```bash
./n_queens 2 | cat -e
```

Doit produire :

```text
```

```bash
./n_queens 4 | cat -e
```

Doit produire :

```text
1 3 0 2$
2 0 3 1$
```

L'ordre des solutions n'est pas important, donc l'ordre inverse ou un autre
ordre correct reste acceptable.

```bash
./n_queens 1 | cat -e
```

Doit produire :

```text
0$
```

## 10. Ce qu'il faut retenir

Le coeur de `n_queens`, ce n'est pas l'echiquier.

Le vrai coeur, c'est :

- du backtracking
- avec un test de validite rapide

L'idee la plus utile a retenir est :

- une reine par colonne
- une ligne libre
- deux diagonales libres

Si tu retiens ca, tu peux reconstruire l'exercice assez vite meme sous stress.
