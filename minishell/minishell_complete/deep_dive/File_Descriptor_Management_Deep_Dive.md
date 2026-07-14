# File Descriptor Management — Deep Dive

A shell is, underneath, a file-descriptor juggling act: it opens files, makes
pipes, duplicates fds onto stdin/stdout, hands copies to children, and must close
every one exactly once or it leaks (or hangs). This note covers what an fd is, the
open/dup2/close lifecycle, how fork copies fds, the two failure modes (leaks and
pipe hangs), how to find them with valgrind `--track-fds`, and a real inherited-fd
bug this project had and fixed.

---

## Part 1: What a File Descriptor Is

A **file descriptor** (fd) is a small non-negative integer that names an open
"file" — a real file, a pipe, a terminal, a socket. The kernel keeps a per-process
table mapping each fd to an underlying open-file object. Three are open by default:

```
   fd 0  stdin    (input)
   fd 1  stdout   (output)
   fd 2  stderr   (errors)
```

Every `open`, `pipe`, or `dup` returns a new fd (the lowest unused number). Every
fd must eventually be `close`d. The shell's whole I/O behaviour — redirections,
pipes, heredocs — is manipulation of this table.

```
   process fd table
   0 -> terminal (stdin)
   1 -> terminal (stdout)
   2 -> terminal (stderr)
   3 -> out.txt        (after open("out.txt"))
   4 -> pipe read end  (after pipe())
   ...
```

---

## Part 2: The Lifecycle — open / dup2 / close

A redirection is three fd operations:

```c
int f = open("out.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644);  // f is a new fd, say 3
dup2(f, STDOUT_FILENO);   // make fd 1 (stdout) point where fd 3 points
close(f);                 // we no longer need the original fd 3
```

- **`open`** returns a fresh fd for the file.
- **`dup2(src, dst)`** makes `dst` a *copy* of `src` — `dst` now refers to the same
  open file, and `dst`'s previous meaning is closed automatically. After this, fd 1
  writes to `out.txt`.
- **`close(f)`** releases the now-redundant original fd. The duplicate (fd 1) keeps
  the file open; `f` was only needed to set it up.

The key mental model: **`dup2` aims an existing standard fd at a new target; the
original fd from `open`/`pipe` is then closed because the standard fd is the one
the program uses.**

---

## Part 3: fork Copies the fd Table

When the shell `fork`s, the child gets a **copy of the parent's entire fd table** —
every open fd is now open in *both* processes, referring to the same underlying
files/pipes. This is what makes pipes work (the child inherits the pipe ends) but
also what makes leaks dangerous (an fd the parent forgot about is now open in every
child too).

```mermaid
flowchart LR
    subgraph P["parent fd table"]
        P3["3 → out.txt"]
        P4["4 → pipe write end"]
    end
    subgraph C["child fd table (a copy)"]
        C3["3 → out.txt"]
        C4["4 → pipe write end"]
    end
    P3 -.fork copies.-> C3
    P4 -.fork copies.-> C4
    C3 --> F["same underlying file"]
    P3 --> F
    C4 --> PP["same pipe!"]
    P4 --> PP
```

The consequence drives the whole discipline: **after fork, every process must
close the fds it doesn't need** — because an open fd in any process keeps the
underlying object alive.

---

## Part 4: Failure Mode 1 — the Pipe Hang

A pipe's read end returns EOF only when **all** copies of its write end are closed.
If any process — including the parent — keeps a write end open, the reader blocks
forever waiting for more data.

```
   cat | wc
   parent makes a pipe, forks both stages.
   If the parent does NOT close the pipe's write end after handing it to cat:
     -> wc's read end never sees EOF (the parent still holds a writer)
     -> wc hangs forever, the shell hangs
```

The fix is the **close-everything-you-don't-use** rule applied rigorously:

```
   each child: dup2 the ends it needs onto stdin/stdout, then close ALL pipe fds
   parent:     after each fork, close the ends it handed to the child;
               keep only the read end needed by the NEXT stage
```

A hang in a pipeline is almost always a missing `close` of a write end somewhere.

---

## Part 5: Failure Mode 2 — the fd Leak

The other failure is subtler and doesn't hang — it just **leaks fds**. Every
unclosed fd occupies a table slot; a shell that leaks one per command eventually
hits the per-process fd limit and `open`/`pipe` start failing. Even short of that,
it's a bug a grader checks for.

The classic leak: opening a file or pipe and forgetting to close the original after
`dup2`. The shell must pair every `open`/`pipe`/`dup` with a `close` on every path —
including error paths (if `dup2` fails, close the fd you opened before returning).

---

## Part 6: Finding Leaks with valgrind --track-fds

valgrind can track file descriptors, not just memory:

```bash
valgrind --leak-check=full --track-fds=yes --trace-children=yes \
         --suppressions=supp.supp ./minishell
```

- **`--track-fds=yes`** reports fds still open at exit. The summary line
  `FILE DESCRIPTORS: N open (M std)` means N fds open, M of which are the standard
  0/1/2. If `N > M`, you've leaked `N - M` non-standard fds.
- **`--trace-children=yes`** follows `fork`/`execve` into child processes — essential
  for a shell, since most fd action happens in children. A leaked fd inherited into
  an exec'd program shows as `Open file descriptor N: <inherited from parent>`.
- **`--suppressions=supp.supp`** silences readline's known internal allocations so
  real issues stand out.

A clean run shows every process at `N open (N std)` (only 0/1/2) and no
`inherited from parent` lines.

---

## Part 7: A Real Bug — Heredoc fds Inherited Across Commands

This project had a genuine inherited-fd leak (in the bonus), worth studying because
it shows how fork + the fd table conspire.

**Setup.** A heredoc opens a pipe; the read-end fd is stored on the redirection
(`r->fd`) in the **parent**. The parent keeps it open until `cmd_free_list` frees
the command at end of line.

**The leak.** Within a single line, the parent's heredoc fd stays open while *other*
commands in that same line run. If a later command `execve`s — across `&&`/`||`, or
inside a subshell — its child inherited the parent's still-open heredoc fd, and
since `execve` replaces the process without closing it, the fd **leaked into the
executed program**:

```
   cat << A && /bin/echo hi
     heredoc A's read end is open in the parent (freed only at end of line)
     /bin/echo's child inherits it -> execve -> leaks into /bin/echo
   valgrind: Open file descriptor N: <inherited from parent>
```

**Root cause.** Before `execve`, the child closed only the *current pipeline's*
heredoc fds (`shell->cmds`). But `shell->cmds` is overwritten by each nested
`execute_pipeline`, so heredoc fds from an *enclosing* pipeline or an *earlier*
`&&`/`||` branch were missed.

**The fix.** Close the heredoc fds of the **entire parse tree** before every
`execve`, not just the current pipeline. A recursive walk over the AST
(`close_tree_heredoc_fds(shell->tree)`) closes every heredoc fd the process
inherited, regardless of which pipeline or branch opened it. (The standard fix in
real shells — `O_CLOEXEC`, which auto-closes fds on exec — isn't available here
because 42 forbids `fcntl`/`pipe2`, so the fds must be closed explicitly.)

The general lesson: **a heredoc/pipe fd held by the parent is inherited by *every*
later child; before `execve`, a child must close every internal fd it doesn't
need, across the whole command structure — not just its own stage.**

---

## Part 8: The Save/Restore Pattern (parent-side builtins)

When a builtin runs **in the parent** with a redirection (e.g. `pwd > out`), the
shell can't just `dup2` `out` onto stdout — that would leave the *shell's* stdout
pointing at `out` forever. So it backs up and restores:

```c
int saved_out = dup(STDOUT_FILENO);   // back up real stdout
dup2(file_fd, STDOUT_FILENO);         // redirect
run_builtin();
dup2(saved_out, STDOUT_FILENO);       // restore real stdout
close(saved_out);                     // release the backup
```

`dup` makes a spare fd pointing at the real stdout; after the builtin, `dup2`
restores it and the spare is closed. The same dance protects stdin. This is the fd
equivalent of "save the old value, change it, put it back."

---

## Part 9: Quick Reference

| Topic | Detail |
|---|---|
| file descriptor | small int naming an open file/pipe/terminal; 0/1/2 = std |
| open / pipe / dup | each returns a **new** fd (lowest free); every fd needs a close |
| `dup2(src, dst)` | `dst` becomes a copy of `src` (dst's old meaning auto-closed); then close the original `src` fd |
| fork | **copies** the whole fd table → an fd is open in both processes |
| failure: pipe hang | read end gets EOF only when **all** write ends close; a leftover write end → reader hangs. Fix: each child closes all pipe fds after dup2; parent closes ends it handed off |
| failure: fd leak | forgot to close after dup2 / on an error path → table fills; graders check for it |
| `--track-fds=yes` | reports "N open (M std)"; N>M = leaked fds |
| `--trace-children=yes` | follows fork/exec; "inherited from parent" = leak |
| `--suppressions=…` | hides readline's known internals |
| real bug (bonus) | parent's heredoc fd inherited by a **later** exec'd command (across `&&`/`\|\|` or into a subshell) → leaked into the program |
| cause | closed only `shell->cmds` (innermost pipeline), not the rest |
| fix | close the **whole tree's** heredoc fds before execve (no `O_CLOEXEC`: `fcntl`/`pipe2` forbidden → close explicitly) |
| parent-side builtin redirs | `dup()` stdout/stdin aside → apply redirs → run → `dup2` back + close backups |
