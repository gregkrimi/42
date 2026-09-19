#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

/*
 * Cette fonction indique si la position du stylo est dans le plateau.
 * On l'utilise avant de dessiner, car le stylo a le droit de se déplacer
 * en dehors du plateau, mais une position extérieure ne correspond à
 * aucune case du tableau.
 */
static int	is_inside(int x, int y, int width, int height)
{
	return (x >= 0 && x < width && y >= 0 && y < height);
}

/*
 * Cette fonction lit les commandes une par une sur l'entrée standard.
 * Le stylo commence en haut à gauche, à la position (0, 0), et il est levé.
 * La commande 'x' change son état. Lorsqu'on le baisse, on dessine tout de
 * suite la case courante. Ensuite, chaque déplacement effectué avec le stylo
 * baissé dessine la nouvelle position, si elle se trouve dans le plateau.
 */
static void	draw_initial_board(int *board, int width, int height)
{
	char	command;
	int		x;
	int		y;
	int		pen_down;

	x = 0;
	y = 0;
	pen_down = 0;
	while (read(0, &command, 1) > 0)
	{
		if (command == 'w')
			y--;
		else if (command == 'a')
			x--;
		else if (command == 's')
			y++;
		else if (command == 'd')
			x++;
		else if (command == 'x')
			pen_down = !pen_down;
		if (pen_down && is_inside(x, y, width, height))
			board[y * width + x] = 1;
	}
}

/*
 * Cette fonction compte les cellules vivantes autour de la case (x, y).
 * On parcourt le petit carré de 3 cases sur 3 centré sur elle, sans compter
 * la case centrale. Une position hors du plateau est ignorée : elle est donc
 * considérée morte, exactement comme le demande le sujet.
 */
static int	count_neighbors(int *board, int x, int y, int width, int height)
{
	int	neighbor_x;
	int	neighbor_y;
	int	count;

	count = 0;
	neighbor_y = y - 1;
	while (neighbor_y <= y + 1)
	{
		neighbor_x = x - 1;
		while (neighbor_x <= x + 1)
		{
			if ((neighbor_x != x || neighbor_y != y)
				&& is_inside(neighbor_x, neighbor_y, width, height))
				count += board[neighbor_y * width + neighbor_x];
			neighbor_x++;
		}
		neighbor_y++;
	}
	return (count);
}

/*
 * Cette fonction calcule une génération complète du jeu de la vie.
 * Une cellule vivante reste vivante avec 2 ou 3 voisines vivantes.
 * Une cellule morte devient vivante avec exactement 3 voisines vivantes.
 * Le résultat est écrit dans un second tableau pour ne pas modifier la
 * génération actuelle pendant qu'elle sert encore aux autres calculs.
 */
static void	make_next_generation(int *board, int *next, int width, int height)
{
	int	x;
	int	y;
	int	neighbors;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			neighbors = count_neighbors(board, x, y, width, height);
			if (board[y * width + x] == 1)
				next[y * width + x] = (neighbors == 2 || neighbors == 3);
			else
				next[y * width + x] = (neighbors == 3);
			x++;
		}
		y++;
	}
}

/*
 * Cette fonction affiche le plateau ligne par ligne.
 * Une cellule vivante est affichée avec 'O', une cellule morte avec un espace,
 * puis un retour à la ligne est écrit après chaque ligne du plateau.
 */
static void	print_board(int *board, int width, int height)
{
	int	x;
	int	y;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			if (board[y * width + x] == 1)
				putchar('O');
			else
				putchar(' ');
			x++;
		}
		putchar('\n');
		y++;
	}
}

/*
 * Le programme vérifie qu'il reçoit bien les trois nombres attendus, crée
 * deux plateaux remplis de zéros grâce à calloc, puis lit le dessin initial.
 * Pour chaque itération, il calcule le prochain plateau et échange simplement
 * les deux pointeurs. À la fin, il affiche le plateau courant et libère les
 * deux zones de mémoire, y compris si les pointeurs ont été échangés.
 */
int	main(int argc, char **argv)
{
	int	width;
	int	height;
	int	iterations;
	int	*board;
	int	*next;
	int	*temporary;

	if (argc != 4)
		return (1);
	width = atoi(argv[1]);
	height = atoi(argv[2]);
	iterations = atoi(argv[3]);
	if (width <= 0 || height <= 0 || iterations < 0)
		return (1);
	board = calloc(width * height, sizeof(int));
	next = calloc(width * height, sizeof(int));
	if (board == NULL || next == NULL)
	{
		free(board);
		free(next);
		return (1);
	}
	draw_initial_board(board, width, height);
	while (iterations > 0)
	{
		make_next_generation(board, next, width, height);
		temporary = board;
		board = next;
		next = temporary;
		iterations--;
	}
	print_board(board, width, height);
	free(board);
	free(next);
	return (0);
}
