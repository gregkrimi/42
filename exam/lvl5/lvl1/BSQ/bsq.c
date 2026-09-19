#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

typedef struct s_map
{
	int		line_count;
	int		width;
	char	empty;
	char	obstacle;
	char	full;
	char	**lines;
} t_map;

typedef struct s_square
{
	int	bottom_row;
	int	right_column;
	int	size;
} t_square;

/*
 * Cette fonction place une carte dans un etat vide et connu.
 * Cela permet ensuite de liberer la structure sans risque, meme si une erreur
 * arrive au milieu de la lecture.
 */
static void	init_map(t_map *map)
{
	map->line_count = 0;
	map->width = 0;
	map->empty = 0;
	map->obstacle = 0;
	map->full = 0;
	map->lines = NULL;
}

/*
 * Cette fonction libere chaque ligne deja allouee, puis le tableau de lignes.
 * Elle reinitialise aussi la structure pour ne laisser aucun pointeur invalide.
 */
static void	free_map(t_map *map)
{
	int	row;

	if (map->lines != NULL)
	{
		row = 0;
		while (row < map->line_count)
		{
			free(map->lines[row]);
			row++;
		}
		free(map->lines);
	}
	init_map(map);
}

/*
 * Le sujet autorise tous les caracteres ASCII affichables.
 * Ils vont de l'espace (32) au tilde (126) inclus.
 */
static int	is_printable_character(char character)
{
	return (character >= 32 && character <= 126);
}

/*
 * Les quatre informations de l'en-tete sont separees par des espaces.
 * Cette fonction verifie qu'il y en a au moins un, puis les saute.
 */
static int	skip_spaces(const char *line, ssize_t length, ssize_t *index)
{
	if (*index >= length - 1 || line[*index] != ' ')
		return (0);
	while (*index < length - 1 && line[*index] == ' ')
		(*index)++;
	return (1);
}

/*
 * Cette fonction analyse uniquement la premiere ligne.
 * Le format attendu est : nombre espace vide espace obstacle espace plein.
 * Le nombre doit etre positif et les symboles doivent etre affichables,
 * differents et chacun doit occuper exactement un caractere.
 */
static int	parse_header(const char *line, ssize_t length, t_map *map)
{
	ssize_t	index;
	int		line_count;
	int		digit;
	char	empty;
	char	obstacle;
	char	full;

	if (length <= 0 || line[length - 1] != '\n')
		return (0);
	index = 0;
	line_count = 0;
	if (index >= length - 1 || line[index] < '0' || line[index] > '9')
		return (0);
	while (index < length - 1 && line[index] >= '0' && line[index] <= '9')
	{
		digit = line[index] - '0';
		if (line_count > (INT_MAX - digit) / 10)
			return (0);
		line_count = line_count * 10 + digit;
		index++;
	}
	if (line_count <= 0 || !skip_spaces(line, length, &index))
		return (0);
	if (index >= length - 1 || line[index] == ' '
		|| !is_printable_character(line[index]))
		return (0);
	empty = line[index++];
	if (!skip_spaces(line, length, &index) || index >= length - 1
		|| line[index] == ' ' || !is_printable_character(line[index]))
		return (0);
	obstacle = line[index++];
	if (!skip_spaces(line, length, &index) || index >= length - 1
		|| line[index] == ' ' || !is_printable_character(line[index]))
		return (0);
	full = line[index++];
	if (index != length - 1 || empty == obstacle || empty == full
		|| obstacle == full)
		return (0);
	map->line_count = line_count;
	map->empty = empty;
	map->obstacle = obstacle;
	map->full = full;
	return (1);
}

/*
 * Cette fonction lit et valide une carte entiere avec getline.
 * Elle exige le nombre exact de lignes annonce, une largeur identique partout,
 * au moins une case par ligne, un '\n' final et seulement les caracteres vide
 * ou obstacle. Chaque ligne valide est ensuite copiee dans la structure.
 */
static int	read_map(FILE *stream, t_map *map)
{
	char	*line;
	size_t	capacity;
	ssize_t	length;
	int		row;
	int		column;

	init_map(map);
	line = NULL;
	capacity = 0;
	length = getline(&line, &capacity, stream);
	if (length == -1 || !parse_header(line, length, map))
		goto error;
	map->lines = calloc((size_t)map->line_count, sizeof(char *));
	if (map->lines == NULL)
		goto error;
	row = 0;
	while (row < map->line_count)
	{
		length = getline(&line, &capacity, stream);
		if (length <= 1 || line[length - 1] != '\n')
			goto error;
		if (row == 0)
		{
			if (length - 1 > INT_MAX)
				goto error;
			map->width = (int)(length - 1);
		}
		else if (length - 1 != (ssize_t)map->width)
			goto error;
		column = 0;
		while (column < map->width)
		{
			if (line[column] != map->empty
				&& line[column] != map->obstacle)
				goto error;
			column++;
		}
		map->lines[row] = malloc((size_t)map->width + 1);
		if (map->lines[row] == NULL)
			goto error;
		column = 0;
		while (column < map->width)
		{
			map->lines[row][column] = line[column];
			column++;
		}
		map->lines[row][map->width] = '\0';
		row++;
	}
	if (getline(&line, &capacity, stream) != -1)
		goto error;
	free(line);
	return (1);
error:
	free(line);
	free_map(map);
	return (0);
}

/*
 * Pour agrandir un carre, on regarde trois voisins : haut, gauche et diagonale.
 * Cette petite fonction retourne simplement la plus petite de leurs valeurs.
 */
static int	minimum_of_three(int first, int second, int third)
{
	int	minimum;

	minimum = first;
	if (second < minimum)
		minimum = second;
	if (third < minimum)
		minimum = third;
	return (minimum);
}

/*
 * Cette fonction cherche le plus grand carre avec deux lignes de nombres.
 * Pour une case vide, sa valeur vaut 1 plus le minimum entre la case du haut,
 * celle de gauche et celle en diagonale. Un obstacle vaut toujours 0.
 * Le parcours se fait de haut en bas et de gauche a droite. On remplace le
 * resultat seulement avec un carre strictement plus grand : en cas d'egalite,
 * le premier trouve est donc bien le plus haut, puis le plus a gauche.
 */
static int	find_biggest_square(const t_map *map, t_square *square)
{
	int	*previous;
	int	*current;
	int	*temporary;
	int	row;
	int	column;

	previous = calloc((size_t)map->width, sizeof(int));
	current = calloc((size_t)map->width, sizeof(int));
	if (previous == NULL || current == NULL)
	{
		free(previous);
		free(current);
		return (0);
	}
	square->bottom_row = 0;
	square->right_column = 0;
	square->size = 0;
	row = 0;
	while (row < map->line_count)
	{
		column = 0;
		while (column < map->width)
		{
			if (map->lines[row][column] == map->obstacle)
				current[column] = 0;
			else if (row == 0 || column == 0)
				current[column] = 1;
			else
				current[column] = 1 + minimum_of_three(previous[column],
						current[column - 1], previous[column - 1]);
			if (current[column] > square->size)
			{
				square->size = current[column];
				square->bottom_row = row;
				square->right_column = column;
			}
			column++;
		}
		temporary = previous;
		previous = current;
		current = temporary;
		row++;
	}
	free(previous);
	free(current);
	return (1);
}

/*
 * Le resultat memorise le coin inferieur droit et la taille du meilleur
 * carre.
 * Cette fonction en deduit son coin superieur gauche et remplace ses cases
 * vides par le caractere plein demande dans l'en-tete.
 */
static void	fill_square(t_map *map, const t_square *square)
{
	int	first_row;
	int	first_column;
	int	row;
	int	column;

	if (square->size == 0)
		return ;
	first_row = square->bottom_row - square->size + 1;
	first_column = square->right_column - square->size + 1;
	row = first_row;
	while (row <= square->bottom_row)
	{
		column = first_column;
		while (column <= square->right_column)
		{
			map->lines[row][column] = map->full;
			column++;
		}
		row++;
	}
}

/*
 * Les lignes sont terminees par '\0' dans la structure, donc fputs peut les
 * afficher directement. On remet ensuite le '\n' qui n'avait pas ete copie.
 */
static void	print_map(const t_map *map)
{
	int	row;

	row = 0;
	while (row < map->line_count)
	{
		fputs(map->lines[row], stdout);
		fputs("\n", stdout);
		row++;
	}
}

/*
 * Cette fonction enchaine toutes les etapes pour un flux deja ouvert.
 * Une erreur de lecture, de validation ou d'allocation produit exactement le
 * message demande sur la sortie d'erreur. Sinon la carte resolue est affichee.
 */
static void	solve_stream(FILE *stream)
{
	t_map		map;
	t_square	square;

	if (!read_map(stream, &map))
	{
		fputs("map error\n", stderr);
		return ;
	}
	if (!find_biggest_square(&map, &square))
	{
		fputs("map error\n", stderr);
		free_map(&map);
		return ;
	}
	fill_square(&map, &square);
	print_map(&map);
	free_map(&map);
}

/*
 * Sans argument, la carte vient de l'entree standard.
 * Avec des arguments, chaque fichier est ouvert, traite puis ferme. Un fichier
 * impossible a ouvrir est une carte invalide, mais les fichiers suivants sont
 * tout de meme traites comme le demande le sujet.
 */
int	main(int argc, char **argv)
{
	FILE	*stream;
	int		index;

	if (argc == 1)
	{
		solve_stream(stdin);
		return (0);
	}
	index = 1;
	while (index < argc)
	{
		stream = fopen(argv[index], "r");
		if (stream == NULL)
			fputs("map error\n", stderr);
		else
		{
			solve_stream(stream);
			fclose(stream);
		}
		index++;
	}
	return (0);
}
