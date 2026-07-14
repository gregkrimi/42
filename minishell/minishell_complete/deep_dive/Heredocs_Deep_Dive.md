# Heredocs (`<< delimiter`) — Deep Dive

A heredoc lets you feed a block of inline text to a command's stdin until a
delimiter line. It looks simple but touches several subsystems: reading input,
optional expansion, a kernel pipe used as a buffer, the stdin save/restore dance,
Ctrl-C cancellation, and fd lifetime. This note walks through all of it.

---

## Part 1: What a Heredoc Is

```
   cat << EOF
   hello $USER
   bye
   EOF
```

`<< EOF` says: "read the following lines as `cat`'s standard input, stopping at a
line that is exactly `EOF`." The delimiter line itself is not part of the input.
So `cat` receives `hello brain\nbye\n`.

A heredoc is a kind of input redirection — but instead of a file, the "file" is
text typed (or scripted) inline.

---

## Part 2: The Plan — a Pipe as a Buffer

The shell needs to turn the typed body into something a command can read as stdin.
The elegant trick: a **kernel pipe**. Write the body into the pipe's write end,
close it, and hand the **read end** to the command as its stdin.

```
   1. pipe(fds)                          create a buffer with two ends
   2. read body lines, write them to fds[1] (the write end)
   3. close fds[1]                        so the reader will see EOF after the body
   4. the command's stdin = fds[0]        (dup2 fds[0] onto STDIN later)
```

Why a pipe and not a temp file? No filesystem cleanup, no name collisions, and the
read end behaves exactly like any other stdin (the command reads until EOF). The
read-end fd is stored on the redirection (`r->fd`) and applied as stdin when the
command runs (see the executor / fd deep dives).

```mermaid
flowchart LR
    B["heredoc body lines"] -->|write| W["pipe write end fds[1]"]
    W --> PIPE[[kernel pipe buffer]]
    PIPE --> R["pipe read end fds[0]"]
    R -->|dup2 onto stdin| CMD["command's stdin"]
    W -.close after body.-> EOF["reader sees EOF<br/>after the body"]
```

---

## Part 3: Collect Heredocs BEFORE Running Anything

A pipeline's heredocs are all read **up front**, before any command in the
pipeline executes. Reasons:

- If the user **Ctrl-C**'s during heredoc entry, *no* command should run — the
  whole line is cancelled with `$? = 130`.
- All body pipes must be ready before the shell forks the pipeline stages, so each
  child inherits the fds it needs.
- The order of heredocs across the pipeline matches source order (left to right),
  like bash.

So `preprocess_heredocs` walks every command's redirs and reads each `<< delim`
body into a pipe, *then* the executor runs the pipeline.

---

## Part 4: Reading the Body (and Why Not readline)

Each body line is read until it matches the delimiter exactly:

```
   loop:
     read one line
     if the line equals the delimiter  -> stop (delimiter consumed, not stored)
     otherwise -> (optionally expand it), write it + '\n' to the pipe
   on EOF (Ctrl-D) -> stop too (bash warns "delimited by EOF"; we just end)
```

minishell reads heredoc lines with a plain `read()` loop, **not** `readline`. The
reason is Ctrl-C handling: between commands the terminal is in canonical mode, so a
plain `read()` gives whole lines, the kernel echoes typing, and Ctrl-C raises
SIGINT cleanly — without disturbing readline's internal display state (which, if
interrupted, makes the *next* prompt misbehave). Using `read()` keeps the prompt
clean after a heredoc.

---

## Part 5: Expansion Inside the Body

Heredoc body lines expand `$variables` — **unless the delimiter was quoted**:

```
   cat << EOF        ->  $USER expands     (unquoted delimiter)
   $USER
   EOF

   cat << "EOF"      ->  $USER stays literal (quoted delimiter)
   $USER
   EOF
```

So the parser records whether the delimiter token was quoted, and the heredoc
reader applies variable expansion to each body line only when it wasn't. (Quotes
*within* a body line are not special — only the delimiter's quoting matters, and
only for the expand/don't-expand decision.)

---

## Part 6: The stdin Save/Restore Dance

Reading the heredoc body consumes the shell's real stdin, and the Ctrl-C handler
during heredoc collection may disturb it. To keep the shell's stdin intact for the
next prompt, `preprocess_heredocs` brackets the reading with a save/restore:

```c
saved_stdin = dup(STDIN_FILENO);     // 1. back up the real stdin
signals_set_heredoc();               // 2. arm the heredoc Ctrl-C handler
... read all the heredoc bodies ...  // 3. (may be cancelled by Ctrl-C)
signals_setup_interactive();         // 4. restore the normal prompt handler
dup2(saved_stdin, STDIN_FILENO);     // 5. restore stdin from the backup
close(saved_stdin);                  // 6. release the backup
```

`dup` makes a backup fd pointing at the same stdin; after collection, `dup2`
restores it. This guarantees the REPL's stdin is exactly as it was, no matter what
happened during heredoc entry.

---

## Part 7: Ctrl-C Cancellation

If the user presses Ctrl-C while typing a heredoc body, the *entire command* is
aborted — bash sets `$? = 130` and runs nothing. minishell's heredoc SIGINT
handler sets a global flag; because the handler is installed **without
`SA_RESTART`**, the blocked `read()` returns immediately with `EINTR`, the read
loop sees the flag and bails, and `preprocess_heredocs` returns a cancel result.
The executor then returns 130 and runs no command. Any heredoc pipes already
opened for earlier redirs are closed during cleanup, so the cancel leaks nothing.

```
   typing body ... [Ctrl-C]
     -> SIGINT handler sets g_signal, read() returns EINTR
     -> heredoc loop aborts, preprocess returns cancel
     -> execute returns 130, NO command runs
     -> any partial heredoc fds are closed in cleanup
```

---

## Part 8: fd Lifetime — the Subtle Part

Each heredoc opens a pipe, and that read-end fd must be closed **exactly once**.
The lifecycle:

- Opened in `preprocess_heredocs` (in the parent), stored in `r->fd`.
- In the command's child, `apply_redirs` `dup2`s `r->fd` onto stdin, then closes
  `r->fd` and marks it `-1`.
- The **parent** still holds its copy of `r->fd` open during the run; it's closed
  later by `cmd_free_list` / `redir_free_list` (which closes any `fd >= 0`).

This is where a real bug lived: in the bonus, a heredoc fd held by the parent could
be inherited by a *later, unrelated* exec'd command (across `&&`/`||` or into a
subshell) and leak into it. The fix closes the **whole parse tree's** heredoc fds
before every `execve`, not just the current pipeline's. See the file-descriptor
deep dive for the full story.

---

## Part 9: Multiple Heredocs

`cat << A << B` is legal — bash reads both bodies, but only the **last** one is the
command's actual stdin (each `<<` redirects stdin, and last wins, like file
redirections). The shell still reads *both* bodies in order (side effects matter),
opening a pipe for each; `apply_redirs` dup2's them onto stdin in turn, so the last
delimiter's body is what `cat` ends up reading. The earlier pipe's fd is closed
normally.

---

## Part 10: Quick Reference

| Topic | Detail |
|---|---|
| what | `<< delim`: feed inline lines to stdin until a `delim` line (delimiter consumed, not part of input) |
| buffer mechanism | a kernel pipe: write body to `fds[1]`, close it, command's stdin = `fds[0]` (reads until EOF). No temp file |
| when collected | **before** the pipeline runs (Ctrl-C cancels cleanly; children inherit ready fds); left-to-right |
| reading | plain `read()` loop, **not** readline (keeps the next prompt clean, lets Ctrl-C interrupt via EINTR) |
| stop conditions | `line == delimiter` (stop) \| EOF/Ctrl-D (stop) |
| expansion | body expands `$vars` **unless** the delimiter was quoted (`<< EOF` expands; `<< "EOF"` literal) |
| stdin save/restore | `dup(STDIN)` before; `dup2` it back + close after → prompt's stdin survives |
| Ctrl-C cancel | handler (no `SA_RESTART`) → `read()` EINTR → abort → `$?=130`, run nothing, close opened heredoc fds |
| fd lifetime | opened in parent (`r->fd`); child `dup2`s onto stdin + closes + sets `-1`; parent's copy closed by `cmd_free_list` (fd ≥ 0) |
| multiple heredocs | all bodies read in order; **last** one is the actual stdin |
