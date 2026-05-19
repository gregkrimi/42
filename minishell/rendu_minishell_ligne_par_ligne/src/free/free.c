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
**
** Exemple complet avec l'evolution des variables :
**   *list = WORD("echo") -> WORD("hi") -> NULL
**   current = *list
**
**   premier tour:
**     current pointe sur WORD("echo")
**     value est free car type == TK_WORD
**     tmp = current->next, donc WORD("hi")
**     current est free
**     current = tmp
**
**   deuxieme tour:
**     meme logique pour WORD("hi")
**
**   current devient NULL, la boucle s'arrete.
*/
/*
** LOGIQUE DE LA FONCTION free_tokens()
**
** Role: liberer la liste creee par lexer.
** Pourquoi: les tokens ne servent plus une fois la commande parsee.
** Seules les values des WORD sont free, car les operateurs utilisent des
** strings litterales.
** Exemple: apres lexer("echo hi"), on libere echo, hi et les maillons.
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
**
** Exemple complet avec l'evolution des variables :
**   *list = cmd1 -> cmd2 -> NULL
**   cmd1->args = ["echo", "hi", NULL]
**
**   current = cmd1:
**     i libere "echo", puis "hi"
**     free(current->args) libere le tableau
**     tmp = current->next, donc cmd2
**     free_redirs libere les redirections si elles existent
**     free(current) libere cmd1
**
**   current = tmp:
**     on recommence avec cmd2
**
**   current devient NULL, toutes les commandes sont liberees.
*/
/*
** LOGIQUE DE LA FONCTION free_cmds()
**
** Role: liberer la liste de commandes creee par parser.
** Elle libere chaque arg, le tableau args, les redirections, puis le maillon
** t_cmd.
** Pourquoi: chaque ligne executee alloue une structure qui doit disparaitre
** avant le prompt suivant.
** Exemple: echo hi | wc libere deux commandes.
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
**
** Exemple complet avec l'evolution des variables :
**   redirs = [R_OUT, "a"] -> [R_OUT, "b"] -> NULL
**   current = redirs
**
**   premier tour:
**     tmp = current->next, donc la redirection "b"
**     free(current->file) libere "a"
**     si heredoc_fd != -1, close ferme le fd
**     free(current) libere le maillon "a"
**     current = tmp
**
**   deuxieme tour:
**     meme logique pour "b"
*/
/*
** LOGIQUE DE LA FONCTION free_redirs()
**
** Role: liberer les redirections d une commande.
** Pourquoi: chaque redir contient un file malloc et parfois un heredoc_fd
** encore ouvert.
** Si heredoc_fd n a pas ete consomme, on le ferme pour eviter une fuite de
** fd.
** Exemple: > out libere file="out".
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
