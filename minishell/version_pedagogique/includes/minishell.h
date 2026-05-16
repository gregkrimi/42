#ifndef MINISHELL_H
#	define MINISHELL_H

#	define	_GNU_SOURCE
#	include <stdio.h>
#	include <stdlib.h>
#	include <unistd.h>
#	include <sys/wait.h>
#	include <string.h>
#	include <fcntl.h>
#	include <readline/readline.h>
#	include <readline/history.h>
#	include <signal.h>
#	include <limits.h>

#	include "libft.h"


extern int g_signal;
// Une seule variable globale autorisee par le sujet.
// Elle sert a retenir le dernier signal recu, surtout SIGINT avec Ctrl-C.

typedef enum e_quote
{
	Q_NONE,
	// Aucune quote ouverte.
	Q_SINGLE,
	// On est entre 'single quotes' : pas d'expansion de $VAR.
	Q_DOUBLE
	// On est entre "double quotes" : expansion de $VAR autorisee.
} t_quote;

/*
** Types de tokens — chaque morceau de la ligne a un type :
** TK_WORD     : un mot normal    ex: "ls", "-la", "fichier.txt"
** TK_PIPE     : le caractère |   ex: "ls | grep foo"
** TK_REDIR_IN : redirection <    ex: "cat < fichier.txt"
** TK_REDIR_OUT: redirection >    ex: "ls > fichier.txt"  (écrase)
** TK_HEREDOC  : redirection <<   ex: "cat << EOF"        (lit jusqu'au délimiteur)
** TK_APPEND   : redirection >>   ex: "echo hi >> fichier" (ajoute à la fin)
*/
typedef	enum	e_token_type
{
	TK_WORD,
	// Mot normal : commande, argument, fichier, delimiter heredoc.
	TK_PIPE,
	// Pipe '|', qui separe deux commandes.
	TK_REDIR_IN,
	// Redirection d'entree '<'.
	TK_REDIR_OUT,
	// Redirection de sortie '>'.
	TK_HEREDOC,
	// Heredoc '<<'.
	TK_APPEND,
	// Append '>>'.
}	t_token_type;

typedef enum e_redir_type
{
	R_IN,       // <
	R_OUT,      // >
	R_APPEND,   // >>
	R_HEREDOC   // <<
}	t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;       // Le type de redirection : <, >, >> ou <<
	char			*file;     // Le fichier ou le delimiter heredoc
	int				ambiguous; // 1 si $VAR donne une redirection vide/non valide
	int				heredoc_fd; // Pour << : fd de lecture prepare avant fork, sinon -1
	int				heredoc_expand; // 1 si heredoc expand $VAR, 0 si delimiter quote
	struct s_redir	*next;     // La redirection suivante
}	t_redir;

/* Un morceau de la ligne : son type (WORD, PIPE...) et sa valeur ("ls", "|") */
typedef	struct s_token
{
	t_token_type	type;
	// Le type dit au parser comment comprendre ce morceau.
	char			*value;
	// Le texte exact du token : "echo", ">", "file", etc.
	struct s_token	*next;
	// Token suivant dans la liste chainee.
}	t_token;

/* Une commande avec ses arguments et ses redirections */
typedef	struct s_cmd
{
	char			**args;		/* tableau d'arguments : ["ls", "-la", NULL] */
	t_redir			*redirs; 	// Liste de toutes les redirections, dans l'ordre
	struct s_cmd	*next;		/* commande suivante après un | */
}	t_cmd;

/* Structure principale : l'environnement et le code de retour de la derniere commande */
typedef	struct s_shell
{
	char	**env;
	// Copie modifiable de envp, utilisee par export/unset/env/execve.
	int		exit_code;
	// Valeur de $? : resultat de la derniere commande.
}	t_shell;


/* FONCTIONS — utils.c */
int		word_len(char *line, int i);   /* retourne la longueur du mot à partir de i (gère les quotes) */
char	**ft_copy_env(char **envp);
char	*safe_strjoin(char *s1, char *s2);

/* FONCTIONS — lexer.c */
t_token	*lexer(char *line);            /* découpe la ligne en liste de tokens */

/* FONCTIONS — parser.c */
t_cmd	*parser(t_token *tokens);      /* transforme la liste de tokens en liste de commandes */
void	add_redir(t_cmd *cmd, t_redir_type type, char *file);


/* FONCTIONS — executor.c */
char	*find_path(char *cmd, t_shell *shell); /* cherche le chemin complet d'une commande dans le PATH */
void    execute(t_cmd *cmd, t_shell *shell);
void    execute_pipes(t_cmd *cmds, t_shell *shell);
int		handle_heredoc(char *delimiter, t_shell *shell, int expand);
int		is_builtin(char *name);
void	execute_builtin(t_cmd *cmd, t_shell *shell);
int		apply_redirections_child(t_cmd *cmd);
int		save_std_fds(int *saved_stdin, int *saved_stdout);
void	restore_std_fds(int saved_stdin, int saved_stdout);
int		apply_redirections_builtin(t_cmd *cmd);
int		prepare_heredocs(t_cmd *cmds, t_shell *shell);


/* FONCTIONS — builtins */
void	ft_pwd(void);
void	ft_env(t_shell *shell);
void	ft_echo(t_cmd *cmd);
int		ft_cd(t_cmd *cmds, t_shell *shell);
void	ft_exit(t_cmd *cmd, t_shell *shell);
int		ft_export(t_shell *shell, char *var);
void	ft_export_print(t_shell *shell);
int		ft_unset(t_shell *shell, char *var);

/* FONCTIONS — expander */
char	*get_env_value(char *name, t_shell *shell);
char	*expand_arg(char *arg, t_shell *shell);
char	**expand(t_cmd *cmd, t_shell *shell);
void	expand_cmds(t_cmd *cmds, t_shell *shell);
int		has_unclosed_quotes(char *line);
void	expand_redirs(t_cmd *cmd, t_shell *shell);
char	*expand_heredoc_line(char *line, t_shell *shell);

/* FONCTIONS — signals */
void	setup_signals(void);
void	setup_parent_wait_signals(void);
void	setup_child_signals(void);
void	set_exit_from_status(t_shell *shell, int status);


/* FONCTIONS — free */
void	free_cmds(t_cmd **list);
void	free_tokens(t_token **list);
void	free_redirs(t_redir *redirs);

#endif
