#include "minishell.h"
/*
** Libère toute la liste de tokens créée par le lexer.
**
** Pourquoi sauvegarder tmp avant free ?
** free(current) libère la mémoire du token — après ça, current->next
** n'est plus accessible. On sauvegarde next dans tmp avant de free.
**
** Pourquoi seulement free value si TK_WORD ?
** Dans le lexer, seul ft_substr (pour TK_WORD) malloc la value.
** Les autres types (PIPE, REDIR...) ont une value littérale ("|", "<"...)
** qui n'est pas malloc'd — la free serait un crash.
**
** Exemple :
**   apres lexer("echo hi"), libere les tokens WORD "echo" et "hi".
*/
void	free_tokens(t_token **list)
{
	t_token	*current;
	t_token	*tmp;
	current = *list;
	while (current)
	{
		if (current->type == TK_WORD)
			free(current->value);
		tmp = current->next;
		free(current);
		current = tmp;
	}
}
/*
** Libère toute la liste de commandes créée par le parser.
**
** Pour chaque t_cmd, il faut libérer dans l'ordre :
**   1. Chaque string dans args[i]
**      (ft_strdup dans le parser, puis parfois remplacee par l'expander)
**   2. Le tableau args lui-meme
**      (malloc dans add_arg, puis agrandi a chaque nouvel argument)
**   3. redirs                     (malloc'd par add_redir/new_redir)
**   4. Le t_cmd lui-même           (malloc'd par new_cmd)
**
** Pourquoi vérifier if (current->args) ?
** Une cmd sans arguments aurait args = NULL — indexer NULL crasherait.
**
** Même principe que free_tokens : sauvegarder next avant free.
**
** Exemple :
**   apres parser("echo hi | wc"), libere les deux t_cmd du pipeline.
*/
void	free_cmds(t_cmd **list)
{
	t_cmd			*tmp;
	t_cmd			*current;
	unsigned int	i;
	current = *list;
	while (current)
	{
		if (current->args)
		{
			i = 0;
			while (current->args[i])
			{
				free(current->args[i]);
				i++;
			}
			free(current->args);
		}
		tmp = current->next;
		if (current->redirs)
			free_redirs(current->redirs);
		free(current);
		current = tmp;
	}
}
/*
** free_redirs() libere la liste de redirections d'une commande.
**
** Exemple :
**   [R_OUT, "a"] -> [R_OUT, "b"] -> NULL
**
** Il faut liberer :
**   - redir->file, car new_redir() fait ft_strdup(file)
**   - redir->heredoc_fd si un heredoc prepare n'a pas encore ete consomme
**   - redir, car new_redir() fait malloc(sizeof(t_redir))
*/
void	free_redirs(t_redir *redirs)
{
	t_redir	*current;
	t_redir	*tmp;
	current = redirs;
	while (current)
	{
		tmp = current->next;
			free(current->file);
			if (current->heredoc_fd != -1)
				close(current->heredoc_fd);
			free(current);
		current = tmp;
	}
}
