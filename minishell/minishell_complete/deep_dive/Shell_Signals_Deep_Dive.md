# Signals in the Shell — Deep Dive

A shell must handle Ctrl-C (`SIGINT`) and Ctrl-\ (`SIGQUIT`) *exactly* like bash —
and the correct behaviour changes depending on whether the shell is sitting at its
prompt, collecting a heredoc, or waiting on a running command. This note covers
the three signal "modes," why each behaves as it does, the readline interaction,
the single global the handler may touch, and how a child command's signal death
becomes `$?`.

---

## Part 1: The Two Signals That Matter

```
   SIGINT  (Ctrl-C)   interrupt
   SIGQUIT (Ctrl-\)   quit (default: core dump)
```

bash's behaviour for these is specific and context-dependent, and the project is
graded on matching it. The trick is that the *same* keypress must do *different*
things depending on what the shell is doing — so the shell **swaps signal handlers**
as it changes state.

---

## Part 2: The Three Modes

| Mode | Ctrl-C (SIGINT) | Ctrl-\ (SIGQUIT) |
|---|---|---|
| **1. interactive** (at the prompt) | new prompt on a fresh line; current input discarded | ignored |
| **2. heredoc** (reading body) | cancel the heredoc, `$?=130` | ignored |
| **3. waiting** (child running) | forwarded to child: child dies, shell prints a newline; shell does **not** die | forwarded to child: may core-dump; shell does **not** die |

The shell installs the right handlers for each phase and switches between them:
interactive handlers while prompting, heredoc handlers during heredoc collection,
"waiting/ignore" handlers while a command runs.

---

## Part 3: Mode 1 — Interactive (at the prompt)

At the prompt, Ctrl-C should abandon the half-typed line and give a fresh prompt,
*without killing the shell*; Ctrl-\ should do nothing.

```
   minishell$ some half-typed comm^C
   minishell$            <- new prompt, blank line, shell still alive
```

The SIGINT handler must cooperate with **readline**, which owns the input line.
The handler:

```c
void handle_sigint(int sig) {
    (void)sig;
    write(1, "\n", 1);              // move to a new line
    rl_on_new_line();               // tell readline we're on a new line
    rl_replace_line("", 0);         // clear readline's current buffer
    rl_redisplay();                 // redraw the (now empty) prompt
}
```

`SIGQUIT` is set to `SIG_IGN` (ignore) in this mode — bash doesn't react to Ctrl-\
at the prompt. The readline calls are what make the prompt redraw correctly; just
printing `\n` would leave readline confused about where the cursor is.

(A subtlety: those `rl_*` functions aren't strictly async-signal-safe, which is why
some implementations instead set a flag in the handler and let an `rl_event_hook`
do the redraw. Either approach must leave readline's state consistent — see
Part 6.)

---

## Part 4: Mode 2 — Heredoc (reading a body)

While collecting a heredoc body, Ctrl-C should cancel the *whole* command (no
command runs, `$? = 130`); Ctrl-\ is ignored. The heredoc handler is minimal:

```c
void heredoc_sigint(int sig) {
    g_signal = sig;             // record that SIGINT happened
    write(1, "\n", 1);
}
```

Installed **without `SA_RESTART`**, so the blocking `read()` in the heredoc loop
returns immediately with `EINTR` instead of resuming. The loop checks `g_signal`,
sees SIGINT, and aborts; `preprocess_heredocs` reports the cancel and the executor
returns 130. (Covered in the heredoc deep dive.) The handler touches only a global
flag and `write` — both signal-safe.

---

## Part 5: Mode 3 — Waiting (a child command is running)

When a command is running, the shell has forked a child and is blocked in
`waitpid`. Here Ctrl-C / Ctrl-\ should go to the **child** (interrupt/kill the
running program), not to the shell.

The clean way: in the parent, set both signals to **`SIG_IGN`** while waiting, and
in the child reset them to **`SIG_DFL`** (default) right after fork. Then:

```
   parent (shell):   ignores SIGINT/SIGQUIT while in waitpid (doesn't die/react)
   child (command):  default handlers -> Ctrl-C kills it, Ctrl-\ core-dumps it
```

Because the child has default handlers, the terminal delivers Ctrl-C to the whole
foreground process group, the child dies, and `waitpid` returns its signal-death
status. The shell stays alive and resumes its prompt. After the child is reaped,
the shell reinstalls the interactive handlers.

```
   sleep 5   [Ctrl-C]
     -> shell is ignoring SIGINT; child has default -> child dies of SIGINT
     -> waitpid returns; shell prints a newline, sets $?=130, prompts again
```

---

## Part 6: The readline Interaction

readline complicates signals because it controls the terminal and its own display
buffer. Two problems and their fixes:

- **Redraw after Ctrl-C.** As in Part 3, the handler must use `rl_on_new_line` /
  `rl_replace_line` / `rl_redisplay` (or a flag + event hook) so readline knows the
  line was cleared and redraws the prompt — otherwise the next keystrokes appear in
  the wrong place.
- **Ctrl-D (EOF) at the prompt.** This isn't a signal — `readline` returns `NULL`.
  The shell treats it as `exit` (prints `exit` and quits), matching bash.
- **The heredoc/readline conflict.** The reason heredocs use a raw `read()` loop
  (not `readline`) is precisely to avoid corrupting readline's display state when
  Ctrl-C interrupts mid-heredoc — keeping the post-heredoc prompt clean.

---

## Part 7: The One Global Variable

Signal handlers can't take arguments or return data, so they communicate with the
rest of the program through a single global. The subject restricts you to **one
global variable**, and it must be used only to store the **signal number**:

```c
volatile sig_atomic_t g_signal;     // the only global allowed
```

- **`volatile`** — the compiler must re-read it from memory each time (a handler
  can change it asynchronously; the optimizer mustn't cache it in a register).
- **`sig_atomic_t`** — a type guaranteed to be read/written in one uninterruptible
  step, so a signal arriving mid-access can't observe a half-written value.
- It holds **only the signal number** (e.g. SIGINT). All other state stays in the
  normal data structures; the handler must not do real work (no parsing, no
  printing structures), only set the flag and maybe `write` a newline.

This is the async-signal-safety discipline applied to the shell: handlers are
tiny, touch one atomic flag, and the main loop does the actual reacting.

---

## Part 8: Signal Death Becomes `$?`

When a child is killed by a signal, that becomes the shell's exit status using the
bash convention (also covered in the executor deep dive):

```c
if (WIFSIGNALED(status))
    code = 128 + WTERMSIG(status);   // Ctrl-C (SIGINT=2) -> 130; SIGQUIT(3) -> 131
```

So after `sleep 5` is Ctrl-C'd, `echo $?` prints `130`. The shell also prints a
newline when a child dies from SIGINT so the next prompt isn't glued to the
terminal's `^C` echo — a small cosmetic detail that matches bash.

---

## Part 9: Quick Reference

| Topic | Detail |
|---|---|
| signals | SIGINT (Ctrl-C), SIGQUIT (Ctrl-\) — match bash exactly |
| approach | **swap** handlers per phase (interactive / heredoc / waiting) |
| mode 1 interactive | Ctrl-C: newline + clear readline buffer + redisplay (shell lives); Ctrl-\ ignored |
| readline redraw | `rl_on_new_line` + `rl_replace_line("",0)` + `rl_redisplay` (or flag + `rl_event_hook`) |
| mode 2 heredoc | Ctrl-C: handler sets `g_signal` + `write "\n"`; **no** `SA_RESTART` → `read()` EINTR → cancel, `$?=130` |
| mode 3 waiting | parent **ignores** both (`SIG_IGN`); child resets to `SIG_DFL` after fork → Ctrl-C kills the child, shell survives |
| readline notes | Ctrl-D returns NULL → treat as `exit`; heredocs use raw `read()` (not readline) to avoid corrupting display |
| the one global | `volatile sig_atomic_t g_signal;` holds **only** the signal number; handler does the minimum (set flag, maybe write a newline) |
| signal death → `$?` | `WIFSIGNALED` → `128 + signal` (Ctrl-C = 130, SIGQUIT = 131) |
