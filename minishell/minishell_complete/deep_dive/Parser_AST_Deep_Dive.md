# The Parser — Deep Dive

The second stage. The parser takes the lexer's flat token list and builds the
structured representation the executor runs: a list of **commands** (each with its
argv and redirections) linked by pipes. This note covers what parsing is, the
grammar, the `t_cmd` structure, how words/redirs/pipes are assembled, syntax-error
detection, and how the bonus extends this into a full **AST** for `&&`/`||` and
subshells.

---

## Part 1: From Tokens to Structure

The lexer gives a flat sequence:

```
   WORD(cat) WORD(f) PIPE WORD(grep) WORD(x) REDIR_OUT WORD(out)
```

The executor needs *structure*: "two commands joined by a pipe; the first is
`cat f`, the second is `grep x` with stdout redirected to `out`." Parsing is the
act of imposing that structure according to a **grammar** — rules for how tokens
may legally combine.

```
   pipeline:  cat f  |  grep x > out
              \____/     \___________/
              cmd 0        cmd 1 (+ a redirection)
```

---

## Part 2: The Grammar

minishell's mandatory grammar is small:

```
   pipeline    := command ('|' command)*
   command     := (word | redirection)+
   redirection := ('<' | '>' | '>>' | '<<') word
```

In words: a **pipeline** is one or more **commands** separated by `|`; a
**command** is a mix of words (argv) and redirections in any order; a
**redirection** is an operator followed by a target word (filename or heredoc
delimiter). The parser's loop structure mirrors this grammar directly.

---

## Part 3: The Command Structure

Each command becomes a node:

```c
typedef struct s_cmd {
    char        **argv;     // command + arguments, NULL-terminated (for execve)
    t_redir     *redirs;    // linked list of this command's redirections
    struct s_cmd *next;     // the next command in the pipeline (after a '|')
}   t_cmd;

typedef struct s_redir {
    int     type;           // REDIR_IN / REDIR_OUT / APPEND / HEREDOC
    char    *target;        // filename, or heredoc delimiter
    int     fd;             // (heredocs) the pipe read-end, filled later
    struct s_redir *next;
}   t_redir;
```

A pipeline is a **linked list of `t_cmd`** (each `next` is the stage after a `|`).
Each command carries its own `argv` array (ready to hand to `execve`) and its own
list of redirections. This shape is exactly what the executor consumes.

```
   cat f | grep x > out

   t_cmd: argv=[cat,f]      --next-->  t_cmd: argv=[grep,x]
          redirs=NULL                         redirs-> {REDIR_OUT, "out"}
```

---

## Part 4: Building One Command

Walking the token list, the parser fills one `t_cmd` until it hits a `|` or the
end:

```
   for each token until PIPE or end:
       WORD            -> append to this command's argv
       REDIR operator  -> the NEXT token must be a WORD; make a t_redir
                          {type, target=that word} and append to redirs
   when PIPE:           -> finish this command, start a new one, link via next
```

Two things to note:

- **argv is collected into a NULL-terminated array** so it can be passed straight
  to `execve(path, argv, envp)`. The parser counts the words first (or grows the
  array), then NULL-terminates.
- **Redirections are pulled out of the word stream.** `> out` is not part of argv
  — `out` is the redirection's target, not an argument to the command. The parser
  consumes the operator *and* its following word together.

```
   echo hi > out world
        ^^   ^^^^^      ^^^^^
        argv redir      argv
   -> argv = [echo, hi, world];  redirs = { REDIR_OUT -> out }
   (redirections can appear anywhere; argv is everything that isn't a redir)
```

---

## Part 5: Syntax Errors

The parser is where grammar is enforced. The errors it catches:

| Input | Error |
|---|---|
| `\|` | pipe with no command before it |
| `cmd \| \|` | pipe with no command between pipes |
| `cmd \|` | pipe with nothing after (trailing pipe) |
| `> \| cmd` | a redirection operator followed by an operator, not a word |
| `cmd >` | a redirection with no target word |

The rule for redirections: **an operator token must be followed by a WORD**. If
the next token is another operator or the end of input, that's a syntax error.
Likewise a `|` must have a complete command on each side. minishell reports these
the way bash does — `syntax error near unexpected token` — and runs nothing.

Detecting the error *before* executing is essential: a malformed line must produce
zero side effects (no files created, no commands run).

---

## Part 6: The Bonus — a Real AST

The mandatory parser produces a flat pipeline (a list). The bonus adds `&&`, `||`,
and subshells `( ... )`, which have **precedence and nesting** — a flat list can't
represent them. So the bonus parser produces a tree, an **Abstract Syntax Tree**:

```c
typedef enum { NODE_PIPELINE, NODE_AND, NODE_OR } t_node_type;

typedef struct s_node {
    t_node_type    type;
    t_cmd          *pipeline;   // for NODE_PIPELINE (a leaf)
    struct s_node  *left;       // for NODE_AND / NODE_OR
    struct s_node  *right;
}   t_node;
```

The grammar grows into layers that encode precedence (`|` binds tighter than
`&&`/`||`):

```
   expression := pipeline (('&&' | '||') pipeline)*
   pipeline   := stage ('|' stage)*
   stage      := command | '(' expression ')'
```

For `echo a && cat f | grep x || echo c`:

```mermaid
flowchart TD
    OR{{OR}} --> AND{{AND}}
    OR --> P3["PIPELINE: echo c"]
    AND --> P1["PIPELINE: echo a"]
    AND --> P2["PIPELINE: cat f &#124; grep x"]
```

(`||` is the lowest-precedence operator so it sits at the root; `|` binds tightest,
so `cat f | grep x` stays a single leaf pipeline.)

A leaf (`NODE_PIPELINE`) is the same `t_cmd` list as the mandatory part — so the
existing pipeline executor is reused unchanged; the tree just decides *which*
pipelines run, and in what order, based on each one's exit status. A `stage` that
is a subshell holds a whole nested `t_node` (the `subshell` field on `t_cmd`),
which the executor runs in a forked child.

---

## Part 7: Memory & Cleanup

The parser allocates: the `t_cmd` list, each `argv` array and its strings, each
`t_redir` and its target string (and, for the bonus, the tree nodes). All of it is
freed by `cmd_free_list` / `node_free` after the command finishes — walking the
structure and freeing in the right order. Because heredoc redirections also hold an
open file descriptor in `r->fd`, the free routine **closes any `fd >= 0`** as it
goes, which is part of how the shell avoids leaking heredoc fds between commands
(see the file-descriptor deep dive).

---

## Part 8: Quick Reference

| Topic | Detail |
|---|---|
| stage purpose | token list → structured commands the executor runs |
| grammar (mandatory) | `pipeline := command ('\|' command)*` · `command := (word \| redirection)+` · `redir := (< \| > \| >> \| <<) word` |
| `t_cmd` | argv (NULL-terminated for `execve`) + redirs list + next |
| `t_redir` | type + target (+ fd for heredocs) + next |
| pipeline | a linked list of `t_cmd` (next = stage after a `\|`) |
| building a command | WORD → argv; REDIR op + its WORD → a `t_redir`; PIPE → finish command, start the next, link via next |
| redirs pulled from argv | `> out`: `out` is the redir target, **not** an argument |
| syntax errors | `\|`, `cmd \|\|`, trailing `\|`, redir with no target word → run nothing |
| bonus AST | tree for `&&`/`\|\|`/subshells (flat list can't nest) |
| NODE_PIPELINE leaf | a `t_cmd` list (reuses the mandatory executor) |
| NODE_AND/NODE_OR | left/right subtrees; precedence: `\|` tighter than `&&`/`\|\|` |
| subshell stage | a `t_cmd` holding a nested `t_node`, run in a forked child |
| cleanup | `cmd_free_list` / `node_free`; closes any open heredoc fd (≥0) |
