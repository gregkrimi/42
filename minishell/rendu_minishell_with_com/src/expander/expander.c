#include "minishell.h"
/*
** append_char() ajoute un seul caractere a la string result.
**
** Exemple complet avec l'evolution des variables :
**   result = "ab"
**   c = 'c'
**
**   tmp[0] = c
**     tmp[0] = 'c'
**
**   tmp[1] = '\0'
**     tmp = "c"
**
**   safe_strjoin(result, tmp)
**     libere l'ancien result et retourne "abc"
*/
char	*append_char(char *result, char c)
{
	char	tmp[2];

	tmp[0] = c;
	tmp[1] = '\0';
	return (safe_strjoin(result, tmp));
}
