#include "minishell.h"
/*
** apply_one_output_redir() applique une seule redirection de sortie.
**
** Elle gere :
**   - R_OUT    : > fichier
**   - R_APPEND : >> fichier
**
** Exemple :
**   echo hi > a > b
**
** La boucle fera :
**   1. ouvrir a avec O_TRUNC
**      stdout devient a
**   2. ouvrir b avec O_TRUNC
**      stdout devient b
**
** Resultat final :
**   a existe mais reste vide
**   b reçoit "hi"
*/
static int	apply_one_output_redir(t_redir *redir)
{
	int	fd;

	if (redir->type == R_OUT)
		fd = open(redir->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == R_APPEND)
		fd = open(redir->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	else
		return (0);
	if (fd == -1)
	{
		perror(redir->file);
		return (1);
	}
	if (dup2(fd, 1) == -1)
	{
		perror("minishell: dup2");
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

/*
** apply_redirections_child() applique toutes les redirections d'une commande
** dans l'ordre exact ou elles apparaissent dans la ligne.
**
** Maintenant, les redirections sont stockees dans cmd->redirs :
**   [R_OUT, "a"] -> [R_OUT, "b"] -> NULL
**
** Si une seule redirection echoue, on retourne 1.
**
** Important :
** Dans un pipeline, on branche d'abord les pipes avec dup2,
** puis on applique les redirections.
**
** Pourquoi ?
** Parce qu'une redirection explicite doit pouvoir remplacer le pipe.
** Parce qu'une redirection plus a droite doit aussi pouvoir remplacer
** une redirection plus a gauche.
**
** Exemple :
**   echo hi > a > b
**
** Le shell ouvre d'abord a, puis b.
** stdout finit donc sur b, mais a est quand meme cree/tronque.
**
** Pour les heredocs :
**   Cette fonction ne lit pas les lignes du heredoc.
**   Elle applique seulement le fd deja prepare.
**
** Exemple :
**   echo pipe | cat << EOF
**
** execute_pipe_child() branche d'abord stdin de cat sur le pipe de echo.
** Ensuite apply_redirections_child() voit << EOF et remplace stdin
** par redir->heredoc_fd.
**
** Donc la redirection explicite "<< EOF" gagne contre le pipe precedent,
** comme dans bash.
*/
int	apply_redirections_child(t_cmd *cmd)
{
	t_redir	*redir;

	redir = cmd->redirs;
	while (redir)
	{
		if (redir->ambiguous)
		{
			ft_putstr_fd("minishell: ambiguous redirect\n", 2);
			return (1);
		}
		if (redir->type == R_IN || redir->type == R_HEREDOC)
		{
			if (apply_one_input_redir(redir))
				return (1);
		}
		else if (redir->type == R_OUT || redir->type == R_APPEND)
		{
			if (apply_one_output_redir(redir))
				return (1);
		}
		redir = redir->next;
	}
	return (0);
}
