#include "minishell.h"
/*
** expand_heredoc_line() expand une ligne de heredoc.
**
** Exemple complet avec l'evolution des variables :
**   line = "hello $USER"
**   shell->env contient "USER=krimi"
**
**   i = 0, result = ""
**   les caracteres h, e, l, l, o et espace sont copies un par un:
**     result = "hello "
**
**   line[i] vaut '$':
**     handle_dollar avance i apres USER
**     result devient "hello krimi"
**
**   line[i] vaut '\0':
**     la boucle s'arrete et retourne "hello krimi"
*/
char	*expand_heredoc_line(char *line, t_shell *shell)
{
	int		i;
	char	*result;

	i = 0;
	result = ft_strdup("");
	if (!result)
		return (NULL);
	while (line && line[i])
	{
		if (line[i] == '$')
		{
			result = handle_dollar(result, line, &i, shell);
			if (!result)
				return (NULL);
		}
		else
		{
			result = append_char(result, line[i]);
			if (!result)
				return (NULL);
			i++;
		}
	}
	return (result);
}
