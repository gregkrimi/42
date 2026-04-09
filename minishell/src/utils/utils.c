#include "minishell.h"

/* Retourne la longueur du mot a partir de l'index i */
int	word_len(char *line, int i)
{
	int	start;

	start = i;
	while (line[i] && line[i] != ' ' && line[i] != '\t'
		&& line[i] != '|' && line[i] != '<' 
		&& line[i] != '>')
		i++;
	return (i - start);
}