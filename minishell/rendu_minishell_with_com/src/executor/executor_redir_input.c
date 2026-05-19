#include "minishell.h"
/*
** apply_file_input_redir() branche un fichier ouvert sur stdin.
**
** Exemple complet avec l'evolution des variables :
**   redir->file = "infile"
**
**   fd = open(redir->file, O_RDONLY)
**     fd pointe sur infile
**
**   dup2(fd, 0)
**     stdin pointe maintenant sur infile
**
**   close(fd)
**     ferme le fd original, stdin garde la redirection
**
**   return (0)
*/
/*
** LOGIQUE DE LA FONCTION apply_file_input_redir()
**
** Role: appliquer une redirection < fichier.
** Elle ouvre le fichier en lecture puis le branche sur stdin avec dup2.
** Pourquoi: la commande lira depuis le fichier au lieu du clavier ou du pipe
** precedent.
** Exemple: cat < infile lit infile.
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
** Exemple complet avec l'evolution des variables :
**   redir->heredoc_fd = 5
**
**   fd = redir->heredoc_fd
**     fd vaut 5
**
**   dup2(fd, 0)
**     stdin pointe maintenant sur le contenu du heredoc
**
**   close(fd)
**     ferme le fd original
**
**   redir->heredoc_fd = -1
**     marque le fd comme consomme pour eviter de le refermer plus tard
*/
/*
** LOGIQUE DE LA FONCTION apply_heredoc_input_redir()
**
** Role: brancher stdin sur le contenu d un heredoc deja prepare.
** Pourquoi: le heredoc a ete lu avant; il est disponible via
** redir->heredoc_fd.
** Apres dup2, on ferme le fd original et on le marque comme consomme.
** Exemple: cat << EOF lit les lignes tapees jusqu a EOF.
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
** Exemple complet avec l'evolution des variables :
**   redir->type = R_IN
**     appelle apply_file_input_redir(redir)
**
**   redir->type = R_HEREDOC
**     appelle apply_heredoc_input_redir(redir)
**
**   autre type:
**     ne fait rien et retourne 0
*/
/*
** LOGIQUE DE LA FONCTION apply_one_input_redir()
**
** Role: choisir comment appliquer une redirection d entree.
** R_IN ouvre un fichier; R_HEREDOC utilise un fd deja prepare.
** Pourquoi: executor_redirections peut rester generique.
** Exemple: < file et << EOF remplacent tous les deux stdin, mais pas de la
** meme source.
*/
int	apply_one_input_redir(t_redir *redir)
{
	if (redir->type == R_IN)
		return (apply_file_input_redir(redir));
	if (redir->type == R_HEREDOC)
		return (apply_heredoc_input_redir(redir));
	return (0);
}
