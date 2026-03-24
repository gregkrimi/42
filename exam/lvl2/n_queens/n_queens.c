#include <stdlib.h>
#include <stdio.h>

/*
** Beaucoup de gens voient "n queens" et pensent tout de suite :
** "c'est un gros exercice de maths".
**
** En realite, le coeur du sujet est plus simple :
**
** - on place une reine colonne par colonne
** - a chaque nouvelle colonne, on essaie toutes les lignes possibles
** - si une position est sure, on continue
** - sinon, on essaye la suivante
**
** C'est donc encore un exercice de backtracking.
**
** Le vrai point important ici est de verifier tres vite si une case est
** attaquee, au lieu de reparcourir tout l'echiquier a chaque essai.
**
** Pour ca, on garde trois tableaux :
** - rows[row]       : une reine occupe deja cette ligne
** - diag_down[idx]  : une reine occupe deja cette diagonale "\"
** - diag_up[idx]    : une reine occupe deja cette diagonale "/"
**
** Ainsi, chaque test de securite devient O(1).
*/

/*
** Affiche une solution au format demande :
** <p1> <p2> <p3> ...
**
** Ici positions[col] contient la ligne de la reine placee dans cette colonne.
**
** Exemple pour n = 4 :
** positions = [1, 3, 0, 2]
**
** Ce qui doit produire :
** 1 3 0 2
*/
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

/*
** Tente de placer une reine dans chaque colonne, de gauche a droite.
**
** Parametres :
** - col        : colonne qu'on est en train de remplir
** - n          : taille de l'echiquier
** - positions  : solution en cours de construction
** - rows       : lignes deja occupees
** - diag_down  : diagonales "\" deja occupees
** - diag_up    : diagonales "/" deja occupees
**
** Idee :
** - si col == n, on a place toutes les reines : on affiche une solution
** - sinon, on essaie chaque ligne de cette colonne
** - si la case n'est pas attaquee, on place la reine
** - on recurse sur la colonne suivante
** - puis on retire la reine pour tester un autre choix
**
** C'est le schema classique :
** choisir / explorer / annuler
*/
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
