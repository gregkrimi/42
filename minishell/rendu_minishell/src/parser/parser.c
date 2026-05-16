#include "minishell.h"
/*
** new_cmd() cree une commande vide.
**
** Le parser construit une liste chainee de t_cmd.
** Chaque t_cmd represente une commande entre deux pipes.
**
** Exemple :
**   echo hello | wc -c
**
** Donne :
**   cmd1 args=["echo", "hello", NULL]
**   cmd2 args=["wc", "-c", NULL]
**
** Au moment de creer une commande, on met tout a NULL/0 :
**   - args    : pas encore d'arguments
**   - redirs  : pas encore de redirections
**   - next    : pas encore de commande apres un pipe
*/
t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;
	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->redirs = NULL;
	cmd->next = NULL;
	return (cmd);
}
/*
** add_arg() ajoute une string a la fin de cmd->args.
**
** cmd->args est un tableau termine par NULL, comme argv pour execve().
**
** Exemple :
**   au debut :
**     cmd->args = ["echo", NULL]
**
**   add_arg(cmd, "hello")
**
**   apres :
**     cmd->args = ["echo", "hello", NULL]
**
** Pourquoi on realloc pas directement ?
** Ici on fait une version manuelle :
**   1. compter les anciens args
**   2. malloc un tableau plus grand
**   3. copier les anciens pointeurs
**   4. ajouter le nouveau
**   5. free l'ancien tableau
**
** Important :
**   On copie les pointeurs des anciennes strings, pas les strings elles-memes.
*/
void	add_arg(t_cmd *cmd, char *value)
{
	char **new_list_args;
	int	i;
	i = 0;
	while (cmd->args && cmd->args[i])
		i++;
	new_list_args = malloc(sizeof(char *) * (i + 2));
	if (!new_list_args)
		return;
	i = 0;
	while (cmd->args && cmd->args[i])
	{
		new_list_args[i] = cmd->args[i];
		i++;
	}
	new_list_args[i] = value;
	i++;
	new_list_args[i] = NULL;
	free (cmd->args);
	cmd->args = new_list_args;
}
/*
** check_redir_target() verifie qu'une redirection est suivie d'un mot.
**
** Un token de redirection ne peut pas etre seul.
** Il doit toujours avoir une cible juste apres.
**
** Exemples invalides :
**   echo >
**   echo <
**   echo > > file
**   cat << | wc
**
** Pourquoi ?
** Parce que apres <, >, >> ou <<, le shell attend toujours :
**   - un nom de fichier
**   - ou un delimiter pour heredoc
**
** Donc le token suivant doit etre TK_WORD.
*/
int	check_redir_target(t_token *tok)
{
	if (!tok->next || tok->next->type != TK_WORD)
	{
		ft_putstr_fd("minishell: syntax error\n", 2);
		return (1);
	}
	return (0);
}
