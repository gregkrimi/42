/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**                          minishell.h — central header
** ============================================================================
**
** Every .c file in minishell #includes this one file. It collects:
**
**   • System and library headers (libc, readline, libft, ft_printf).
**   • Project-wide #defines (only PROMPT for now).
**   • All types shared across modules: t_shell, t_env_entry, t_token,
**     t_redir, t_cmd, t_saved_fds, and the t_tok_type enum.
**   • The single permitted global: g_signal (volatile sig_atomic_t).
**   • Every non-static function prototype, grouped by subsystem.
**
** The data flow is one-directional, mirroring the order of declarations:
**
**     raw line (char *)
**        ↓ lex
**     t_token list
**        ↓ parse
**     t_cmd list (one t_cmd per "|"-separated segment)
**        ↓ expand
**     t_cmd list (with $VAR/$? substituted and quotes stripped)
**        ↓ execute
**     int (exit status -> shell->last_status -> $?)
**
** Each stage is its own subdirectory under srcs/. This header is the
** boundary that lets each stage compile without knowing the others'
** internals — they only see the types and protos declared here.
** ============================================================================
*/

#ifndef MINISHELL_H
# define MINISHELL_H

/*
** ----------------------------------------------------------------------------
**                              System headers
** ----------------------------------------------------------------------------
**
**   stdlib.h        — malloc/free, exit, getenv, NULL.
**   unistd.h        — fork, execve, dup/dup2, close, read/write, pipe,
**                     STDIN_FILENO / STDOUT_FILENO / STDERR_FILENO.
**   signal.h        — sigaction, sigemptyset, sig_atomic_t, signal numbers.
**   errno.h         — errno + EINTR for syscall-interrupt detection.
**   string.h        — strerror (used in error messages alongside errno).
**   fcntl.h         — open() and its O_* flags for redirections.
**   sys/wait.h      — waitpid + WIFEXITED / WIFSIGNALED / WEXITSTATUS /
**                     WTERMSIG for child-status decoding.
**   readline/readline.h, readline/history.h
**                   — readline() and add_history() for the interactive
**                     prompt plus the rl_* helpers our SIGINT handler
**                     needs (rl_on_new_line, rl_replace_line, rl_redisplay).
** ----------------------------------------------------------------------------
*/
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <signal.h>
# include <errno.h>
# include <string.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <termios.h>
# include <readline/readline.h>
# include <readline/history.h>

/*
** ----------------------------------------------------------------------------
**                            Project sub-libraries
** ----------------------------------------------------------------------------
**
**   libft.h            — our personal libc-clone (ft_strlen, ft_split,
**                        ft_calloc, t_list linked-list helpers...).
**   ft_printf_bonus.h  — the printf-clone we use for formatted output.
** ----------------------------------------------------------------------------
*/
# include "libft.h"
# include "ft_printf_bonus.h"

/*
** ----------------------------------------------------------------------------
**  PROMPT — what readline shows before each input line. The dollar suffix
**  matches bash convention so the shell "feels familiar"; the leading
**  "minishell" makes it obvious this isn't your real shell when testing.
** ----------------------------------------------------------------------------
*/
# define PROMPT "minishell$ "

/*
** SPLIT_MARK — internal byte (ASCII 0x1F "unit separator") used to flag
** the whitespace inside an unquoted $VAR expansion as a word-split point.
** rebuild_argv splits argv slots on it; unmark_splits restores it to a
** space in contexts that must not split (heredoc bodies, redir targets).
** 0x1F never appears in normal shell input, so it is a safe sentinel.
*/
# define SPLIT_MARK 31

/*
** ============================================================================
**                          Core data structures
** ============================================================================
*/

/*
** ----------------------------------------------------------------------------
**  t_env_entry — one environment variable (KEY=VALUE).
**
**  Stored as the `content` of a libft t_list node, so the env table itself
**  is a `t_list *`. Splitting key and value at allocation time avoids
**  re-parsing the "KEY=VALUE" string on every access. Both members are
**  heap-allocated independently; env_entry_del frees them.
**
**  An entry with value == NULL represents an EXPORTED-but-UNSET variable
**  (the bash `export FOO` form). env_to_array skips these; env_get
**  returns "" for them.
** ----------------------------------------------------------------------------
*/
typedef struct s_env_entry
{
	char	*key;
	char	*value;
}	t_env_entry;

/*
** ----------------------------------------------------------------------------
**  t_shell — the whole shell's mutable state, threaded through every layer.
**
**    env          Linked-list of t_env_entry. Replaces the `extern char
**                 **environ` we'd use in a one-shot program. A list lets
**                 us add/remove entries in O(N) without realloc.
**    last_status  Most recent command's exit status (0..255 or signal+128).
**                 Read by `$?` expansion and returned by main on shell exit.
**    should_exit  Flipped to 1 by builtin_exit; shell_loop's while-condition
**                 checks it so the loop terminates cleanly after the
**                 current iteration finishes.
**
**  We don't store argv/argc here because there's no need — main parses
**  them, builds the env, and never references them again.
** ----------------------------------------------------------------------------
*/
typedef struct s_shell
{
	t_list			*env;
	int				last_status;
	int				should_exit;
	char			*line;
	struct s_cmd	*cmds;
}	t_shell;

/*
** ----------------------------------------------------------------------------
**  shell_loop — the REPL. Defined in core/shell_loop.c. Called from main
**  after env init. Reads lines via readline() until Ctrl-D or `exit`.
** ----------------------------------------------------------------------------
*/
void	shell_loop(t_shell *shell);

/*
** ============================================================================
**                                Signals
** ============================================================================
**
**  The 42 subject permits exactly ONE global variable for signal handling:
**  a `volatile sig_atomic_t` flag the handler writes and the main loop
**  reads. We use `g_signal`: zero when no signal pending, otherwise the
**  signal number (SIGINT typically).
**
**  THREE signal "modes" the parent shell cycles through:
**
**    interactive  — installed during readline at the prompt. SIGINT prints
**                   a newline and redraws an empty prompt. SIGQUIT (Ctrl-\)
**                   is ignored. Set up by signals_setup_interactive.
**
**    waiting      — installed while the parent is waitpid'ing on an
**                   external child or pipeline. Both signals go to
**                   SIG_IGN so the parent doesn't react; the child has
**                   reset to SIG_DFL and handles the signal itself.
**                   Set up by signals_set_waiting.
**
**    heredoc      — installed during the readline loop that collects a
**                   heredoc body. SIGINT closes stdin (which makes readline
**                   return NULL) and sets g_signal so the loop can detect
**                   the cancellation. Set up by signals_set_heredoc.
**
**  The cycle: shell_loop reinstalls `interactive` at the top of each
**  iteration so we never need to restore-after-use in deeper layers.
** ============================================================================
*/
extern volatile sig_atomic_t	g_signal;

void	signals_setup_interactive(void);
void	signals_set_waiting(void);
void	signals_set_heredoc(void);
void	term_disable_ctrl_echo(void);

/*
** ============================================================================
**                              Environment
** ============================================================================
**
**  env_init      — convert envp[] (the third argv of main) into our t_list.
**  env_free      — free the entire list and every entry's strings.
**  env_get       — look up a value by key. Returns "" if exported-but-unset,
**                  NULL if the variable doesn't exist at all.
**  env_set       — insert-or-update. Allocates copies of key and value.
**  env_unset     — remove an entry by key. No-op if not found.
**  env_to_array  — produce a fresh NULL-terminated char ** in the
**                  conventional "KEY=VALUE" envp[] format. Allocates new
**                  memory; caller frees with ft_free_split.
**
**  env_entry_del / env_entry_find are internal helpers exposed only
**  because env_unset/env_init need them across files.
** ============================================================================
*/
t_list	*env_init(char **envp);
void	env_free(t_list **env);
char	*env_get(t_list *env, const char *key);
int		env_set(t_list **env, const char *key, const char *value);
int		env_unset(t_list **env, const char *key);
char	**env_to_array(t_list *env);

void	env_entry_del(void *content);
t_list	*env_entry_find(t_list *env, const char *key);

/*
** ============================================================================
**                              Error printing
** ============================================================================
**
**  error_print — the project's ONE error-message formatter. Produces:
**
**      minishell: <cmd>[: <arg>]: <msg>\n   (sent to stderr)
**
**  Examples:
**    error_print("cd", "/no", "No such file or directory")
**      -> minishell: cd: /no: No such file or directory
**    error_print("syntax error", NULL, "unexpected token")
**      -> minishell: syntax error: unexpected token
**
**  Centralizing here means every error message has the same shape,
**  matching bash's output format closely enough to satisfy graders.
** ============================================================================
*/
void	error_print(const char *cmd, const char *arg, const char *msg);

/*
** ============================================================================
**                                Builtins
** ============================================================================
**
**  Every builtin has the SAME signature: takes the shell state and a
**  NULL-terminated argv (where argv[0] is the builtin's own name).
**  Returns 0 on success, non-zero on error — that return is what becomes
**  $? for that command.
**
**  Why the uniform signature: it lets dispatch_builtin be a clean function
**  pointer call without per-builtin special cases.
**
**  is_valid_identifier  — true if `s` matches [A-Za-z_][A-Za-z_0-9]*.
**                          Used by both export and unset to reject
**                          things like `export 1foo` or `unset bar=`.
**  export_print_all     — when `export` is called with no arguments,
**                          print every entry in `declare -x KEY="value"`
**                          format, sorted alphabetically.
** ============================================================================
*/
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
**                                 Lexer
** ============================================================================
**
**  Token types we emit. Two-char operators (<<, >>) must be detected
**  BEFORE their single-char cousins (<, >) in lexer_operators.c, or
**  `<<file` would mis-lex as REDIR_IN twice.
**
**    TOK_WORD          a literal word (possibly containing quotes).
**                      The expander pass strips the quotes later.
**    TOK_PIPE          `|`
**    TOK_REDIR_IN      `<`
**    TOK_REDIR_OUT     `>`
**    TOK_REDIR_APPEND  `>>`
**    TOK_HEREDOC       `<<`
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
}	t_tok_type;

/*
** ----------------------------------------------------------------------------
**  t_token — one node of the lexer's output list.
**
**    type    Which kind (see t_tok_type above).
**    value   For WORDs, the heap-allocated string (with quotes intact;
**            the expander handles them). For operators, always NULL.
**    next    Singly-linked list; token_free_list walks it.
** ----------------------------------------------------------------------------
*/
typedef struct s_token
{
	t_tok_type		type;
	char			*value;
	struct s_token	*next;
}	t_token;

/*
** ----------------------------------------------------------------------------
**  Lexer entry points and helpers.
**
**    lex              Top-level: takes the raw user input and produces a
**                     t_token list. Returns 0 on success, 1 on lex error
**                     (e.g. unclosed quote — caller maps to $?=2).
**    lex_operator     Called by lex when input[i] is one of |, <, >.
**                     Identifies the operator (incl. two-char forms) and
**                     appends a token.
**    lex_word         Called by lex when the current char isn't whitespace
**                     or an operator. Walks the input quote-aware and
**                     appends one TOK_WORD token with the raw text.
**    token_append     Allocate and chain a new t_token at the end.
**    token_free_list  Free the whole list, including value strings.
** ----------------------------------------------------------------------------
*/
int		lex(const char *input, t_token **out);
int		lex_operator(t_token **out, const char *input, int *i);
int		lex_word(t_token **out, const char *input, int *i);
int		token_append(t_token **head, t_tok_type type, char *value);
void	token_free_list(t_token *head);

/*
** ============================================================================
**                                Parser
** ============================================================================
**
**  The parser walks the lexer's token list and produces a list of t_cmd,
**  one per pipeline segment. Each segment is everything between two
**  TOK_PIPE tokens (or start-of-input/end-of-input).
**
**  Two-pass design per segment:
**    1. count words to size argv exactly (no realloc allowed by subject).
**    2. fill argv and attach a t_redir list for each I/O operator.
**
**  Validation runs FIRST (validate_tokens) so the parser proper can
**  assume well-formed input — no nullable pointers to dereference, no
**  missing redir targets, no orphan operators.
** ============================================================================
*/

/*
** ----------------------------------------------------------------------------
**  t_redir — one I/O redirection on a single command.
**
**    type     Reuses t_tok_type (TOK_REDIR_IN, _OUT, _APPEND, TOK_HEREDOC)
**             so we don't carry two parallel enums.
**    target   Filename for file redirs, delimiter string for heredoc.
**    quoted   For heredoc only: was the delimiter quoted in the source?
**             1 means body lines are literal (no $-expansion). 0 means
**             body lines expand. The expander sets this flag.
**    fd       For heredoc only: the read-end of the pipe holding the
**             collected body. Initialised to -1; populated by
**             preprocess_heredocs; set back to -1 once apply_redirs has
**             dup2'd it onto stdin. redir_free_list closes any leftover
**             fd >= 0 on cleanup.
**    next     Singly-linked list of redirs in the order they appeared
**             (so `> a > b` applies b last — matches bash's last-wins).
** ----------------------------------------------------------------------------
*/
typedef struct s_redir
{
	t_tok_type		type;
	char			*target;
	int				quoted;
	int				fd;
	struct s_redir	*next;
}	t_redir;

/*
** ----------------------------------------------------------------------------
**  t_cmd — one pipeline segment (one process to run, modulo builtins).
**
**    argv    NULL-terminated array of strings (argv[0] is the cmd name).
**            Sized exactly during parse — no slack, no realloc needed.
**            argv itself can be NULL when the segment had only redirs
**            (e.g. `> out.txt`); the executor handles that case.
**    redirs  Linked list of t_redir applied in order before exec.
**    next    Next stage in the pipeline (the right side of `|`).
** ----------------------------------------------------------------------------
*/
typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	struct s_cmd	*next;
}	t_cmd;

/*
** ----------------------------------------------------------------------------
**  Parser entry points and helpers.
**
**    parse              Top-level. Validates, then walks tokens building
**                       a t_cmd list. Returns 0 on success, 1 on syntax
**                       error (caller sets $?=2), -1 on alloc failure.
**    validate_tokens    Pre-pass that catches malformed token sequences
**                       (pipe at start/end, redir without target, etc.).
**                       Prints a bash-style error to stderr on failure.
**    parse_one_command  Builds one t_cmd from the cursor up to the next
**                       TOK_PIPE or end. Advances *cursor past the cmd.
**    attach_redir       Allocate and append a t_redir onto cmd->redirs.
**    cmd_new            Allocate a t_cmd with argv pre-sized to argv_size+1
**                       (extra slot for the NULL terminator).
**    cmd_append         Append a t_cmd to the tail of the pipeline list.
**    cmd_free_list      Free the whole list — argv strings, redirs, the
**                       cmds themselves, AND any open heredoc fds.
** ----------------------------------------------------------------------------
*/
int		parse(t_token *tokens, t_cmd **out);
int		validate_tokens(t_token *tokens);
int		parse_one_command(t_token **cursor, t_cmd **out);
int		attach_redir(t_cmd *cmd, t_tok_type type, const char *target);
t_cmd	*cmd_new(int argv_size);
void	cmd_append(t_cmd **head, t_cmd *new);
void	cmd_free_list(t_cmd *head);

/*
** ============================================================================
**                               Expander
** ============================================================================
**
**  After parsing, every argv slot and every redir target still contains
**  the raw text including quote characters and $-references. The expander
**  pass rewrites them in place:
**
**    1. Substitute $VAR (env_get) and $? (last_status). Single-quoted
**       regions are NOT expanded; double-quoted regions ARE.
**    2. Strip the outer quote characters once expansion is done.
**
**  Heredoc delimiters get only step 2 (no expansion in the delimiter
**  itself); body lines get step 1 conditionally on r->quoted.
**
**    expand_vars      Step 1. Returns a newly-allocated expanded string.
**    expand_dollar    Helper used inside expand_vars when '$' is hit.
**                     Appends the variable's value (or $? as string) to
**                     `output`, advances *i past the variable name.
**    strip_quotes     Step 2. Removes ' and " characters from a string
**                     while leaving their contents intact.
**    expand_pipeline  Walk a t_cmd list, expanding every argv slot and
**                     every redir target. Drops empty-after-expansion
**                     argv entries (matches bash word-splitting rule for
**                     unquoted empty expansions).
** ============================================================================
*/
char	*expand_vars(const char *input, t_shell *shell);
char	*expand_dollar(const char *input, int *i, t_shell *shell, int mark);
char	*strip_quotes(const char *input);
int		expand_pipeline(t_shell *shell, t_cmd *cmds);
int		*mark_quoteless(char **argv);
void	unmark_splits(char *s);
int		count_pieces(const char *s, int quoteless);
int		rebuild_argv(t_cmd *cmd, int *flags);

/*
** ============================================================================
**                               Executor
** ============================================================================
**
**  Top-level dispatch is execute_pipeline. It branches on:
**
**    1. Pipeline has only ONE command:
**       - Just redirs and no argv      -> run_empty_cmd_redirs (file-touch)
**       - Builtin                       -> run_builtin_with_redirs (parent)
**       - External                      -> run_external (fork + execve)
**
**    2. Pipeline has MULTIPLE commands  -> run_pipeline (fork each, pipe,
**                                          waitpid all, $? = last cmd).
**
**  Heredocs are collected upfront by preprocess_heredocs BEFORE any of
**  the above runs — their body fds get stashed on the t_redir nodes.
**
**  Signal modes for the wait:
**    Single external / pipeline: parent uses signals_set_waiting (SIG_IGN
**    on SIGINT/SIGQUIT). After waitpid returns, extract_status decodes
**    wstatus into bash's $? convention AND prints a newline if the child
**    was killed by SIGINT (so the next prompt sits on its own line).
**
**    setup_child_signals     Reset SIGINT/SIGQUIT to SIG_DFL in the child
**                            right after fork — so Ctrl-C kills the child
**                            normally and Ctrl-\ works as expected.
**    exec_external_or_die    Path-lookup + envp build + execve. Doesn't
**                            return; on any failure prints to stderr and
**                            exits with 127 (not found) or 126 (exec
**                            failed). Reused by both single and pipeline
**                            child code paths.
**    extract_status          wstatus -> $? value, with the SIGINT-newline
**                            side effect.
**    find_in_path            Search $PATH for an executable. Returns the
**                            full path (caller frees) or NULL.
** ============================================================================
*/
int		execute_pipeline(t_shell *shell, t_cmd *cmds);
int		preprocess_heredocs(t_shell *shell, t_cmd *cmds);
char	*read_heredoc_line(void);
int		is_builtin(const char *name);
int		dispatch_builtin(t_shell *shell, char **args);
void	free_child(t_shell *shell);
void	child_exit(t_shell *shell, int code);
void	close_all_heredoc_fds(t_cmd *cmds);
int		run_external(t_shell *shell, t_cmd *cmd);
int		extract_status(int wstatus);
int		run_pipeline(t_shell *shell, t_cmd *cmds);
char	*find_in_path(const char *cmd, t_list *env);
void	setup_child_signals(void);
void	exec_external_or_die(t_shell *shell, t_cmd *cmd);

/*
** ============================================================================
**                          Redirection plumbing
** ============================================================================
**
**  t_saved_fds — temporary backup of stdin/stdout used when an in-PARENT
**  builtin has redirs. Without this, `pwd > file` would leave the
**  shell's own stdout pointing at `file` forever.
**
**    save_stdfds     dup() stdin and stdout into the saved slots before
**                    apply_redirs. Returns 0 on success.
**    restore_stdfds  dup2() them back, close the saved fds. Called after
**                    the builtin returns.
**    apply_redirs    Walk a t_redir list, open each file or use the
**                    pre-prepared heredoc fd, dup2 onto the appropriate
**                    standard fd. Used in both the parent (around
**                    builtins) and the child (after fork for externals).
** ============================================================================
*/
typedef struct s_saved_fds
{
	int	stdin_fd;
	int	stdout_fd;
}	t_saved_fds;

int		apply_redirs(t_redir *redirs);
int		save_stdfds(t_saved_fds *saved);
void	restore_stdfds(t_saved_fds *saved);

#endif
