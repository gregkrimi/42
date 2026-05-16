#include "minishell.h"
/*
** append_char() ajoute un seul caractere a la string result.
**
** Exemple :
**   result = "ab", c = 'c' -> retourne "abc".
*/
char	*append_char(char *result, char c)
{
	char	tmp[2];

	tmp[0] = c;
	tmp[1] = '\0';
	return (safe_strjoin(result, tmp));
}
