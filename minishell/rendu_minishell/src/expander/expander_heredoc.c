#include "minishell.h"
/*
** expand_heredoc_line() expand une ligne de heredoc.
**
** Exemple :
**   dans cat << EOF, la ligne "hello $USER" devient "hello krimi"
**   si le delimiter n'etait pas quote.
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
