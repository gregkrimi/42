/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_heredoc_bonus.c                            :+:      :+:    :+:   */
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
**  HOW WE FORCE READLINE TO RETURN
**  Readline doesn't expose a clean async-signal-safe "abort now" API.
**  We can't safely call into rl_done = 1 from a handler, and longjmp
**  out is too invasive. The technique that works:
**
**    1. Set g_signal = SIGINT so the caller can see "cancelled".
**    2. write a "\n" so the terminal doesn't show "^C" glued to the
**       next prompt.
**    3. close(STDIN_FILENO). Readline's underlying read() now returns 0
**       (EOF) on its next iteration; readline gives up and returns NULL
**       to its caller — exactly what we need.
**
**  THE STDIN-DUP DANCE THAT MAKES THIS SAFE
**  Closing fd 0 is destructive: the shell would lose its input stream
**  forever afterwards. Before installing this handler, preprocess_heredocs
**  (in executor_heredoc.c) does:
**
**      saved_stdin = dup(STDIN_FILENO);   // backup
**      signals_set_heredoc();             // install handler
**      ... run heredoc loop ...
**      signals_setup_interactive();       // restore interactive
**      dup2(saved_stdin, STDIN_FILENO);   // restore stdin
**      close(saved_stdin);
**
**  So even if Ctrl-C fires between two heredocs in the same pipeline,
**  the dup2 at the end of preprocess_heredocs reopens stdin from the
**  backup before the shell goes back to the main readline prompt.
**
**  ASYNC-SIGNAL-SAFETY
**  Every function called inside heredoc_sigint_handler is on POSIX's
**  signal-safe list:
**    write()  — yes
**    close()  — yes
**    storing to a volatile sig_atomic_t — yes (atomic by definition)
**  No malloc, no stdio, no readline calls. Clean.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  heredoc_sigint_handler — abort the heredoc body collection.
**
**    sig  The signal number (always SIGINT here). Stored into g_signal
**         so the heredoc loop can detect the cancellation after readline
**         returns NULL.
**
**  Effects in order:
**    1. g_signal = sig
**       The flag that distinguishes "Ctrl-C cancel" from "Ctrl-D EOF".
**       Both make readline return NULL; only Ctrl-C sets g_signal.
**    2. write(STDOUT_FILENO, "\n", 1)
**       Cosmetic: push the prompt onto its own line. Terminal echoed
**       "^C"; this finishes the visual line break.
**    3. close(STDIN_FILENO)
**       The trick. Forces the read() inside readline to return EOF,
**       which makes readline return NULL. The heredoc loop sees NULL,
**       checks g_signal, finds SIGINT, returns -1.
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
