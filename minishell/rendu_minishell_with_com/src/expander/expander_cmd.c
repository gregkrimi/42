#include "minishell.h"
/*
** remove_arg_at() supprime cmd->args[index] du tableau d'arguments.
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["echo", "", "ok", NULL]
**   index = 1
**
**   free(cmd->args[index])
**     libere la string vide a l'index 1
**
**   boucle de decalage:
**     cmd->args[1] = cmd->args[2], donc "ok"
**     index devient 2
**
**   cmd->args[index] = NULL
**     cmd->args = ["echo", "ok", NULL]
*/
/*
** LOGIQUE DE LA FONCTION remove_arg_at()
**
** Role: supprimer un argument devenu vide apres expansion.
** Pourquoi: bash supprime un $EMPTY non quote, mais garde "" comme argument
** vide.
** La fonction decale les cases du tableau vers la gauche.
** Exemple: ["echo", "", "ok"] devient ["echo", "ok"].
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
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["echo", "\"$USER\"", "$EMPTY", NULL]
**   shell->env contient "USER=krimi" et EMPTY n'existe pas
**
**   i = 0:
**     old = "echo", quoted = 0, new = "echo"
**     cmd->args[0] devient "echo", puis i devient 1
**
**   i = 1:
**     old = "\"$USER\"", quoted = 1, new = "krimi"
**     cmd->args[1] devient "krimi", puis i devient 2
**
**   i = 2:
**     old = "$EMPTY", quoted = 0, new = ""
**     comme new est vide et non quote, remove_arg_at supprime l'arg
**
**   resultat:
**     cmd->args = ["echo", "krimi", NULL]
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
** Exemple complet avec l'evolution des variables :
**   cmds = cmd1 -> cmd2 -> NULL
**   cmd1->args = ["echo", "\"$USER\"", NULL]
**   cmd2->args = ["grep", "k", NULL]
**
**   current = cmd1:
**     expand(cmd1) transforme "\"$USER\"" en "krimi"
**     expand_redirs(cmd1) prepare ses redirections
**
**   current = cmd2:
**     expand(cmd2) garde ["grep", "k", NULL]
**     expand_redirs(cmd2) prepare ses redirections
**
**   current devient NULL, la boucle s'arrete.
*/
/*
** LOGIQUE DE LA FONCTION expand_cmds()
**
** Role: expanser toutes les commandes d un pipeline.
** Pourquoi: les enfants du pipeline doivent recevoir leurs args et redirs
** deja prepares.
** La fonction traite aussi les redirections de chaque commande.
** Exemple: echo "$USER" | grep k expanse les deux commandes avant fork.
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
