#include "minishell.h"
/*
** remove_arg_at() supprime cmd->args[index] du tableau d'arguments.
**
** Exemple :
**   ["echo", "", "ok", NULL] avec index 1 devient
**   ["echo", "ok", NULL].
*/
void	remove_arg_at(t_cmd *cmd, unsigned int index)
{
	free(cmd->args[index]);
	while (cmd->args[index + 1])
	{
		cmd->args[index] = cmd->args[index + 1];
		index++;
	}
	cmd->args[index] = NULL;
}

/*
** expand() applique l'expansion sur tous les arguments d'une commande.
**
** Exemple :
**   echo "$USER" $EMPTY
**   transforme les arguments en ["echo", "krimi", NULL] si EMPTY est vide.
*/
char	**expand(t_cmd *cmd, t_shell *shell)
{
	unsigned int	i;
	char			*old;
	char			*new;
	int				quoted;

	i = 0;
	while (cmd->args && cmd->args[i])
	{
		old = cmd->args[i];
		quoted = arg_has_quotes(old);
		new = expand_arg(old, shell);
		if (!new)
			return (cmd->args);
		cmd->args[i] = new;
		free(old);
		if (new[0] == '\0' && !quoted)
			remove_arg_at(cmd, i);
		else
			i++;
	}
	return (cmd->args);
}

/*
** expand_cmds() applique l'expansion sur toutes les commandes d'un pipeline.
**
** Exemple :
**   echo "$USER" | grep k
**   expand est appele sur echo puis sur grep.
*/
void	expand_cmds(t_cmd *cmds, t_shell *shell)
{
	t_cmd	*current;

	current = cmds;
	while (current)
	{
		if (current->args)
			expand(current, shell);
		expand_redirs(current, shell);
		current = current->next;
	}
}
