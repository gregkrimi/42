/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_heredoc.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  signals_heredoc.c — Ctrl-C handler used during heredoc body input
** ============================================================================
**
**  When `cat << EOF` is typed and the shell prompts for body lines with
**  "> ", a Ctrl-C should ABORT the entire command — not just clear the
**  current line like the main prompt does. Bash sets $? to 130 and
**  discards the partial body.
**
**  HOW THE HEREDOC IS READ (AND WHY)
**  The body is collected with a plain read() loop (read_heredoc_line in
**  executor_heredoc_read.c), NOT with readline. Between commands the
**  terminal is in ordinary canonical mode, so read() gives us whole
**  lines, the kernel echoes typing, and Ctrl-C raises SIGINT normally.
**
**  HOW CTRL-C ABORTS
**    1. This handler sets g_signal = SIGINT and writes a "\n".
**    2. Because it is installed WITHOUT SA_RESTART, the blocking read()
**       in read_heredoc_line returns -1 with errno EINTR immediately.
**    3. read_heredoc_line returns NULL; the heredoc loop checks g_signal,
**       sees SIGINT, and returns -1 to abort the whole command.
**
**  No fd is closed and readline is never entered, so nothing about the
**  main prompt's state is disturbed. (preprocess_heredocs still backs up
**  and restores stdin with dup/dup2 around the loop, which is harmless
**  and keeps the surrounding redirection bookkeeping uniform.)
**
**  ASYNC-SIGNAL-SAFETY
**  The handler calls only write() and stores to a volatile sig_atomic_t,
**  both on POSIX's signal-safe list. No malloc, stdio, or readline calls.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  heredoc_sigint_handler — abort the heredoc body collection.
**
**    sig  The signal number (always SIGINT here). Stored into g_signal
**         so the heredoc loop can tell a Ctrl-C cancel apart from a
**         Ctrl-D / EOF (read_heredoc_line returns NULL for both; only
**         Ctrl-C sets g_signal to SIGINT).
**
**  Effects in order:
**    1. g_signal = sig — the cancel flag the heredoc loop checks.
**    2. write(STDOUT_FILENO, "\n", 1) — the terminal already echoed
**       "^C"; this drops to a fresh line so the next prompt is clean.
**
**  We do NOT close stdin or touch readline here. The heredoc body is read
**  with a plain read() loop (see read_heredoc_line), and because this
**  handler is installed WITHOUT SA_RESTART, that read() returns -1/EINTR
**  the instant SIGINT arrives — which is all we need to bail out. Keeping
**  stdin open means readline's internal state is never disturbed, so the
**  prompt after a cancelled heredoc no longer doubles its newline.
**
**  Async-signal-safety: only write() and a store to a volatile
**  sig_atomic_t — both on POSIX's safe list. No malloc, stdio, or
**  readline calls.
** ----------------------------------------------------------------------------
*/
static void	heredoc_sigint_handler(int sig)
{
	g_signal = sig;
	write(STDOUT_FILENO, "\n", 1);
}

/*
** ----------------------------------------------------------------------------
**  signals_set_heredoc — install the heredoc-cancel handler for SIGINT.
**
**  Called by preprocess_heredocs in executor_heredoc.c, BEFORE its
**  readline loop and AFTER backing up stdin via dup. After the loop
**  (cancelled or not), preprocess_heredocs calls signals_setup_interactive
**  to swap the handler back.
**
**  SIGQUIT is NOT touched here — it remains whatever the interactive
**  setup left it as (SIG_IGN). Bash also ignores Ctrl-\ during heredoc.
**
**  One sigaction struct, single signal, empty mask, no SA_RESTART. Same
**  shape as the other setups for visual consistency.
** ----------------------------------------------------------------------------
*/
void	signals_set_heredoc(void)
{
	struct sigaction	sa;

	term_disable_ctrl_echo();
	sa.sa_handler = heredoc_sigint_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
}
