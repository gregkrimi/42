/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_interactive_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  signals_interactive.c — handlers for the interactive prompt and for
**                          the parent's "wait on child" phase
** ============================================================================
**
**  Two modes live here; a third (heredoc) lives in signals_heredoc.c.
**
**     INTERACTIVE  installed while readline is showing the prompt.
**                  SIGINT  -> handle_sigint: newline + redraw prompt.
**                  SIGQUIT -> SIG_IGN.
**                  Set by signals_setup_interactive.
**
**     WAITING      installed while the parent waitpid's on a child.
**                  Both SIGINT and SIGQUIT  -> SIG_IGN.
**                  Set by signals_set_waiting.
**
**  g_signal LIVES HERE
**  The single permitted global variable. Declared `extern` in minishell.h
**  and defined here as `volatile sig_atomic_t`:
**    volatile     The compiler must not cache or reorder accesses, since
**                 the value can change asynchronously inside a handler.
**    sig_atomic_t An integer type guaranteed by C standard to be readable
**                 and writable atomically with respect to signals — no
**                 partial-store risk like a `long` on a 32-bit system.
**
**  WHY sigaction AND NOT signal()
**  signal()'s behaviour on signal delivery (reset to SIG_DFL, restart of
**  syscalls) varies between BSD and SysV. sigaction() makes the contract
**  explicit: with sa_flags = 0 we get NO SA_RESTART, so interrupted
**  syscalls return -1 with errno = EINTR — exactly what we want, because
**  the heredoc-cancel logic relies on read() returning instead of being
**  silently retried.
**
**  ABOUT THE HANDLE_SIGINT BODY
**  This handler runs in async context. The functions we call must be
**  async-signal-safe. write() is. rl_replace_line / rl_on_new_line /
**  rl_redisplay are technically NOT in POSIX's safe list — but readline
**  documents their use from signal handlers, and the pattern is the
**  conventional one for shells using libreadline. The visible effect:
**  "^C" from the terminal echo, then our "\n", then a fresh empty prompt.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  g_signal — the only global. Set by handlers, read by the main loop.
**
**  Used as a single-bit signal-pending flag. Zero means "no signal seen
**  since last clear"; SIGINT means "interrupt was raised". After reading,
**  the main loop (shell_loop) clears it back to zero.
** ----------------------------------------------------------------------------
*/
volatile sig_atomic_t	g_signal = 0;

/*
** ----------------------------------------------------------------------------
**  handle_sigint — the interactive prompt's SIGINT handler.
**
**    sig  Signal number (always SIGINT here). Stored into g_signal so the
**         main loop can see "an interrupt happened" after readline returns.
**
**  Effects in order:
**    1. g_signal = sig
**       Tell the main loop. Used in shell_loop to set $? = 130.
**    2. write(STDOUT_FILENO, "\n", 1)
**       Push the cursor to a new line. The terminal already echoed "^C"
**       (kernel-level echo of the control character); without our "\n"
**       the next prompt would sit on the same line as "^C".
**    3. rl_replace_line("", 0)
**       Tell readline the current input buffer is now empty (it was
**       whatever the user had typed before Ctrl-C). The second arg is
**       a flag about how to handle the undo list; 0 means "don't push".
**    4. rl_on_new_line()
**       Tell readline the cursor is on a new line so it can update its
**       internal column tracking.
**    5. rl_redisplay()
**       Repaint the prompt on the current (post-newline) line.
**
**  We do NOT use longjmp out of the handler; we let readline return
**  normally. Combined with rl_catch_signals's default behaviour,
**  readline returns an empty string (or whatever buffer was current).
**  The main loop sees g_signal == SIGINT and treats it as a cancel.
** ----------------------------------------------------------------------------
*/
static void	handle_sigint(int sig)
{
	g_signal = sig;
	write(STDOUT_FILENO, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

/*
** ----------------------------------------------------------------------------
**  term_disable_ctrl_echo — stop the terminal echoing control chars as "^C".
**
**  WHY THIS EXISTS
**  When Ctrl-C is pressed the terminal's line discipline echoes the
**  keystroke. With the ECHOCTL flag set (the default), control characters
**  print in caret notation — so SIGINT shows up as a literal "^C" before
**  our handler's "\n". Bash clears ECHOCTL while its prompt is active, so
**  only the newline is seen. We do the same to match bash exactly.
**
**  WHEN IT RUNS
**  Called at the top of signals_setup_interactive (so it is reapplied
**  before every readline) and inside signals_set_heredoc (so the heredoc
**  read() loop is also clean). readline's own terminal prep copies the
**  CURRENT termios — which now has ECHOCTL cleared — and preserves that
**  bit, so the suppression holds for both the prompt and the heredoc.
**
**  tcgetattr can fail when stdin is not a tty (e.g. the shell is fed a
**  script via a pipe); in that case there is no "^C" to suppress anyway,
**  so we just return without touching anything.
**
**  We deliberately do NOT save/restore the original termios: leaving
**  ECHOCTL cleared on exit is harmless, since the launching shell re-preps
**  the terminal on its next prompt. Saving it would require a second global
**  (only g_signal is permitted) or threading state we don't otherwise need.
** ----------------------------------------------------------------------------
*/
void	term_disable_ctrl_echo(void)
{
	struct termios	term;

	if (tcgetattr(STDIN_FILENO, &term) == -1)
		return ;
	term.c_lflag &= ~ECHOCTL;
	tcsetattr(STDIN_FILENO, TCSANOW, &term);
}

/*
** ----------------------------------------------------------------------------
**  signals_setup_interactive — install the interactive-mode handlers.
**
**  Called:
**    - Once at startup, in main(), so the very first readline call
**      already has them active.
**    - At the top of every shell_loop iteration, so any deeper layer
**      that swapped handlers (waiting / heredoc) gets reset.
**
**  Two sigaction structs (sa_int, sa_quit) because they install different
**  handlers (real one for SIGINT, SIG_IGN for SIGQUIT). We could reuse
**  one struct and rewrite sa_handler between calls, but using two makes
**  the intent visible at a glance.
**
**  For each struct:
**    sa_handler   The function (or SIG_IGN/SIG_DFL).
**    sa_mask      Signals to block DURING the handler. We use an empty
**                 set — we don't want extra blocking; if another signal
**                 arrives while we're handling SIGINT, it can interrupt
**                 us. (The handler is short and non-blocking, so this
**                 is safe.)
**    sa_flags     0 — explicitly no SA_RESTART. We WANT interrupted
**                 syscalls to return EINTR so the heredoc-cancel logic
**                 (in executor_heredoc.c) can detect the cancel.
**
**  Third arg to sigaction (oldact) is NULL — we don't need to save the
**  previous action.
** ----------------------------------------------------------------------------
*/
void	signals_setup_interactive(void)
{
	struct sigaction	sa_int;
	struct sigaction	sa_quit;

	term_disable_ctrl_echo();
	sa_int.sa_handler = handle_sigint;
	sigemptyset(&sa_int.sa_mask);
	sa_int.sa_flags = 0;
	sigaction(SIGINT, &sa_int, NULL);
	sa_quit.sa_handler = SIG_IGN;
	sigemptyset(&sa_quit.sa_mask);
	sa_quit.sa_flags = 0;
	sigaction(SIGQUIT, &sa_quit, NULL);
}

/*
** ----------------------------------------------------------------------------
**  signals_set_waiting — install SIG_IGN for both SIGINT and SIGQUIT.
**
**  Called by run_external and run_pipeline just before fork (or at
**  least, just before the parent enters its waitpid loop). Reasons:
**
**    - The CHILD has already reset SIGINT/SIGQUIT to SIG_DFL via
**      setup_child_signals, so Ctrl-C kills the child (it'll come back
**      as WIFSIGNALED in wstatus).
**    - The PARENT must not run handle_sigint here, because the
**      rl_redisplay call would fire without a live readline session —
**      writing escape sequences to a terminal that doesn't expect them.
**
**  One sigaction struct reused for both signals — both go to SIG_IGN with
**  identical settings. The mask is empty and flags zero, same as the
**  interactive setup.
** ----------------------------------------------------------------------------
*/
void	signals_set_waiting(void)
{
	struct sigaction	sa;

	sa.sa_handler = SIG_IGN;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGQUIT, &sa, NULL);
}
