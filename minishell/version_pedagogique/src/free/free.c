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
*/
void	free_tokens(t_token **list)
{
	t_token	*current;
	t_token	*tmp;

	current = *list;
	// current parcourt la liste depuis le premier token.
	while (current)
	{
		if (current->type == TK_WORD)
			free(current->value); /* libère la string malloc'd par ft_substr */
		// Les tokens operateurs utilisent des strings litterales,
		// donc on ne free que les values malloc des WORD.
		tmp = current->next;      /* sauvegarde next avant de free le token */
		// Apres free(current), current->next serait inaccessible.
		free(current);            /* libère le t_token lui-même */
		current = tmp;            /* passe au token suivant */
	}
	// Optionnellement, on pourrait faire *list = NULL pour eviter un pointeur mort.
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
*/
void	free_cmds(t_cmd **list)
{
	t_cmd			*tmp;
	t_cmd			*current;
	unsigned int	i;

	current = *list;
	// current parcourt toutes les commandes separees par des pipes.
	while (current)
	{
		if (current->args)
		{
			i = 0;
			while (current->args[i])
			{
				free(current->args[i]); /* libere chaque argument ex: "ls", "-la" */
				// Chaque argument vient du parser ou d'une nouvelle string
				// creee par l'expander.
				i++;
			}
			free(current->args); /* libère le tableau de pointeurs lui-même */
		}
		tmp = current->next;        /* sauvegarde next avant de free la cmd */
		// Meme principe que pour les tokens : on garde next avant free.
		if (current->redirs)
			free_redirs(current->redirs);
		free(current);              /* libère le t_cmd lui-même */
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
			// On sauvegarde next avant free(current).
			free(current->file);
			// file vient de ft_strdup() dans new_redir().
			if (current->heredoc_fd != -1)
				close(current->heredoc_fd);
			// Si un fd heredoc existe encore, on le ferme ici.
			// Cas normal :
			//   apply_one_input_redir() a deja ferme le fd et mis -1.
			//
			// Cas possible :
			//   une erreur arrive avant l'execution de la commande.
			//   Le fd est encore ouvert dans la structure.
			//   free_redirs() evite alors une fuite de file descriptor.
			free(current);
		// On libere le maillon lui-meme.
		current = tmp;
	}
}
