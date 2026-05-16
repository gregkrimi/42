#include "minishell.h"

/*
** apply_one_input_redir() applique une seule redirection d'entree.
**
** Elle gere seulement :
**   - R_IN      : < fichier
**   - R_HEREDOC : << delimiter
**
** Pourquoi "une seule" ?
** Parce que maintenant les redirections sont dans une liste.
** apply_redirections_child() parcourra la liste et appellera cette fonction
** pour chaque redirection d'entree.
**
** Exemple :
**   cat < a < b
**
** La boucle fera :
**   1. apply_one_input_redir([R_IN, "a"])
**      stdin devient a
**   2. apply_one_input_redir([R_IN, "b"])
**      stdin devient b
**
** Resultat final :
**   cat lit depuis b, mais a a quand meme ete ouvert avant.
**
** Cas heredoc :
**   R_HEREDOC ne doit plus appeler handle_heredoc() ici.
**
** Pourquoi ?
**   Les heredocs ont deja ete lus par prepare_heredocs(), avant les forks
**   et avant les dup2() des pipes.
**
** Ici, on utilise seulement redir->heredoc_fd :
**   - prepare_heredocs() remplit redir->heredoc_fd
**   - apply_one_input_redir() branche ce fd sur stdin
**   - puis on ferme le fd, car stdin pointe deja dessus apres dup2()
*/
int	apply_one_input_redir(t_redir *redir)
{
	int	fd;

	if (redir->type == R_IN)
	{
		fd = open(redir->file, O_RDONLY);
		// Pour "< fichier", on ouvre le fichier en lecture seule.
		if (fd == -1)
		{
			perror(redir->file);
			return (1);
		}
		// Si le fichier n'existe pas ou permission denied, la commande ne doit pas s'executer.
		if (dup2(fd, 0) == -1)
		{
			perror("minishell: dup2");
			close(fd);
			return (1);
		}
		// stdin devient ce fichier.
		close(fd);
		// Apres dup2, fd 0 pointe deja vers le fichier.
	}
	else if (redir->type == R_HEREDOC)
	{
		fd = redir->heredoc_fd;
		// Ici, on ne lit plus le heredoc.
		// On recupere seulement le fd prepare avant l'execution.
		if (fd == -1)
			return (1);
		// -1 veut dire : le heredoc n'a pas ete prepare, donc erreur.
		if (dup2(fd, 0) == -1)
		{
			perror("minishell: dup2");
			close(fd);
			return (1);
		}
		// stdin devient le contenu du heredoc.
		close(fd);
		// Apres dup2(fd, 0), fd 0 pointe deja vers le heredoc.
		// On peut donc fermer l'ancien fd.
		redir->heredoc_fd = -1;
		// On marque le fd comme consomme.
		// Comme ca free_redirs() ne tentera pas de le fermer une deuxieme fois.
	}
	return (0);
}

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
int	apply_one_output_redir(t_redir *redir)
{
	int	fd;

	if (redir->type == R_OUT)
	{
		fd = open(redir->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		// > : cree le fichier si besoin et l'ecrase s'il existe.
	}
	else if (redir->type == R_APPEND)
	{
		fd = open(redir->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		// >> : cree le fichier si besoin et ecrit a la fin.
	}
	else
		return (0);
	// Si ce n'est pas une redirection de sortie, cette fonction ne fait rien.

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
	// stdout devient ce fichier.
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
	// On commence a la premiere redirection de la commande.
	while (redir)
	{
		if (redir->ambiguous)
		{
			ft_putstr_fd("minishell: ambiguous redirect\n", 2);
			// Exemple : echo hi > $EMPTY
			// La cible devient vide apres expansion, donc on refuse.
			return (1);
			// Une erreur de redirection empeche la commande de se lancer.
		}
		if (redir->type == R_IN || redir->type == R_HEREDOC)
		{
			if (apply_one_input_redir(redir))
				return (1);
		}
		// Si c'est une redirection d'entree, on modifie stdin.

		else if (redir->type == R_OUT || redir->type == R_APPEND)
		{
			if (apply_one_output_redir(redir))
				return (1);
		}
		// Si c'est une redirection de sortie, on modifie stdout.

		redir = redir->next;
		// On passe a la redirection suivante, dans l'ordre exact de la ligne.
	}
	return (0);
}

/*
** save_std_fds() sauvegarde stdin et stdout avant d'appliquer des
** redirections dans le parent.
**
** Pourquoi ?
** Les builtins simples tournent dans le processus parent du shell.
** Les commandes vides comme "> out" aussi.
** Donc si on fait dup2() directement sur stdin/stdout,
** on modifie le shell lui-meme.
**
** Exemple :
**   echo hi > file
**   > file
**
** Sans sauvegarde :
**   stdout reste branche sur file apres echo.
**   Le prompt suivant s'ecrirait dans file.
**
** On sauvegarde donc :
**   stdin  avec dup(0)
**   stdout avec dup(1)
*/
int	save_std_fds(int *saved_stdin, int *saved_stdout)
{
	*saved_stdin = dup(0);
	// dup(0) cree une copie du stdin actuel.
	// Si stdin est le terminal, saved_stdin pointe aussi vers le terminal.
	if (*saved_stdin == -1)
		return (perror("minishell: dup"), 1);
	*saved_stdout = dup(1);
	// dup(1) cree une copie du stdout actuel.
	// On pourra le restaurer apres le builtin.
	if (*saved_stdout == -1)
	{
		close(*saved_stdin);
		// Si la deuxieme sauvegarde echoue, on ferme la premiere.
		// Sinon saved_stdin resterait ouvert pour rien.
		return (perror("minishell: dup"), 1);
	}
	return (0);
	// 0 signifie que les deux sauvegardes ont reussi.
}
/*
** restore_std_fds() restaure stdin et stdout apres un builtin.
**
** On remet :
**   fd 0 -> saved_stdin
**   fd 1 -> saved_stdout
**
** Puis on ferme les copies sauvegardees.
*/
void	restore_std_fds(int saved_stdin, int saved_stdout)
{
	if (saved_stdin != -1)
	{
		dup2(saved_stdin, 0);
		// fd 0 redevient ce qu'il etait avant le builtin.
		close(saved_stdin);
		// La copie n'est plus utile apres dup2.
	}
	if (saved_stdout != -1)
	{
		dup2(saved_stdout, 1);
		// fd 1 redevient ce qu'il etait avant le builtin.
		close(saved_stdout);
		// La copie n'est plus utile apres dup2.
	}
}
/*
** apply_redirections_builtin() applique les redirections dans le parent.
**
** On l'utilise pour :
**   - un builtin simple : echo hi > file
**   - une commande vide : > file
**
** Contrairement aux commandes externes, on ne fait pas exit(1).
** On retourne 1 au caller pour qu'il mette shell->exit_code = 1
** et qu'il n'execute pas la suite.
**
** Cette fonction peut reutiliser la logique child :
**   apply_redirections_child()
**
** Pourquoi c'est acceptable ?
** apply_redirections_child() fait open + dup2 + close.
** Elle ne fait pas exit elle-meme, elle retourne 1 en cas d'erreur.
**
** Donc elle marche aussi pour le parent, a condition d'avoir sauvegarde
** stdin/stdout avant, puis de restaurer apres.
*/
int	apply_redirections_builtin(t_cmd *cmd)
{
	if (apply_redirections_child(cmd))
		return (1);
	// Si une redirection echoue, on le signale a execute().
	// execute() restaurera les fd sauvegardes et mettra $? a 1.
	return (0);
	// 0 signifie : les redirections sont appliquees, le builtin peut tourner.
}
