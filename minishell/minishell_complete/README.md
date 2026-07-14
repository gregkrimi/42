*This project has been created as part of the 42 curriculum by nlouis-a.*

# minishell

A tiny Bash-like shell, written in C. It reads command lines from a prompt,
interprets quoting and variable expansion, runs builtins and external
programs, plumbs pipes and redirections between them, and reports exit
status the way Bash does.

---

## Table of Contents

- [minishell](#minishell)
	- [Table of Contents](#table-of-contents)
	- [Description](#description)
	- [Word splitting](#word-splitting)
	- [Bonus part](#bonus-part)
	- [Instructions](#instructions)
		- [Requirements](#requirements)
		- [Build](#build)
		- [Run](#run)
	- [High-Level Architecture](#high-level-architecture)
	- [The Four-Stage Pipeline](#the-four-stage-pipeline)
		- [Stage 1 — Lexer](#stage-1--lexer)
		- [Stage 2 — Parser](#stage-2--parser)
		- [Stage 3 — Expander](#stage-3--expander)
		- [Stage 4 — Executor](#stage-4--executor)
	- [Cross-cutting Subsystems](#cross-cutting-subsystems)
		- [Environment table](#environment-table)
		- [Signal handling](#signal-handling)
		- [Heredoc collection](#heredoc-collection)
		- [Builtins](#builtins)
		- [Redirection plumbing](#redirection-plumbing)
	- [Key Data Structures](#key-data-structures)
	- [File Roadmap](#file-roadmap)
	- [Memory \& Ownership Rules](#memory--ownership-rules)
	- [The Process Model](#the-process-model)
	- [Bonus Architecture](#bonus-architecture)
		- [What changes between mandatory and bonus](#what-changes-between-mandatory-and-bonus)
		- [The bonus parser grammar](#the-bonus-parser-grammar)
		- [Wildcards](#wildcards)
		- [Bonus file layout](#bonus-file-layout)
	- [Testing Guide](#testing-guide)
		- [A. Builtins — basic](#a-builtins--basic)
		- [B. Exit and last\_status](#b-exit-and-last_status)
		- [C. Quotes and expansion](#c-quotes-and-expansion)
		- [D. Pipes](#d-pipes)
		- [E. Redirections](#e-redirections)
		- [F. Heredocs](#f-heredocs)
		- [G. Variable expansion edge cases](#g-variable-expansion-edge-cases)
		- [H. Signal behaviour](#h-signal-behaviour)
		- [I. PATH lookup](#i-path-lookup)
		- [J. Syntax errors](#j-syntax-errors)
		- [K. Memory checks (with valgrind)](#k-memory-checks-with-valgrind)
		- [L. Comparison-with-bash drill](#l-comparison-with-bash-drill)
		- [M. Bonus tests — \&\& / || / parentheses](#m-bonus-tests------parentheses)
		- [N. Bonus tests — wildcards](#n-bonus-tests--wildcards)
		- [O. Bonus + complex combinations](#o-bonus--complex-combinations)
	- [Resources](#resources)
		- [Documentation](#documentation)
		- [Articles \& tutorials](#articles--tutorials)
		- [Use of AI](#use-of-ai)

---

## Description

Minishell is the third-year project of the 42 cursus dedicated to learning
how a Unix shell actually works. Building it forces you to confront, in one
sitting, almost every Unix-process concept: forking, exec, file
descriptors, pipes, signals, environment, redirections, and the rules
shells use to glue these primitives into something usable.

The shell supports:

- A persistent prompt with line editing and history (via GNU readline).
- Seven builtins: `pwd`, `env`, `echo` (with `-n`), `cd`, `export`,
  `unset`, `exit`.
- External commands found via `$PATH` or invoked by absolute/relative
  path.
- Redirections: `<`, `>`, `<<` (heredoc), `>>` (append).
- Pipelines of arbitrary length: `cmd1 | cmd2 | cmd3`.
- Variable expansion: `$VAR` and `$?`, with the correct interaction with
  single (`'`) and double (`"`) quotes.
- Bash-faithful signal behaviour: `Ctrl-C` displays a fresh prompt,
  `Ctrl-D` exits, `Ctrl-\` is ignored.
- Bash-faithful exit-status semantics, including `128 + signal` codes for
  signal-killed children.

What it intentionally does NOT support (the subject does not require it):

- Backslash (`\`) escapes.
- Semicolons (`;`) to chain commands.
- Tilde (`~`) home-directory expansion (Bash does it; we don't).
- Brace expansion, command substitution, arithmetic expansion.
- Job control, background processes (`&`).

## Word splitting

Both builds perform **word splitting**: an UNQUOTED `$VAR` whose value
contains whitespace expands into several arguments, exactly as Bash
does.

```
X="a b c"
echo $X        →  three arguments: a, b, c
echo "$X"      →  one argument:    "a b c"
```

Implementation: `expand_dollar` marks the whitespace of an unquoted
expansion with an internal sentinel byte (`SPLIT_MARK`, 0x1F); after
expansion `rebuild_argv` (mandatory) / `process_slot` (bonus) splits
each argv slot on that byte. Runs of whitespace collapse and
leading/trailing whitespace produces no empty field — Bash's
IFS-whitespace behaviour. An unquoted `$VAR` that expands to nothing
disappears; a quoted empty word (`""`, `"$UNSET"`) survives. Heredoc
bodies and redirection targets run `unmark_splits` so the sentinel
never reaches a file or a here-document's content.

## Bonus part

The bonus build (`make bonus`, see below) adds two extra features
required by the subject's bonus section, on top of everything above:

- **Logical operators `&&` and `||`** with **equal precedence**,
  left-associative — matching bash:
  - `a && b` runs `b` only if `a` succeeded ($? == 0).
  - `a || b` runs `b` only if `a` failed ($? != 0).
  - `a && b || c` parses as `(a && b) || c`.
- **Parentheses `( ... )`** for grouping a sub-expression with higher
  priority — `(a && b) || c` differs from `a && (b || c)`.
- **Wildcards `*`**, expanded against the current working directory,
  both in command arguments AND in redirection targets. Hidden files
  (starting with `.`) are NOT matched by `*` (must use an explicit
  leading `.` in the pattern). Quoted `*` is literal. A no-match
  pattern is left literal (bash default). A redirection target that
  expands to more than one filename (e.g. `> *.c` with several `.c`
  files, or `> $VAR` where `$VAR` word-splits) is an **ambiguous
  redirect**: the command fails with exit status 1, as in bash.

---

## Instructions

### Requirements

- A C compiler (`cc` or `gcc`).
- GNU `make`.
- GNU `readline` development headers:
  - Debian/Ubuntu: `sudo apt install libreadline-dev`
  - macOS: `brew install readline` (may also need
    `export LDFLAGS="-L$(brew --prefix readline)/lib"` and
    `export CPPFLAGS="-I$(brew --prefix readline)/include"` so the build
    can find them).
- The two sub-libraries `libft/` and `ft_printf/` are expected to be
  present at the project root, each with its own working `Makefile`
  that builds `libft.a` / `ft_printf.a`.

### Build

```sh
make            # build minishell mandatory (no && || () or wildcards)
make bonus      # build minishell with bonus features (overwrites the same binary)
make clean      # remove object files
make fclean     # remove objects AND the minishell binary AND sub-lib archives
make re         # fclean + all
make norm       # run norminette over every source file (mandatory + bonus)
```

After `make bonus`, the `minishell` binary IS the bonus version — same
name as the subject specifies. To switch back to mandatory, run
`make fclean && make`.

### Run

```sh
./minishell
```

This drops you into the interactive prompt:

```
minishell$ _
```

Type commands as you would in Bash. Press `Ctrl-D` at an empty prompt
or type `exit` to leave.

---

## High-Level Architecture

A shell, abstractly, is a `while` loop that reads one line at a time and
turns it into process activity. Our implementation breaks each
iteration into **four sequential stages**, with **shared infrastructure**
(env, signals, redirections) used by several stages:

```mermaid
flowchart LR
    REPL["shell_loop (REPL)"] -->|raw line char*| LEX["LEX<br/>→ t_token list"]
    LEX --> PARSE["PARSE<br/>→ t_cmd list"]
    PARSE --> EXPAND["EXPAND<br/>→ t_cmd list (vars + quotes resolved)"]
    EXPAND --> EXEC["EXECUTE<br/>→ int $?"]
    EXEC -->|shell->last_status| REPL
    SHARED["shared infra: env table · signals · redirections · heredocs"] -.used by.-> LEX
    SHARED -.-> PARSE
    SHARED -.-> EXPAND
    SHARED -.-> EXEC
```

- **Lexer** chops the raw line into atomic tokens (words, operators).
- **Parser** assembles tokens into a pipeline of `t_cmd` segments.
- **Expander** rewrites every argv slot and redir target, substituting
  variables and stripping quotes.
- **Executor** decides whether to run a builtin in the parent or fork
  one or more children, wires up pipes and redirections, and reports
  the exit status.

Each stage operates on the previous stage's output. The contract between
them is the small set of data structures defined in `minishell.h`:
`t_token`, `t_cmd`, `t_redir`. This separation of concerns means each
stage can be written, tested, and reasoned about on its own, without
touching the others.

---

## The Four-Stage Pipeline

### Stage 1 — Lexer

**Files**: `srcs/lexer/lexer.c`, `lexer_operators.c`, `lexer_word.c`,
`token_utils.c`.

The lexer reads the raw input line from start to finish and produces a
singly-linked `t_token` list. Each token has a `type` (`TOK_WORD`,
`TOK_PIPE`, `TOK_REDIR_IN`, etc.) and, for word tokens, a heap-allocated
`value` string.

The dispatch loop in `lex()` is dead simple — it looks at one byte at a
time and routes:

- Whitespace (`' '`, `'\t'`) → just advance.
- Operator starter (`|`, `<`, `>`) → call `lex_operator`.
- Anything else → call `lex_word`.

**Why two-char operators must be checked first.** `identify_operator`
tests `<<` before `<`, and `>>` before `>`. If we tested the one-char
form first, `<<file` would mis-lex as `REDIR_IN` + `REDIR_IN` +
`WORD("file")` instead of `HEREDOC` + `WORD("file")`. Reading
`identify_operator` in `lexer_operators.c` will make this concrete.

**Quote awareness in `lex_word`.** A "word" ends at the next space or
operator — UNLESS we're inside quotes. `scan_word` is a tiny state
machine that delegates to `skip_squote` / `skip_dquote` whenever it
encounters `'` or `"`. Those helpers eat everything up to the matching
closing quote (or report an unclosed-quote syntax error).

Crucially, **the lexer does not strip quotes**. It preserves them in
the token's value because the expander later needs to know which spans
were quoted so it can decide whether `$` expansion applies.

**Lexer outputs** flow into the parser. They are then freed by
`token_free_list` in `shell_loop.c` after the parser is done. The
parser does NOT consume the tokens by freeing them; it just walks them.

### Stage 2 — Parser

**Files**: `srcs/parser/parser.c`, `parser_command.c`, `parser_syntax.c`,
`parser_utils.c`.

The parser turns the flat token list into a `t_cmd` list, one node per
pipeline segment (where segments are separated by `TOK_PIPE`).

**Pre-pass: validation.** Before building anything, `validate_tokens`
in `parser_syntax.c` walks the token list checking for malformed input:
pipes at the start or end, two consecutive pipes, redirs with no
target, etc. If a problem is found, a Bash-style message
(`minishell: syntax error near unexpected token '|'`) is printed to
stderr and `parse()` returns 1, which the caller (`shell_loop`) maps to
`$? = 2`. The parser proper can then dereference `token->next->value`
without defensive null checks because validation guarantees the chain
is sound.

**Two-pass per segment.** Once we hit a fresh segment (between pipes),
`parse_one_command` runs two passes:

1. `count_words_until_pipe` counts how many `TOK_WORD` tokens belong
   to this segment, *excluding* redir targets. This determines the
   exact size of `argv`.
2. `fill_command` walks again, this time populating `argv[]` with
   word tokens (via `ft_strdup`) and attaching `t_redir` nodes for
   redir-and-target pairs (via `attach_redir`).

Why two passes? **The subject forbids `realloc`.** We can't grow `argv`
incrementally, so we measure first and `ft_calloc` the exact size
(plus one slot for the final NULL terminator that `execve` requires).
For a typical shell input this double-walk costs nothing measurable.

**The "skip redir targets" trick.** Inside both passes, when we
encounter a redir token (e.g. `TOK_REDIR_OUT`), we advance an EXTRA
step past its target word. That target word does NOT appear in
`argv` — it's stored as the `target` field of the new `t_redir` node.
Look for the `else if (t->next)` line in `count_words_until_pipe` —
it's the trickiest line in the file and worth re-reading slowly.

**Parser output** is the head of a `t_cmd` list owned by the caller.
The caller (`shell_loop`) eventually frees it via `cmd_free_list`,
which deallocates argv, every redir, AND any open heredoc fds.

### Stage 3 — Expander

**Files**: `srcs/expander/expander.c`, `expand_var.c`, `expand_dollar.c`,
`expand_quotes.c`.

After parsing, every argv slot and every redir target still contains the
RAW user text — quotes intact, `$NAME` references unsubstituted. The
expander does two sub-passes per string:

1. `expand_vars` — substitute `$NAME` with the env value and `$?` with
   the current `shell->last_status`. Performed quote-aware: single
   quotes suppress expansion entirely; double quotes do not.
2. `strip_quotes` — remove the (now-redundant) outer quote characters.

**The 3-state quote machine.** This is the algorithmic heart of the
expander. Both `expand_vars` and `strip_quotes` share the same idea:

```
state 0  unquoted    $ expands;   ' enters state 1;   " enters state 2.
state 1  in '...'    $ literal;   ' returns to state 0; " is literal.
state 2  in "..."    $ expands;   " returns to state 0; ' is literal.
```

`expand_vars` uses this state to decide whether `$` triggers
substitution; `strip_quotes` uses it to decide which characters
to copy through (the ones that aren't state-changers).

**Dollar handling** lives in `expand_dollar.c`. When the main loop
sees a `$` it can act on, control jumps to `expand_dollar`. There are
two cases:

- `$?` — produce `ft_itoa(shell->last_status)`.
- `$NAME` — scan the name (letters/digits/underscore), look it up
  in the env via `env_get`. If unset, the empty string takes its
  place (matching Bash for unset variables — they vanish).

**Heredoc targets are special.** In `expand_redir_target`, heredoc
delimiters skip `expand_vars` (the delimiter is matched literally) but
still go through `strip_quotes`. AS A SIDE EFFECT we set `r->quoted =
1` if the original delimiter contained any quote character — that
flag tells the heredoc-body collector later whether to expand body
lines or treat them as literal.

**Why the output is incrementally built.** `expand_vars` uses
`ft_strjoin_free(output, addition)` to grow the result string one
piece at a time. `ft_strjoin_free` joins and frees its first
argument, so each call replaces `output` with a longer one without
explicit cleanup. Cost is O(N²) for an N-character output; trivial
for shell-line-sized inputs.

### Stage 4 — Executor

**Files**: `srcs/executor/executor.c`, `executor_dispatch.c`,
`executor_path.c`, `executor_external.c`, `executor_pipeline.c`,
`executor_redir.c`, `executor_heredoc.c`.

The executor takes the now-expanded `t_cmd` list and decides how to
run it. The top-level dispatcher is `execute_pipeline` in
`executor.c`, and it branches like this:

```
execute_pipeline(cmds):
  if no cmds                       → 0
  preprocess_heredocs              → if cancelled, 130
  if pipeline (cmds->next)         → run_pipeline (fork every stage)
  if empty argv                    → run_empty_cmd_redirs (just touch files)
  if builtin                       → run_builtin_with_redirs (parent-side)
  else                             → run_external (single fork + wait)
```

**Why builtins run in the parent (for single commands).** Builtins like
`cd`, `export`, `exit` must mutate the parent shell's state — if they
ran in a forked child, the changes would die with the child. So the
single-command path applies redirections in the parent (with a save/
restore dance via `t_saved_fds`), calls the builtin function directly,
and undoes the redirects on return.

**The save/restore dance** lives in `executor_redir.c`:
- `save_stdfds` takes `dup()` backups of fds 0 and 1.
- `apply_redirs` is called with the redir list — it `open()`s files
  or uses pre-prepared heredoc fds and `dup2`'s them onto STDIN/STDOUT.
- `dispatch_builtin` runs the builtin with its I/O properly redirected.
- `restore_stdfds` `dup2`'s the backups back over fds 0 and 1, closing
  the backups. The shell's I/O is intact for the next prompt.

**Pipelines run in `executor_pipeline.c`.** Every stage gets its own
forked child connected to its neighbours via `pipe()`s. The fd
discipline is:

```
prev_read   ───┐         ┌── pipe_fds[0] ─── prev_read for stage N+1
               │  fork   │
stage N CHILD: │ dup2 prev_read → STDIN, dup2 pipe_fds[1] → STDOUT
               │  close every fd the child no longer needs
               └─────────┘
PARENT: close prev_read, close pipe_fds[1]; keep pipe_fds[0]
                               ↓
                       (becomes next stage's prev_read)
```

Each child also closes its own duplicate of `pipe_fds[0]` (it doesn't
read from the pipe IT writes to). The parent closes `pipe_fds[1]`
immediately so the next stage's read won't block forever waiting for
data that's never coming.

**Pipeline $? is the LAST stage's exit status.** `wait_all` reaps every
child but only `extract_status`'s the last one. Matches Bash.

**External commands** go through `executor_external.c`. The flow is:

1. Parent calls `signals_set_waiting` (SIG_IGN on both SIGINT and
   SIGQUIT — parent goes silent during waitpid).
2. Parent forks.
3. Child calls `setup_child_signals` (reset SIGINT/SIGQUIT to
   SIG_DFL, so Ctrl-C kills it normally).
4. Child `apply_redirs`, then `exec_external_or_die`.
5. `exec_external_or_die`: `find_in_path` → build envp via
   `env_to_array` → `execve`. If anything fails, exit with 127
   ("command not found") or 126 ("can't exec").
6. Parent `waitpid` in a loop (retrying on EINTR), then
   `extract_status` to convert `wstatus` into the `$?` value.

`extract_status` is the function to study for understanding Bash's
exit-status convention. WIFEXITED → use WEXITSTATUS. WIFSIGNALED →
128 + WTERMSIG. SIGINT death also writes a newline so the next
prompt sits on its own line.

---

## Cross-cutting Subsystems

### Environment table

**Files**: `srcs/env/env_*.c`.

The environment is a `t_list` of `t_env_entry`. Each entry has a
`key`, a `value`, and entries with `value == NULL` mean "exported but
unset" (the `export FOO` case without `=`).

Why a list and not an array:
- The subject forbids `realloc`, so growing an array on every
  `export` would be painful.
- The set of operations is simple — find, set, unset, iterate — all
  O(N) on a list, and N is small (typically <100 entries).
- libft provides the list primitives for free.

Three observable behaviours match Bash:
- `env_to_array` (used when forking for `execve`) skips entries with
  NULL value. Matches `env` builtin output — only exported AND set
  variables get passed to children.
- `builtin_export_print` shows entries with NULL value too, formatted
  as `declare -x KEY` without `=`. Matches `export` with no args.
- Both keys and values are independently heap-allocated, so
  re-assigning a value frees the old one without touching the key.

### Signal handling

**Files**: `srcs/signals/signals_interactive.c`,
`srcs/signals/signals_heredoc.c`.

The 42 subject allows exactly ONE global variable, used here as
`g_signal` — a `volatile sig_atomic_t` flag set by handlers and read
by `shell_loop`. Per the subject's restriction, it stores ONLY the
signal number, nothing else.

The shell cycles through three signal "modes":

| Mode          | When                            | SIGINT does                  | SIGQUIT does |
|---------------|---------------------------------|-------------------------------|--------------|
| Interactive   | Top-level prompt                | "\n" + redisplay + g_signal=2 | SIG_IGN      |
| Waiting       | Parent waiting on child         | SIG_IGN                       | SIG_IGN      |
| Heredoc input | Body collection of `<< delim`   | close stdin, g_signal=2       | SIG_IGN      |

`shell_loop` reinstalls the **Interactive** handlers at the top of
every iteration. That way, deeper layers (waiting, heredoc) can change
them freely without restoring on every exit path — the next REPL turn
overwrites whatever they left behind.

The **heredoc** mode uses a clever trick: closing stdin from the
handler makes `readline()`'s internal `read()` return 0 (EOF), which
makes readline return NULL, which lets our heredoc loop notice the
cancellation. Before installing this destructive handler,
`preprocess_heredocs` `dup()`s stdin to a backup; after the loop it
`dup2()`s the backup back over fd 0, restoring the shell's stdin.

### Heredoc collection

**Files**: `srcs/executor/executor_heredoc.c`.

Every `<< delim` redir in the pipeline gets its body collected BEFORE
any cmd runs. The collected body is buffered in a kernel pipe; the
pipe's read-end fd is stored in the redir's `fd` field; later,
`apply_redirs` `dup2`'s that fd onto STDIN_FILENO.

Why pipes and not strings? Because pipes ARE the kernel's "stream of
bytes available for read()" abstraction. When the cmd later reads
its stdin, it just reads bytes from the pipe — no need to inject a
string into a process's input. Drawback: pipes have a ~64 KB buffer,
so a multi-megabyte heredoc would block. Acceptable trade-off — real
heredocs are tiny.

`r->quoted` (set in expander) tells the body loop whether to expand
`$` references in body lines. Quoted delimiter → literal body.

### Builtins

**Files**: `srcs/builtins/builtin_*.c`.

Seven builtins, all sharing the signature
`int builtin_xxx(t_shell *, char **args)`. The uniform signature lets
`dispatch_builtin` (in `executor_dispatch.c`) be a simple
if-strcmp chain.

| Builtin   | Notes                                                          |
|-----------|----------------------------------------------------------------|
| `pwd`     | Uses `getcwd(NULL, 0)` for the authoritative kernel cwd        |
| `env`     | Lists exported AND set entries (skips NULL-value ones)         |
| `echo`    | Multiple `-n -n -n` are folded; `^-n+$` only counts as flag    |
| `cd`      | Updates `PWD` and `OLDPWD` after a successful `chdir`          |
| `export`  | No args → sorted listing; arg with `=` sets; arg alone is exported-but-unset |
| `unset`   | Removes by key; missing keys silently succeed                  |
| `exit`    | Sets `shell->should_exit`, prints "exit", returns mod-256 code |

The `cd` builtin is the only one that needs `getcwd` twice — once
before `chdir` to capture `OLDPWD`, once after to capture the new
`PWD`. We don't trust `$PWD` for `OLDPWD` because it can be stale.

`exit` is special: it doesn't actually call libc `exit()`. It just
flips a flag on `t_shell`, which `shell_loop` checks at the top of
the next iteration. This way the cleanup path (`env_free`,
`rl_clear_history` in `main`) is always reached.

### Redirection plumbing

**Files**: `srcs/executor/executor_redir.c`.

`apply_redirs` walks a `t_redir` list and installs each one in order.
Last-wins for output redirs (e.g. `> a > b > c` ends with stdout
pointing at `c`, but `a` and `b` are still created/truncated as side
effects). Open flags:

```
TOK_REDIR_IN      O_RDONLY                           -> STDIN
TOK_REDIR_OUT     O_WRONLY | O_CREAT | O_TRUNC  0644 -> STDOUT
TOK_REDIR_APPEND  O_WRONLY | O_CREAT | O_APPEND 0644 -> STDOUT
TOK_HEREDOC       (pre-opened pipe fd from heredoc)  -> STDIN
```

`save_stdfds` / `restore_stdfds` are the parent-side dance described
above under "Executor". They only matter when a builtin runs in the
parent — pipeline stages and forked externals don't need them
because the redirections happen in a child whose fds die with it.

---

## Key Data Structures

All defined in `minishell.h`. Read the file for the in-context comments;
here's the high-level view:

```c
typedef struct s_shell {
    t_list  *env;               // linked list of t_env_entry
    int     last_status;        // $? value
    int     should_exit;        // set by builtin_exit
} t_shell;

typedef struct s_env_entry {
    char    *key;
    char    *value;             // NULL means "exported but unset"
} t_env_entry;

typedef struct s_token {
    t_tok_type      type;       // WORD, PIPE, REDIR_*, HEREDOC
    char            *value;     // for WORD; NULL for operators
    struct s_token  *next;
} t_token;

typedef struct s_redir {
    t_tok_type      type;       // reuses lexer enum
    char            *target;    // filename, or heredoc delimiter
    int             quoted;     // delimiter had quotes? (heredoc)
    int             fd;         // pre-opened pipe fd (heredoc)
    struct s_redir  *next;
} t_redir;

typedef struct s_cmd {
    char            **argv;     // NULL-terminated, ready for execve
    t_redir         *redirs;    // list, applied in source order
    struct s_cmd    *next;      // next pipeline stage
} t_cmd;

typedef struct s_saved_fds {
    int stdin_fd;
    int stdout_fd;
} t_saved_fds;
```

The `s_shell` struct is what gets threaded through every layer. Every
public function that touches shell state takes a `t_shell *`. There
is no global except `g_signal`.

---

## File Roadmap

Forty source files, organized by responsibility:

```
minishell/
├── Makefile                     Build chain: libft → ft_printf → minishell
├── minishell.h                  Central header — types and prototypes
├── libft/                       Personal libc-clone (untouched here)
├── ft_printf/                   printf-clone (untouched here)
└── srcs/
    ├── core/
    │   ├── main.c               Entry point: build t_shell, run loop
    │   └── shell_loop.c         REPL: readline, dispatch, $? update
    ├── signals/
    │   ├── signals_interactive.c    Interactive + waiting modes
    │   └── signals_heredoc.c        Heredoc-cancel mode
    ├── env/
    │   ├── env_init.c           envp[] → t_list; env_free
    │   ├── env_get.c            Lookup helpers
    │   ├── env_set.c            Insert-or-update
    │   ├── env_unset.c          Remove by key
    │   └── env_to_array.c       t_list → char ** for execve
    ├── error/
    │   └── error_print.c        Bash-style "minishell: ..." formatter
    ├── builtins/
    │   ├── builtin_pwd.c
    │   ├── builtin_env.c
    │   ├── builtin_echo.c
    │   ├── builtin_cd.c
    │   ├── builtin_export.c
    │   ├── builtin_export_print.c   sorted "declare -x" output
    │   ├── builtin_unset.c
    │   └── builtin_exit.c
    ├── lexer/
    │   ├── lexer.c              Top-level dispatch loop
    │   ├── lexer_operators.c    | < > << >> recognition
    │   ├── lexer_word.c         Quote-aware word scanning
    │   └── token_utils.c        t_token list lifecycle
    ├── parser/
    │   ├── parser.c             Top-level parse()
    │   ├── parser_command.c     Two-pass segment builder
    │   ├── parser_syntax.c      validate_tokens pre-pass
    │   └── parser_utils.c       t_cmd / t_redir lifecycle
    ├── expander/
    │   ├── expander.c           Top-level expand_pipeline
    │   ├── expand_var.c         Quote-aware $ substitution
    │   ├── expand_dollar.c      $VAR and $? handling
    │   └── expand_quotes.c      strip_quotes
    └── executor/
        ├── executor.c           Top-level execute_pipeline dispatch
        ├── executor_dispatch.c  Builtin name lookup + call
        ├── executor_path.c      $PATH resolution
        ├── executor_external.c  Single external: fork + exec + wait
        ├── executor_heredoc.c   preprocess_heredocs
        ├── executor_pipeline.c  Multi-stage pipeline plumbing
        └── executor_redir.c     apply_redirs, save/restore stdfds
```

---

## Memory & Ownership Rules

Bash itself is a memory-management nightmare; we have stricter rules.

- **Every heap allocation has exactly one owner at any time.** The
  owner is the variable/struct field that holds the pointer. Passing
  the pointer to another function does NOT transfer ownership unless
  documented (e.g. `env_set_new` is documented to take ownership of
  its `value` parameter).
- **Lists own their nodes' contents.** `cmd_free_list` frees argv
  strings, redir targets, heredoc fds, and the structs themselves.
  `token_free_list` frees token values. `env_free` (via
  `ft_lstclear` + `env_entry_del`) frees keys and values.
- **No "still reachable" bytes from OUR code.** Valgrind may report
  small still-reachable allocations from inside readline — those are
  not our responsibility (the subject explicitly forgives them). We
  cleanup readline's history via `rl_clear_history` at shutdown to
  minimize it.
- **`ft_calloc` is used everywhere** instead of `malloc` so newly
  allocated structs start in a defined zero state. Pointer fields
  start NULL; integer flags start 0. Several files rely on this:
  e.g. `cmd_new` doesn't have to write argv's NULL terminator
  explicitly because the buffer is already zero-filled.

---

## The Process Model

The shell creates child processes via `fork()` and runs other programs
via `execve()`. For `cat file | grep error > out.txt`, the parent wires one
pipe between two forked children and waits:

```mermaid
sequenceDiagram
    participant P as parent (shell)
    participant K as kernel (pipe)
    participant C1 as child 1 (cat)
    participant C2 as child 2 (grep)
    Note over P: lex → parse → expand → no heredocs
    P->>K: pipe(fds)
    P->>C1: fork()
    Note over C1: dup2(fds[1], STDOUT)<br/>close pipe fds · exec "cat"
    P->>P: close fds[1]; prev_read = fds[0]
    P->>C2: fork()
    Note over C2: dup2(prev_read, STDIN)<br/>apply redir: open out.txt → dup2 STDOUT<br/>exec "grep"
    P->>P: close prev_read
    C1-->>K: cat writes → pipe
    K-->>C2: grep reads → writes out.txt
    P->>P: waitpid(c1), waitpid(c2) → $? = grep's status
```

The blow-by-blow (the parent never blocks except in `waitpid`, and its own fds are
never permanently modified — all redirection happens in children that die with them):

```
1. shell_loop reads the line via readline.
2. lex produces:
     WORD("cat") WORD("file") PIPE
     WORD("grep") WORD("error") REDIR_OUT WORD("out.txt")
3. parse produces:
     cmd1: argv=["cat","file",NULL]   redirs=NULL    next=cmd2
     cmd2: argv=["grep","error",NULL] redirs=[OUT "out.txt"]  next=NULL
4. expand_pipeline: argvs and target are already plain strings, no $;
   only effect is strip_quotes (no quotes here, so no-op).
5. preprocess_heredocs: no heredocs in this command, returns 0.
6. execute_pipeline sees cmd1->next != NULL → run_pipeline.
7. run_pipeline counts 2 stages, mallocs pid array.
8. start_pipeline loops:
     iteration 1 (cmd1):
       pipe(pipe_fds)  → pipe_fds[0] (read), pipe_fds[1] (write)
       fork():
         CHILD: setup_child_signals (SIG_DFL)
                 prev_read == -1, skip dup2 stdin
                 pipe_fds set, dup2(pipe_fds[1], STDOUT)
                 close pipe_fds[0], pipe_fds[1]
                 apply_redirs (cmd1 has no redirs, no-op)
                 exec_external_or_die("cat", argv, envp)
         PARENT: close pipe_fds[1] (child has its duplicate)
                 prev_read = pipe_fds[0]
     iteration 2 (cmd2):
       cmd2->next is NULL, don't pipe()
       pipe_fds = [-1, -1]
       fork():
         CHILD: setup_child_signals
                 prev_read >= 0, dup2(prev_read, STDIN), close prev_read
                 pipe_fds[0] < 0, no stdout dup
                 apply_redirs:
                   redir OUT to out.txt:
                     open(out.txt, O_WRONLY|O_CREAT|O_TRUNC, 0644) → fd
                     dup2(fd, STDOUT), close fd
                 exec_external_or_die("grep", argv, envp)
         PARENT: close prev_read (cmd1's pipe_fds[0])
9. wait_all loops waitpid(pid[0]) then waitpid(pid[1]); only the
   second's wstatus is fed to extract_status to produce $?.
10. shell_loop sets shell->last_status to that value.
11. cmd_free_list cleans up the t_cmd list.
12. Free the readline'd line buffer.
13. Loop top — install interactive signals, readline next prompt.
```

The key insight: **the parent process never blocks except in `waitpid`,
and never has its fds permanently modified.** All redirection happens
in children, whose fds die with them.

---

## Bonus Architecture

The bonus version (`make bonus`) lives entirely in `srcs_bonus/` with
each file named `<name>_bonus.c` per subject rule. The mandatory and
bonus builds are INDEPENDENT — they share no `.o` files. `minishell.h`
is the mandatory header; `minishell_bonus.h` is its self-contained
bonus counterpart.

### What changes between mandatory and bonus

The four-stage pipeline (lex → parse → expand → execute) is the same
shape, but the parser now produces a **tree** instead of a flat
pipeline:

```mermaid
flowchart TB
    subgraph MAND["mandatory: parse → flat list"]
        T1["t_token list"] --> CL["t_cmd list (pipeline)"]
    end
    subgraph BON["bonus: parse → AST"]
        T2["t_token list"] --> ND["t_node TREE"]
        ND --> NP["NODE_PIPELINE (leaf)<br/>wraps a t_cmd list"]
        ND --> NB["NODE_AND / NODE_OR<br/>left + right sub-trees"]
    end
```

For example `echo a && cat f | grep x || echo c` becomes:

```mermaid
flowchart TD
    OR{{OR}} --> AND{{AND}}
    OR --> P3["PIPELINE: echo c"]
    AND --> P1["PIPELINE: echo a"]
    AND --> P2["PIPELINE: cat f &#124; grep x"]
```

`t_node` has three node types: `NODE_PIPELINE` (leaf, wraps a t_cmd
list), `NODE_AND`, and `NODE_OR` (inner binop nodes). The MANDATORY
pipeline-level functions (`execute_pipeline`, `expand_pipeline`) are
reused unchanged at the leaves. Two NEW walker functions wrap them:

- `expand_tree(t_node *)` recursively expands every leaf's pipeline.
- `execute_node(t_node *)` walks the tree with AND/OR short-circuit:
  - `NODE_AND`: run left; if it succeeded, run right; else skip right.
  - `NODE_OR`: run left; if it failed, run right; else skip right.

### The bonus parser grammar

```
expression := atom (op atom)*       where op ∈ {&&, ||}
                                    EQUAL precedence, LEFT-associative
atom       := pipeline | '(' expression ')'
pipeline   := command ('|' command)*    (the mandatory parser, now a leaf)
```

Equal precedence is the bash semantics: `a && b || c` parses as
`(a && b) || c` (fold left-to-right). Implementation is in
`parser_tree_bonus.c` — `parse_expression` calls `parse_atom`, then
loops while the next token is `&&` or `||`, folding each (op, atom)
into the existing tree via `node_new_binop`.

### Wildcards

After standard expansion (`expand_vars` + `strip_quotes`), any argv
slot whose **original** source contained an **unquoted** `*` is glob-
expanded against `opendir(".")` entries. The glob result REPLACES that
slot in argv, possibly producing zero, one, or many new slots from
one original.

Subtlety: we must mark wildcards BEFORE `expand_vars` runs, because
bash does NOT glob the RESULT of variable substitution. So if `$X` is
`"*.c"`, `echo $X` prints `*.c` literally, whereas `echo *.c`
expands. `mark_and_expand_argv` in `expander_bonus.c` does this in
one pass: for each slot, `has_unquoted_star(original)` is recorded,
then `expand_argv_slot(slot)` runs — order matters since
`expand_argv_slot` rewrites the slot.

The matcher (`wildcard_match` in `expand_wildcard_bonus.c`) is a
4-case recursive matcher: collapse `**` to `*`, match empty pat
against empty name, try `*` matching zero OR one-more chars, advance
on literal char match. Recursion depth is bounded by O(N + M) so no
stack-overflow concern for shell file patterns.

The glob (`glob_cwd`) opens the cwd, walks `readdir`, filters out
hidden files (unless pattern starts with `.`), runs `wildcard_match`
per entry, dups matches into a 1024-slot buffer, sorts
alphabetically, returns. A NULL return means "no match" — the
caller (`expand_wildcards_in_argv`) treats this as "leave the
pattern literal", matching bash without `nullglob`.

### Bonus file layout

Seven NEW files appear only in `srcs_bonus/` (no mandatory
counterpart):

```
parser/
  parser_node_bonus.c              t_node alloc/free
  parser_tree_bonus.c              parse_expression, parse_atom, fold_op
  parser_syntax_check_bonus.c      validation walk (extracted for norm)
expander/
  expander_tree_bonus.c            expand_tree (walks the AST)
  expand_wildcard_bonus.c          has_unquoted_star, wildcard_match, glob_cwd
  expand_wildcard_argv_bonus.c     argv rebuild after wildcard expansion
executor/
  executor_node_bonus.c            execute_node (AND/OR short-circuit)
```

All other `srcs_bonus/*_bonus.c` files are renamed copies of their
mandatory counterparts, with `#include "minishell.h"` swapped to
`"minishell_bonus.h"`. Most of these are byte-for-byte identical
otherwise; only the lexer (recognizes new tokens), parser core
(returns a tree), and shell_loop (uses the tree) have logic changes.

---

## Testing Guide

Here's a structured test suite. Run each in turn and compare with what
Bash does. The shell binary is `./minishell`.

The convention `[expected: ...]` in the comments below describes what
should happen.

### A. Builtins — basic

```sh
./minishell
minishell$ pwd
# [expected: prints the cwd, exit 0]
minishell$ echo hello world
# [expected: "hello world", exit 0]
minishell$ echo -n hi
# [expected: "hi" with no newline]
minishell$ echo -n -n -n hi
# [expected: "hi" with no newline (multiple -n still suppress)]
minishell$ echo -nnn hi
# [expected: "hi" with no newline (stacked n's count as -n)]
minishell$ echo -nx hi
# [expected: "-nx hi\n" (mixed -n + x stops flag parsing)]
minishell$ env
# [expected: KEY=VALUE pairs, exit 0]
minishell$ cd /tmp
minishell$ pwd
# [expected: /tmp]
minishell$ cd
minishell$ pwd
# [expected: $HOME]
minishell$ cd /no/such/dir
# [expected: error message, exit 1]
minishell$ echo $? ; cd /tmp ; echo $?
# [expected: 1, then 0]
minishell$ export FOO=bar
minishell$ echo $FOO
# [expected: bar]
minishell$ export | grep FOO
# [expected: declare -x FOO="bar"]
minishell$ env | grep FOO
# [expected: FOO=bar]
minishell$ export EMPTY
minishell$ env | grep EMPTY
# [expected: nothing — exported but unset doesn't show in env]
minishell$ export | grep EMPTY
# [expected: declare -x EMPTY  (no = and no quotes)]
minishell$ unset FOO
minishell$ echo $FOO
# [expected: empty line]
minishell$ export 1bad=oops
# [expected: error "not a valid identifier", exit 1]
```

### B. Exit and last_status

```sh
minishell$ exit 0
# [expected: prints "exit", shell quits, status 0]
./minishell
minishell$ exit 42
# [expected: shell quits, $? = 42]
./minishell
minishell$ exit 256
# [expected: $? = 0 (256 mod 256)]
./minishell
minishell$ exit -1
# [expected: $? = 255]
./minishell
minishell$ exit foo
# [expected: error "numeric argument required", $? = 2, shell exits]
./minishell
minishell$ exit 1 2 3
# [expected: error "too many arguments", $? = 1, shell stays alive]
```

### C. Quotes and expansion

```sh
minishell$ echo "hello world"
# [expected: hello world]
minishell$ echo 'hello $USER'
# [expected: hello $USER (literal, no expansion)]
minishell$ echo "hello $USER"
# [expected: hello <your-username> (expansion in dquote)]
minishell$ echo "$USER is here"
# [expected: <user> is here]
minishell$ echo "$NONEXISTENT"
# [expected: empty (single space between quotes only)]
minishell$ echo $NONEXISTENT
# [expected: empty line]
minishell$ echo ab"cd"ef
# [expected: abcdef (quotes are stripped, adjacent segments join)]
minishell$ echo "ab'cd"
# [expected: ab'cd]
minishell$ echo 'ab"cd'
# [expected: ab"cd]
minishell$ echo $?
# [expected: 0]
minishell$ false
minishell$ echo $?
# [expected: 1]
minishell$ ls /nope
minishell$ echo $?
# [expected: 2]
minishell$ /nope
# [expected: minishell: /nope: No such file or directory (or similar), $?=126/127]
```

### D. Pipes

```sh
minishell$ ls / | head -5
# [expected: first 5 entries of /]
minishell$ echo hello | cat
# [expected: hello]
minishell$ echo abc | cat | cat | cat
# [expected: abc]
minishell$ cat /etc/passwd | grep root | wc -l
# [expected: number of lines containing "root"]
minishell$ ls /nope | wc -l
# [expected: 0 (ls error to stderr, empty stdout into wc)]
minishell$ echo $? ; echo a | false ; echo $?
# [expected: 0, then 1 (last stage decides $?)]
minishell$ echo a | echo b | echo c
# [expected: c (other stages run but their output is piped away)]
```

### E. Redirections

Create some test files first:

```sh
minishell$ echo line1 > /tmp/test.txt
minishell$ cat /tmp/test.txt
# [expected: line1]
minishell$ echo line2 >> /tmp/test.txt
minishell$ cat /tmp/test.txt
# [expected: line1\nline2]
minishell$ echo overwrite > /tmp/test.txt
minishell$ cat /tmp/test.txt
# [expected: overwrite]
minishell$ cat < /tmp/test.txt
# [expected: overwrite]
minishell$ < /tmp/test.txt cat
# [expected: overwrite (redir on the left side works)]
minishell$ > /tmp/empty.txt
minishell$ ls -la /tmp/empty.txt
# [expected: 0-byte file (no command, just touch)]
minishell$ echo a > /tmp/a > /tmp/b > /tmp/c
minishell$ cat /tmp/a /tmp/b /tmp/c
# [expected: empty empty a (last redir wins, but all files created)]
minishell$ pwd > /tmp/pwd.out
minishell$ cat /tmp/pwd.out
# [expected: the cwd — and shell's own stdout must still work]
minishell$ pwd
# [expected: cwd printed normally — save/restore worked]
minishell$ cat < /no/such > /tmp/out
# [expected: error opening for read, $? = 1]
```

### F. Heredocs

```sh
minishell$ cat << EOF
> hello
> world
> EOF
# [expected: hello\nworld]
minishell$ cat << END
> $USER is testing
> END
# [expected: <user> is testing (expansion enabled)]
minishell$ cat << "END"
> $USER is testing
> END
# [expected: $USER is testing (quoted delimiter → literal body)]
minishell$ cat << EOF | wc -l
> one
> two
> three
> EOF
# [expected: 3]
minishell$ cat << EOF << OTHER
> first
> EOF
> second
> OTHER
# [expected: second (last heredoc wins, like last-output redir)]
```

Try cancelling a heredoc:

```sh
minishell$ cat << EOF
> some text
> [press Ctrl-C]
# [expected: new prompt, $? = 130]
minishell$ echo $?
# [expected: 130]
```

### G. Variable expansion edge cases

```sh
minishell$ echo $HOME$USER
# [expected: concatenation of HOME and USER]
minishell$ echo "$HOME/$USER"
# [expected: HOME/USER with literal slash]
minishell$ export X=hello
minishell$ echo $X-$X-$X
# [expected: hello-hello-hello]
minishell$ echo "$X-$X-$X"
# [expected: same]
minishell$ echo $XYZ$X
# [expected: hello (XYZ undefined, X = hello)]
minishell$ echo '$X'
# [expected: $X (single quotes prevent expansion)]
```

### H. Signal behaviour

```sh
minishell$ [type some text, then press Ctrl-C]
# [expected: line cleared, new prompt below, $? = 130]
minishell$ echo $?
# [expected: 130]
minishell$ sleep 10
# [press Ctrl-C]
# [expected: sleep terminates, $? = 130]
minishell$ sleep 10
# [press Ctrl-\]
# [expected: "Quit (core dumped)" or similar, $? = 131]
minishell$ [Ctrl-\ at empty prompt]
# [expected: nothing happens, prompt unchanged]
minishell$ [Ctrl-D at empty prompt]
# [expected: shell exits cleanly]
minishell$ exit
# [normal exit]
```

### I. PATH lookup

```sh
minishell$ /bin/ls
# [expected: works — absolute path]
minishell$ ls
# [expected: works — found via PATH]
minishell$ ./minishell
# [expected: nested shell instance (Ctrl-D twice to exit both)]
minishell$ nosuchprogram
# [expected: minishell: nosuchprogram: command not found, $? = 127]
minishell$ /tmp
# [expected: error (it's a directory), $? = 126]
```

### J. Syntax errors

```sh
minishell$ |
# [expected: syntax error near unexpected token '|', $? = 2]
minishell$ echo hi |
# [expected: syntax error near unexpected token 'newline', $? = 2]
minishell$ ||
# [expected: syntax error]
minishell$ echo >
# [expected: syntax error]
minishell$ echo "unclosed
# [expected: syntax error: unclosed quote, $? = 2]
minishell$ echo 'unclosed
# [expected: syntax error: unclosed quote, $? = 2]
```

### K. Memory checks (with valgrind)

Use a valgrind suppression file to ignore readline's allocations:

```
# readline.supp
{
   readline-leak-1
   Memcheck:Leak
   ...
   obj:*/libreadline.*
}
{
   readline-leak-2
   Memcheck:Leak
   ...
   fun:readline
}
{
   readline-leak-3
   Memcheck:Leak
   ...
   fun:add_history
}
```

Run:

```sh
valgrind --leak-check=full --show-leak-kinds=all \
         --suppressions=readline.supp ./minishell
```

Inside, run a variety of commands then exit. After exit you should see:

- "definitely lost" / "indirectly lost" / "possibly lost" → **all 0 bytes** from your code.
- "still reachable" bytes may come from readline; verify the leaking
  call stack does NOT include any of YOUR functions.

For each test category above, run a representative sample under
valgrind. Pay extra attention to:

- Pipelines (many forks / pipes / dups).
- Heredocs (extra pipe and process lifetime).
- Failed external execs (exit paths in the child).
- Repeated cycles of `export`/`unset` (list mutation).
- Ctrl-C during heredoc (stdin restoration).

### L. Comparison-with-bash drill

The single best test: open Bash side-by-side, run the same command in
both, and confirm the outputs and exit codes match (where the
subject's scope allows). Quick targets to compare:

```sh
echo $?
cat << EOF
hello
EOF
echo "a"'b'"c"
echo $HOME$USER
export FOO=bar; unset FOO; echo "[$FOO]"
ls /no | wc -l ; echo $?
```

### M. Bonus tests — && / || / parentheses

Run after `make bonus`. The mandatory tests A–L above should ALL still
pass on the bonus build (bonus = mandatory + extras). The tests below
exercise the new features:

```sh
minishell$ echo a && echo b
# [expected: a\nb (both run, AND's left succeeds)]
minishell$ false && echo SKIPPED
# [expected: no output (left failed, right skipped), $? = 1]
minishell$ false || echo RECOVERED
# [expected: RECOVERED, $? = 0]
minishell$ true || echo SKIPPED
# [expected: no output, $? = 0]
minishell$ false && echo a ; echo $?
# [expected: 1 (left's status is the AND's result when right is skipped)]
minishell$ false || echo r ; echo $?
# [expected: r, then 0]
minishell$ (echo a && echo b) || echo c
# [expected: a\nb (parens give AND priority; OR's right skipped)]
minishell$ (false || echo r) && echo k
# [expected: r\nk (OR recovers, then AND's right runs)]
minishell$ false || true && echo both
# [expected: both (left-assoc: (false||true)&&echo)]
minishell$ true && false || echo recovered
# [expected: recovered (((true && false) → 1) || echo)]
minishell$ echo a | grep a && echo found
# [expected: a\nfound (pipeline success → AND's right runs)]
minishell$ true && echo x | cat
# [expected: x (AND's right is the entire pipeline echo|cat)]
minishell$ true && (true && true)
# [expected: no output, $? = 0 (nested parens)]
```

Syntax error cases for bonus:

```sh
minishell$ &&
# [expected: syntax error near unexpected token `&&', $? = 2]
minishell$ echo a && && echo b
# [expected: syntax error, $? = 2]
minishell$ (echo a
# [expected: syntax error near unexpected token `newline', $? = 2]
minishell$ echo a)
# [expected: syntax error near unexpected token `)', $? = 2]
minishell$ ()
# [expected: syntax error, $? = 2]
minishell$ echo &
# [expected: syntax error near `&', $? = 2 (lone & not supported)]
```

### N. Bonus tests — wildcards

Create a sandbox dir first:

```sh
$ mkdir /tmp/wctest && cd /tmp/wctest
$ touch a.c b.c c.c readme.md foo.h .hidden
$ ./minishell
```

```sh
minishell$ echo *.c
# [expected: a.c b.c c.c (sorted alphabetically)]
minishell$ echo *
# [expected: a.c b.c c.c foo.h readme.md (sorted, .hidden NOT included)]
minishell$ echo .*
# [expected: . .. .hidden (dotfiles when pattern starts with .)]
minishell$ echo *.md
# [expected: readme.md]
minishell$ echo a*
# [expected: a.c]
minishell$ echo *o*
# [expected: foo.h readme.md (* matches any chars including zero)]
minishell$ echo "*.c"
# [expected: *.c (quoted = literal, no glob)]
minishell$ echo '*.c'
# [expected: *.c (single-quoted = literal)]
minishell$ echo *.xyz
# [expected: *.xyz (no match → literal, bash default)]
minishell$ export X='*.c'
minishell$ echo $X
# [expected: *.c (var content NOT globbed — bash semantics)]
minishell$ ls *.c | wc -l
# [expected: 3]
minishell$ echo *.c > out.txt
minishell$ cat out.txt
# [expected: a.c b.c c.c]
```

### O. Bonus + complex combinations

```sh
minishell$ ls *.c && echo ok || echo fail
# [expected: a.c b.c c.c then ok]
minishell$ ls /no/such 2>/dev/null && echo ok || echo handled
# [expected: handled (ls failed, AND skipped, OR recovered)]
minishell$ (cat << EOF
> hi
> EOF
> ) && echo done
# [expected: hi then done]
minishell$ (true && echo a) | cat
# [expected: a (parens at start of pipeline)]
```

---

## Resources

### Documentation

- **The POSIX shell standard** — IEEE Std 1003.1:
  <https://pubs.opengroup.org/onlinepubs/9699919799/>
- **The Bash manual** — `man bash`. The authoritative reference for
  Bash-faithful behaviour. Sections to read carefully:
  EXPANSION, REDIRECTION, SIGNALS, SHELL BUILTIN COMMANDS, EXIT STATUS.
- **The GNU Readline manual** — `man 3 readline`. Required for
  understanding the line-editing loop and its signal interactions.
- **The Linux man pages**:
  - `man 2 fork`, `man 2 execve`, `man 2 pipe`, `man 2 dup2`,
    `man 2 waitpid` — the syscall set that makes a shell possible.
  - `man 2 signal`, `man 2 sigaction`, `man 7 signal-safety` —
    POSIX signal semantics (and which functions are safe to call
    inside handlers).
  - `man 3 readline` — readline API.

### Articles & tutorials

- "The TTY demystified" — Linus Akesson:
  <https://www.linusakesson.net/programming/tty/>
- "Implementing a Job Control Shell" — Glibc manual chapter:
  <https://www.gnu.org/software/libc/manual/html_node/Implementing-a-Shell.html>
- "Writing a Unix Shell" series — Stephen Brennan:
  <https://brennan.io/2015/01/16/write-a-shell-in-c/>

### Use of AI

This project was built with the help of Anthropic's Claude as a
pair-programming assistant. AI was used for:

- **Documentation and code review** — exhaustive commenting of every
  function and design choice in every file, plus this README.
- **Test design** — generating diverse edge-case inputs to compare
  with Bash.
