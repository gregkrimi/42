/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**                       minishell_bonus.h — bonus header
** ============================================================================
**
** SELF-CONTAINED. Does NOT include "minishell.h". The bonus build uses
** only this header; the mandatory build uses only minishell.h. Each is
** independent so the two compile cleanly without symbol conflicts.
**
** WHAT'S DIFFERENT FROM MANDATORY
**
**   1. Token enum gets four new entries:
**        TOK_AND      `&&`
**        TOK_OR       `||`
**        TOK_LPAREN   `(`
**        TOK_RPAREN   `)`
**
**   2. New type t_node — an AST node representing the parsed tree. The
**      pipeline (t_cmd list) becomes a LEAF of this tree; inner nodes
**      are NODE_AND / NODE_OR binary operators.
**
**   3. parse() now produces t_node *out, not t_cmd *out. The pipeline
**      parser (parse_pipeline) is exposed and wrapped by
**      parse_pipeline_leaf into the NODE_PIPELINE leaves of the tree.
**
**   4. New executor entry point execute_node walks the tree, choosing
**      whether to short-circuit at each AND/OR node based on the left
**      child's exit status.
**
**   5. expand_pipeline is called lazily by execute_pipeline, per AST
**      leaf, at execution time (so `&&` / `||` see live state).
**
**   6. Wildcard support — protos for wildcard_match, has_unquoted_star,
**      and expand_wildcards_in_argv.
**
** DATA FLOW IN THE BONUS BUILD
**
**     raw line  ─lex→  TOKENS  ─parse→  t_node TREE  ─expand→  TREE
**                                                                ↓
**                                                            execute
**                                                                ↓
**                                                              $? value
**
** Each t_node leaf still holds a t_cmd pipeline; the existing
** executor functions (execute_pipeline, run_pipeline, etc.) operate
** on those pipelines unchanged.
** ============================================================================
*/

#ifndef MINISHELL_BONUS_H
# define MINISHELL_BONUS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <signal.h>
# include <errno.h>
# include <string.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/types.h>
# include <dirent.h>
# include <termios.h>
# include <readline/readline.h>
# include <readline/history.h>

# include "libft.h"
# include "ft_printf_bonus.h"

# define PROMPT "minishell$ "

/*
** SPLIT_MARK — internal byte (ASCII 0x1F) flagging the whitespace inside
** an unquoted $VAR expansion as a word-split point. process_slot splits
** on it; unmark_splits restores it to a space where splitting must not
** happen (heredoc bodies). 0x1F never occurs in normal shell input.
*/
# define SPLIT_MARK 31

/*
** ----------------------------------------------------------------------------
**  t_env_entry — environment variable entry (key/value pair).
**  Identical to mandatory: value == NULL means "exported but unset".
** ----------------------------------------------------------------------------
*/
typedef struct s_env_entry
{
	char	*key;
	char	*value;
}	t_env_entry;

/*
** ----------------------------------------------------------------------------
**  t_shell — whole-shell state, threaded everywhere.
**
**    env          The environment list.
**    last_status  $? of the last command.
**    should_exit  Set by `exit` to break the REPL.
**    line         The current readline() buffer (so a forked child can
**                 free it before exit).
**    tree         The current parsed AST (same reason: a child frees it
**                 via free_child before exit). Both are set per
**                 iteration and are NULL between commands.
**    cmds         Head of the pipeline currently executing (set by
**                 execute_pipeline). A forked external child uses it to
**                 close the OTHER stages' heredoc fds before execve.
**                 Borrowed pointer into `tree` — NOT freed separately.
** ----------------------------------------------------------------------------
*/
typedef struct s_shell
{
	t_list			*env;
	int				last_status;
	int				should_exit;
	char			*line;
	struct s_node	*tree;
	struct s_cmd	*cmds;
}	t_shell;

void	shell_loop(t_shell *shell);

extern volatile sig_atomic_t	g_signal;

void	signals_setup_interactive(void);
void	signals_set_waiting(void);
void	signals_set_heredoc(void);
void	term_disable_ctrl_echo(void);

t_list	*env_init(char **envp);
void	env_free(t_list **env);
char	*env_get(t_list *env, const char *key);
int		env_set(t_list **env, const char *key, const char *value);
int		env_unset(t_list **env, const char *key);
char	**env_to_array(t_list *env);

void	env_entry_del(void *content);
t_list	*env_entry_find(t_list *env, const char *key);

void	error_print(const char *cmd, const char *arg, const char *msg);

int		builtin_pwd(t_shell *shell, char **args);
int		builtin_env(t_shell *shell, char **args);
int		builtin_echo(t_shell *shell, char **args);
int		builtin_cd(t_shell *shell, char **args);
int		builtin_export(t_shell *shell, char **args);
int		builtin_unset(t_shell *shell, char **args);
int		builtin_exit(t_shell *shell, char **args);

int		is_valid_identifier(const char *s);
int		export_print_all(t_list *env);

/*
** ============================================================================
**                          LEXER (bonus token set)
** ============================================================================
**
**  Four extra token types beyond mandatory: TOK_AND, TOK_OR, TOK_LPAREN,
**  TOK_RPAREN. The lexer dispatches '&', '(', ')' as operator starters
**  in addition to the mandatory '|', '<', '>'. Two-char operators
**  (`&&`, `||`, `<<`, `>>`) are detected before their one-char cousins.
**
**  A lone '&' is a syntax error (we don't support backgrounding).
** ============================================================================
*/

typedef enum e_tok_type
{
	TOK_WORD,
	TOK_PIPE,
	TOK_REDIR_IN,
	TOK_REDIR_OUT,
	TOK_REDIR_APPEND,
	TOK_HEREDOC,
	TOK_AND,
	TOK_OR,
	TOK_LPAREN,
	TOK_RPAREN,
}	t_tok_type;

typedef struct s_token
{
	t_tok_type		type;
	char			*value;
	struct s_token	*next;
}	t_token;

int		lex(const char *input, t_token **out);
int		lex_operator(t_token **out, const char *input, int *i);
int		lex_word(t_token **out, const char *input, int *i);
int		token_append(t_token **head, t_tok_type type, char *value);
void	token_free_list(t_token *head);

/*
** ============================================================================
**                       PARSER — tree-producing
** ============================================================================
**
**  Grammar (bash-faithful layering — `|` binds tighter than `&&`/`||`,
**  and a parenthesised group is a PIPELINE STAGE, so `(a && b) | c` works):
**     expression := pipeline (op pipeline)*  where op ∈ {&&, ||}, left-assoc,
**                                                              EQUAL precedence
**     pipeline   := stage ('|' stage)*
**     stage      := command | '(' expression ')' [redirs]
**
**  Output of parse() is a t_node tree. Each NODE_PIPELINE leaf carries a
**  t_cmd list; NODE_AND / NODE_OR inner nodes carry left and right
**  children. A stage that is a subshell is a t_cmd whose `subshell` field
**  points at the inner expression tree (argv stays empty); the pipeline
**  executor forks that stage and runs execute_node on the subtree.
** ============================================================================
*/

typedef struct s_redir
{
	t_tok_type		type;
	char			*target;
	int				quoted;
	int				fd;
	int				ambiguous;
	struct s_redir	*next;
}	t_redir;

typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	struct s_node	*subshell;
	struct s_cmd	*next;
}	t_cmd;

typedef enum e_node_type
{
	NODE_PIPELINE,
	NODE_AND,
	NODE_OR,
}	t_node_type;

typedef struct s_node
{
	t_node_type		type;
	t_cmd			*pipeline;
	struct s_node	*left;
	struct s_node	*right;
}	t_node;

int		parse(t_token *tokens, t_node **out);
int		validate_tokens(t_token *tokens);
int		check_walk(t_token *tokens);
void	print_syntax_error(t_token *tok);
int		is_redir_type(t_tok_type t);
int		is_logical_op(t_tok_type t);
int		parse_one_command(t_token **cursor, t_cmd **out);
int		parse_pipeline(t_token **cursor, t_cmd **out);
int		parse_expression(t_token **cursor, t_node **out);
int		parse_subshell_stage(t_token **cursor, t_cmd **out);

t_node	*node_new_pipeline(t_cmd *pl);
t_node	*node_new_binop(t_node_type type, t_node *left, t_node *right);
void	node_free(t_node *node);

int		attach_redir(t_cmd *cmd, t_tok_type type, const char *target);
t_cmd	*cmd_new(int argv_size);
void	cmd_append(t_cmd **head, t_cmd *new);
void	cmd_free_list(t_cmd *head);

/*
** ============================================================================
**                       EXPANDER (with wildcards)
** ============================================================================
**
**  expand_pipeline is run by execute_pipeline on each AST leaf, at
**  execution time — same pipeline-level logic as mandatory.
**
**  After expand_vars + strip_quotes, wildcards are processed: any argv
**  slot whose ORIGINAL source contained an unquoted '*' gets glob-
**  expanded against opendir(".") entries. Hidden files (.foo) are
**  excluded unless the pattern itself begins with '.'.
** ============================================================================
*/

char	*expand_vars(const char *input, t_shell *shell);
char	*expand_dollar(const char *input, int *i, t_shell *shell, int mark);
char	*strip_quotes(const char *input);
int		expand_pipeline(t_shell *shell, t_cmd *cmds);

int		has_unquoted_star(const char *s);
int		wildcard_match(const char *pattern, const char *name);
char	**glob_cwd(const char *pattern);
int		expand_wildcards_in_argv(t_cmd *cmd, int *flags);
void	unmark_splits(char *s);
int		add_str(t_list **list, char *s);
int		transfer_matches(t_list **list, char **matches);
int		process_slot(t_list **list, const char *slot, int flagbits);
int		expand_argv_slot(char **slot, t_shell *shell);
int		expand_redir_target(t_redir *r, t_shell *shell);

/*
** ============================================================================
**                            EXECUTOR (tree-aware)
** ============================================================================
**
**  execute_node walks the tree and, at each AND/OR inner node, decides
**  whether to skip the right child based on the left child's status.
**
**    NODE_AND: run left; if left succeeded (status == 0), run right.
**              Final $? = right's status (if run) or left's (if skipped).
**    NODE_OR:  run left; if left failed (status != 0), run right.
**              Final $? = right's status (if run) or left's (if skipped).
**    LEAF:     delegate to execute_pipeline (the mandatory leaf executor).
** ============================================================================
*/

int		execute_pipeline(t_shell *shell, t_cmd *cmds);
int		execute_node(t_shell *shell, t_node *node);
void	free_child(t_shell *shell);
void	child_exit(t_shell *shell, int code);
void	close_all_heredoc_fds(t_cmd *cmds);
void	close_tree_heredoc_fds(t_node *node);
int		preprocess_heredocs(t_shell *shell, t_cmd *cmds);
char	*read_heredoc_line(void);
int		is_builtin(const char *name);
int		dispatch_builtin(t_shell *shell, char **args);
int		run_external(t_shell *shell, t_cmd *cmd);
int		extract_status(int wstatus);
int		run_pipeline(t_shell *shell, t_cmd *cmds);
int		run_subshell_stage(t_shell *shell, t_cmd *cmd);
char	*find_in_path(const char *cmd, t_list *env);
void	setup_child_signals(void);
void	exec_external_or_die(t_shell *shell, t_cmd *cmd);

typedef struct s_saved_fds
{
	int	stdin_fd;
	int	stdout_fd;
}	t_saved_fds;

int		apply_redirs(t_redir *redirs);
int		save_stdfds(t_saved_fds *saved);
void	restore_stdfds(t_saved_fds *saved);

#endif
