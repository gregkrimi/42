#include "minishell.h"
/*
** apply_file_input_redir() branche un fichier ouvert sur stdin.
**
** Exemple :
**   cat < infile remplace stdin par le fd de infile.
*/
static int	apply_file_input_redir(t_redir *redir)
{
	int	fd;

	fd = open(redir->file, O_RDONLY);
	if (fd == -1)
	{
		perror(redir->file);
		return (1);
	}
	if (dup2(fd, 0) == -1)
	{
		perror("minishell: dup2");
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

/*
** apply_heredoc_input_redir() branche le fd heredoc deja prepare sur stdin.
**
** Exemple :
**   cat << EOF remplace stdin par le pipe contenant le heredoc.
*/
static int	apply_heredoc_input_redir(t_redir *redir)
{
	int	fd;

	fd = redir->heredoc_fd;
	if (fd == -1)
		return (1);
	if (dup2(fd, 0) == -1)
	{
		perror("minishell: dup2");
		close(fd);
		return (1);
	}
	close(fd);
	redir->heredoc_fd = -1;
	return (0);
}

/*
** apply_one_input_redir() applique une seule redirection d'entree.
**
** Exemple :
**   R_IN appelle apply_file_input_redir().
**   R_HEREDOC appelle apply_heredoc_input_redir().
*/
int	apply_one_input_redir(t_redir *redir)
{
	if (redir->type == R_IN)
		return (apply_file_input_redir(redir));
	if (redir->type == R_HEREDOC)
		return (apply_heredoc_input_redir(redir));
	return (0);
}
