# The Executor: fork / exec / pipe / redirections — Deep Dive

The fourth stage, where the parsed-and-expanded command actually *runs*. This note
covers the fork/exec model, how `execve` finds and replaces the program, how pipes
connect commands with `dup2`, how redirections rewire stdin/stdout, why builtins
sometimes run in the parent, and how exit statuses are collected.

---

## Part 1: The fork/exec Model

A shell can't just "call" `ls` — `ls` is a separate program. UNIX runs another
program in two steps:

1. **`fork()`** — duplicate the current process into a parent and a child. The
   child is a copy of the shell.
2. **`execve()`** — in the child, *replace* the process image with the new program
   (`ls`). The child stops being the shell and becomes `ls`.

The parent (the shell) **`waitpid`s** for the child to finish and collects its
exit status.

```mermaid
sequenceDiagram
    participant S as shell (parent)
    participant C as child
    S->>C: fork() — duplicate process
    Note over C: apply redirections (dup2)
    C->>C: execve("/bin/ls", argv, envp)<br/>→ becomes ls (only returns on failure)
    S->>S: waitpid(child) — blocks
    C-->>S: ls runs, then exits with a status
    S->>S: decode status → $?
```

Why fork first? Because `execve` *replaces* the calling process — if the shell
exec'd directly, the shell would be gone. Forking gives a disposable child to
replace.

---

## Part 2: execve — Finding and Running the Program

```c
execve(path, argv, envp);
```

- **`path`** must be a full path to an executable. A bare `ls` is resolved by
  searching each directory in `$PATH` (`/usr/bin/ls`, ...) and testing access; a
  name containing `/` (`./a.out`, `/bin/ls`) is used directly.
- **`argv`** is the NULL-terminated argument array the parser built (`argv[0]` is
  the program name).
- **`envp`** is the environment as a `char **` — the shell converts its internal
  env list back to this array for the child.
- **execve only returns on failure.** If it returns, the program couldn't be run;
  the child prints the error and exits with the right code:

```
   command not found / not in PATH  -> exit 127
   found but not executable / dir   -> exit 126
   redirection or env failure        -> exit 1
```

(minishell reads `errno` after a failed `execve` to distinguish "no such file"
(127) from "permission denied / is a directory" (126), matching bash.)

---

## Part 3: Redirections — Rewiring with dup2

A redirection changes where a command's standard fds point. The tool is **`dup2`**:

```c
dup2(fd, STDIN_FILENO);    // make fd 0 (stdin) refer to whatever fd refers to
```

`dup2(src, dst)` makes `dst` a copy of `src` (closing `dst`'s old meaning first).
So to do `cmd < file`:

```c
int f = open(file, O_RDONLY);
dup2(f, STDIN_FILENO);     // now reading stdin reads from `file`
close(f);                  // the original fd is no longer needed
```

The four redirection types map to opens + a `dup2` onto the right standard fd:

| Redir | open flags | dup2 onto |
|---|---|---|
| `< file` | `O_RDONLY` | STDIN (0) |
| `> file` | `O_WRONLY\|O_CREAT\|O_TRUNC` | STDOUT (1) |
| `>> file` | `O_WRONLY\|O_CREAT\|O_APPEND` | STDOUT (1) |
| `<< delim` | (heredoc pipe read-end) | STDIN (0) |

Redirections are applied **in the child, after fork, before execve** (so they
affect the new program but not the shell), and applied **left to right** — for
`> a > b`, both files are created/truncated but stdout ends up pointing at `b`
(last wins). Each opened fd is `close`d after its `dup2` (the duplicate onto the
standard fd is what's used).

---

## Part 4: Pipes — Connecting Two Commands

A **pipe** is a one-way kernel buffer with two ends:

```c
int fds[2];
pipe(fds);     // fds[0] = read end, fds[1] = write end
```

Anything written to `fds[1]` can be read from `fds[0]`. To run `cmd1 | cmd2`,
connect cmd1's stdout to the write end and cmd2's stdin to the read end:

```
   cmd1: dup2(fds[1], STDOUT)   // cmd1 writes -> pipe
   cmd2: dup2(fds[0], STDIN)    // cmd2 reads  <- pipe

   cmd1 ==stdout==> [ pipe ] ==stdin==> cmd2
```

The **fd discipline** is the part that trips everyone up: *every process must
close every pipe end it isn't using*. If any process keeps the write end open, the
reader never sees EOF and hangs forever waiting for more data. So:

```
   for each stage:
     fork
     child: dup2 the right ends onto stdin/stdout, then CLOSE all pipe fds
     parent: CLOSE the ends it handed to the child; keep only what the next
             stage needs (the current pipe's read end becomes the next prev_read)
   parent: after forking all stages, close the last fd, waitpid all children
```

For an N-stage pipeline the parent creates pipes one at a time, forking each stage
with the previous pipe's read end as its stdin and a fresh pipe's write end as its
stdout, closing aggressively at every step. The pipeline's exit status is the
**last** stage's status (bash convention).

```
   cat f | grep x | wc -l
     |        |       |
     +--pipe--+       |
              +--pipe-+
   $? = wc's exit status (the last stage)
```

---

## Part 5: Builtins — Why Some Run in the Parent

Builtins (`cd`, `export`, `unset`, `exit`, `echo`, `pwd`, `env`) are functions
inside the shell, not external programs. A crucial distinction:

```
   cd /tmp           must run in the PARENT (it changes the shell's own cwd)
   export X=1        must run in the PARENT (it changes the shell's own env)
   exit              must run in the PARENT (it must terminate the shell)
```

If `cd` ran in a forked child, the child's directory would change and then the
child would exit — the shell's directory would be unchanged. Useless. So:

- A **single builtin** (not in a pipeline) runs **in the parent**, with a
  save/restore dance around its redirections: dup the real stdin/stdout aside,
  apply the redirs, run the builtin, then restore — so `pwd > file` doesn't leave
  the shell's stdout pointing at `file` afterward.
- A builtin **inside a pipeline** runs in its forked child like any stage (its
  stdin/stdout are pipe ends anyway, and any state change it makes is irrelevant
  because the child exits) — so `export X=1 | cat` does *not* change the parent's
  env, exactly as in bash.

```
   single builtin:  save stdfds -> apply redirs -> run in PARENT -> restore stdfds
   builtin in pipe: runs in the CHILD (state changes die with the child)
   single external: fork -> child applies redirs + execve -> parent waitpid
   multi-stage:     fork every stage, wire pipes, waitpid all
```

---

## Part 6: Exit Status

`waitpid` fills a status word the shell decodes into `$?`:

```c
if (WIFEXITED(status))    code = WEXITSTATUS(status);   // normal exit -> its code
else if (WIFSIGNALED(status)) code = 128 + WTERMSIG(status); // killed -> 128+signal
```

- Normal exit → the program's exit code (0–255).
- Killed by a signal → **128 + signal number** (so Ctrl-C death = 130, since
  SIGINT is 2; SIGQUIT = 131). This is the bash convention, and it's why pressing
  Ctrl-C on a running command leaves `$?` at 130.

The decoded value updates `$?`, which the expander then uses for the next command.

---

## Part 7: Quick Reference

| Topic | Detail |
|---|---|
| fork/exec model | `fork()` copies the process; `execve()` replaces the child's image; parent `waitpid()`s (fork first — exec replaces the caller, don't replace the shell) |
| `execve(path,argv,envp)` | path = full path (`$PATH` search for bare names; `/` = direct); returns **only** on failure: 127 not found, 126 not executable |
| redirections (`dup2`) | open the file, `dup2` onto STDIN(0)/STDOUT(1), close original |
| `< / > / >> / <<` | RDONLY / WRONLY\|CREAT\|TRUNC / WRONLY\|CREAT\|APPEND / heredoc |
| applied | in the child, after fork, before execve; left-to-right (last wins) |
| pipes | `pipe(fds)`: `fds[0]` read, `fds[1]` write |
| wire | cmd1 `dup2(fds[1],STDOUT)`; cmd2 `dup2(fds[0],STDIN)` |
| discipline | **every** process closes **every** pipe end it isn't using (leftover write end → reader never gets EOF → hang) |
| pipeline status | = the **last** stage's exit status |
| single builtin (cd/export/exit…) | runs in the **parent** (changes the shell's own state); save/restore stdfds around redirs |
| builtin in a pipe | runs in the **child** (its state changes die with it) |
| exit → `$?` (WIFEXITED) | `WEXITSTATUS` (0..255) |
| exit → `$?` (WIFSIGNALED) | `128 + signal` (Ctrl-C = 130, SIGQUIT = 131) |
