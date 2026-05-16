#include "minishell.h"
/*
** read_heredoc_prompt() lit une ligne heredoc sur stderr.
**
** Pourquoi changer rl_outstream ?
** readline ecrit son prompt sur rl_outstream. Pour un heredoc, bash affiche
** le prompt "> " meme si stdout est redirige. On utilise donc stderr.
**
** Exemple :
**   affiche "> " puis retourne la ligne tapee par l'utilisateur.
**
** Exemple complet avec l'evolution des variables :
**   old_out = rl_outstream
**     garde l'ancien flux de prompt readline
**
**   rl_outstream = stderr
**     le prompt "> " sera affiche sur stderr
**
**   line = readline("> ")
**     line contient la ligne tapee ou NULL si EOF
**
**   rl_outstream = old_out
**     restaure le flux normal de readline
**
**   return (line)
*/
static char	*read_heredoc_prompt(void)
{
	char	*line;
	FILE	*old_out;

	old_out = rl_outstream;
	rl_outstream = stderr;
	line = readline("> ");
	rl_outstream = old_out;
	if (!line)
		ft_putstr_fd("minishell: warning: here-document delimited by EOF\n",
			2);
	return (line);
}

/*
** write_heredoc_content() ecrit une ligne avec expansion eventuelle.
**
** Le parser a deja decide si le heredoc doit expanser ou non :
**   << EOF   -> expansion active
**   << 'EOF' -> expansion desactivee
**
** Exemple :
**   avec expand = 1, "hello $USER" est ecrit apres expansion.
**   avec expand = 0, "$USER" reste litteral.
**
** Exemple complet avec l'evolution des variables :
**   write_fd = cote ecriture du pipe
**   line = "hello $USER"
**   expand = 1
**
**   expanded = expand_heredoc_line(line, shell)
**     expanded = "hello krimi"
**
**   write(write_fd, expanded, ft_strlen(expanded))
**     ecrit "hello krimi" dans le pipe
**
**   free(expanded)
**   write(write_fd, "\n", 1)
**     ajoute le retour ligne du heredoc
**
**   avec expand = 0:
**     ecrit directement line sans expansion
*/
/*
** LOGIQUE DE LA FONCTION write_heredoc_content()
**
** Role: ecrire une ligne dans le pipe heredoc.
** Si expand vaut 1, la ligne passe par expand_heredoc_line.
** Pourquoi: << EOF expanse $USER, mais << 'EOF' ne l expanse pas.
** Exemple: hello $USER devient hello krimi si expand=1.
*/
static void	write_heredoc_content(int write_fd, char *line,
		t_shell *shell, int expand)
{
	char	*expanded;

	if (expand)
	{
		expanded = expand_heredoc_line(line, shell);
		if (!expanded)
		{
			free(line);
			close(write_fd);
			exit(1);
		}
		write(write_fd, expanded, ft_strlen(expanded));
		free(expanded);
	}
	else
		write(write_fd, line, ft_strlen(line));
	write(write_fd, "\n", 1);
}

/*
** write_heredoc_lines() lit le heredoc dans le child.
**
** Cette fonction tourne dans un processus enfant.
** A la fin, elle ferme le cote ecriture du pipe puis exit(0), car le parent
** ne doit reprendre qu'avec un fd lisible contenant le heredoc.
**
** Exemple :
**   lit jusqu'a une ligne egale a EOF pour cat << EOF.
**
** Exemple complet avec l'evolution des variables :
**   delimiter = "EOF"
**
**   premier tour:
**     line = read_heredoc_prompt()
**     si line = "hello", ce n'est pas le delimiter
**     write_heredoc_content ecrit "hello\n" dans write_fd
**     free(line)
**
**   dernier tour:
**     line = "EOF"
**     ft_strncmp detecte le delimiter
**     free(line), puis break
**
**   close(write_fd)
**   exit(0)
*/
/*
** LOGIQUE DE LA FONCTION write_heredoc_lines()
**
** Role: boucle de lecture du heredoc dans le child.
** Elle s arrete quand la ligne tapee est exactement le delimiter.
** Chaque ligne acceptee est ecrite dans le pipe avec un  .
** Exemple: pour << EOF, taper EOF termine le heredoc.
*/
void	write_heredoc_lines(int write_fd, char *delimiter,
		t_shell *shell, int expand)
{
	char	*line;

	while (1)
	{
		line = read_heredoc_prompt();
		if (!line)
			break ;
		if (ft_strncmp(line, delimiter, ft_strlen(delimiter) + 1) == 0)
		{
			free(line);
			break ;
		}
		write_heredoc_content(write_fd, line, shell, expand);
		free(line);
	}
	close(write_fd);
	exit(0);
}
