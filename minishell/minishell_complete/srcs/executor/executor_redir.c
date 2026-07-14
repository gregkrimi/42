/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_redir.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  executor_redir.c — APPLY t_redir CHAINS, AND THE SAVE/RESTORE DANCE
** ============================================================================
**
**  Three responsibilities:
**
**    1. open_redir         Translate a t_redir into an open() call with
**                          the right O_* flags. File-redirs only —
**                          heredocs are handled separately.
**
**    2. apply_redirs       The main public entry. Walk a t_redir list
**                          and install each redirection onto STDIN or
**                          STDOUT via dup2.
**
**    3. save_stdfds /
**       restore_stdfds     Used by execute_pipeline's parent-side
**                          builtin path to back up stdin/stdout before
**                          apply_redirs, and restore them afterwards.
**                          Without this, `pwd > log` would point the
**                          shell's stdout at `log` forever.
**
**  THE FOUR REDIRECTION TYPES
**
**     TOK_REDIR_IN      `< file`     open(O_RDONLY) → stdin
**     TOK_REDIR_OUT     `> file`     -> stdout
**                                      flags: O_WRONLY | O_CREAT | O_TRUNC
**     TOK_REDIR_APPEND  `>> file`    -> stdout
**                                      flags: O_WRONLY | O_CREAT | O_APPEND
**     TOK_HEREDOC       `<< delim`   already-opened pipe fd → stdin
**
**  WHY 0644 (rw-r--r--) FOR CREATED FILES
**  Standard bash default. The user's umask further trims this — so
**  on a typical Linux system with umask 022, the actual mode is 644.
**  We don't apply umask ourselves; the kernel does that automatically
**  when O_CREAT creates the file.
**
**  THE HEREDOC fd CONTRACT
**  preprocess_heredocs (in executor_heredoc.c) reads the body and
**  stores the read end of the pipe in r->fd. apply_redirs:
**    1. dup2's r->fd onto STDIN_FILENO (so reads-from-stdin yield
**       the heredoc body).
**    2. close()s r->fd (the original — we're using the duplicate now).
**    3. Sets r->fd = -1 so cmd_free_list's "if (fd >= 0) close" doesn't
**       double-close the (now-stale) fd.
**
**  LAST-WINS SEMANTICS
**  Redirs in source order: `> a > b > c` applies all three in turn.
**  Each dup2 overwrites the previous stdout target. So stdout ends
**  up pointing at `c` — the last redir wins. We do NOT optimise by
**  skipping non-last redirs because the side effects matter: each
**  file gets created/truncated. Matches bash.
** ============================================================================
*/

#include "minishell.h"
#include <fcntl.h>

/*
** ----------------------------------------------------------------------------
**  open_redir — open the file for a file-redirection (NOT heredoc).
**
**    r  The redir. r->type must be REDIR_IN / REDIR_OUT / REDIR_APPEND.
**       Heredocs return -1 from this function but aren't expected to
**       get here.
**
**  Returns the new fd on success, -1 on failure (errno is set by open).
**
**  Flag explanation:
**    O_RDONLY              read-only (for < file)
**    O_WRONLY | O_CREAT
**      | O_TRUNC           write-only, create if missing, truncate
**                          to 0 if existing (for > file)
**    O_WRONLY | O_CREAT
**      | O_APPEND          write-only, create if missing, append-write
**                          (for >> file). Each write() goes to current
**                          end-of-file — concurrent writers don't
**                          clobber each other.
** ----------------------------------------------------------------------------
*/
static int	open_redir(t_redir *r)
{
	if (r->type == TOK_REDIR_IN)
		return (open(r->target, O_RDONLY));
	if (r->type == TOK_REDIR_OUT)
		return (open(r->target, O_WRONLY | O_CREAT | O_TRUNC, 0644));
	if (r->type == TOK_REDIR_APPEND)
		return (open(r->target, O_WRONLY | O_CREAT | O_APPEND, 0644));
	return (-1);
}

/*
** ----------------------------------------------------------------------------
**  apply_one_redir — open and dup2 one FILE redirection.
**
**    r  The redir. Type is one of the three file-redir types.
**
**  Returns 0 on success, -1 on failure (after printing an error).
**
**  Step by step:
**    1. Skip heredocs — they're handled by the heredoc branch in
**       apply_redirs. Return 0 (no-op; apply_redirs handles the dup2
**       separately for heredocs).
**    2. open_redir gets the fd. On failure, print
**         minishell: <filename>: <reason>
**       and return -1.
**    3. Decide target standard fd:
**         REDIR_IN → STDIN_FILENO
**         OUT or APPEND → STDOUT_FILENO
**    4. dup2(fd, target_fd) installs the redirection.
**    5. close fd (we no longer need the original — the duplicate is in
**       place).
**
**  Note: dup2 atomically closes target_fd (if it was open) and
**  installs fd in its slot. So the previous stdin/stdout is gone
**  without an explicit close — for builtin paths, save_stdfds backed
**  it up beforehand so we can restore later.
** ----------------------------------------------------------------------------
*/
static int	apply_one_redir(t_redir *r)
{
	int	fd;
	int	target_fd;

	if (r->type == TOK_HEREDOC)
		return (0);
	fd = open_redir(r);
	if (fd < 0)
	{
		error_print(r->target, NULL, strerror(errno));
		return (-1);
	}
	target_fd = STDIN_FILENO;
	if (r->type != TOK_REDIR_IN)
		target_fd = STDOUT_FILENO;
	if (dup2(fd, target_fd) < 0)
	{
		close(fd);
		return (-1);
	}
	close(fd);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  apply_redirs — public entry. Walk a t_redir list, installing each
**                 redirection in turn.
**
**    redirs  Head of the redir list. Walked in source order, so the
**            LAST redirection wins for a given target fd (bash semantics).
**
**  Returns 0 on success (every redir installed), -1 on any failure
**  (the caller's responsibility to handle — typically the cmd has
**  already failed at this point).
**
**  Per redir:
**    - TOK_HEREDOC branch:
**        r->fd must be >= 0 (set by preprocess_heredocs). We dup2 it
**        onto STDIN_FILENO, then ALWAYS close r->fd and set it to -1
**        (whether dup2 succeeded or not), and only THEN check the
**        result. Closing unconditionally means the heredoc pipe end
**        never lingers even when dup2 fails — matching apply_one_redir's
**        file path; without it the fd would only be reclaimed later by
**        redir_free_list. Resetting to -1 also stops cmd_free_list's
**        defensive "if (fd >= 0) close" from double-closing.
**    - File-redir branch:
**        Delegate to apply_one_redir.
**    - Either way: advance.
** ----------------------------------------------------------------------------
*/
int	apply_redirs(t_redir *redirs)
{
	int	rc;

	while (redirs)
	{
		if (redirs->type == TOK_HEREDOC)
		{
			if (redirs->fd < 0)
				return (-1);
			rc = dup2(redirs->fd, STDIN_FILENO);
			close(redirs->fd);
			redirs->fd = -1;
			if (rc < 0)
				return (-1);
		}
		else if (apply_one_redir(redirs) < 0)
			return (-1);
		redirs = redirs->next;
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  save_stdfds — take dup() backups of stdin and stdout into a t_saved_fds.
**
**    saved  Output struct. Both fields get a fresh fd (or -1 on failure).
**
**  Returns 0 on success, -1 if either dup() failed (in which case any
**  partial-success fd is closed and both fields are -1).
**
**  Used by execute_pipeline's parent-side builtin path:
**     1. save_stdfds → backups
**     2. apply_redirs → dup2's onto stdin/stdout (which previously had
**        the shell's I/O)
**     3. dispatch_builtin → runs with the redirected I/O
**     4. restore_stdfds → dup2's backups back, closing them
**
**  Without this dance, a builtin with `> file` would leave the shell's
**  stdout pointing at `file` after the builtin returned.
** ----------------------------------------------------------------------------
*/
int	save_stdfds(t_saved_fds *saved)
{
	saved->stdin_fd = dup(STDIN_FILENO);
	saved->stdout_fd = dup(STDOUT_FILENO);
	if (saved->stdin_fd < 0 || saved->stdout_fd < 0)
	{
		if (saved->stdin_fd >= 0)
			close(saved->stdin_fd);
		if (saved->stdout_fd >= 0)
			close(saved->stdout_fd);
		saved->stdin_fd = -1;
		saved->stdout_fd = -1;
		return (-1);
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  restore_stdfds — put the original stdin/stdout back, closing backups.
**
**    saved  The struct populated by save_stdfds. After this call both
**           fields are -1 (the dup2'd backups are gone).
**
**  Step by step:
**    For stdin:
**      If we have a backup (>= 0):
**        dup2(saved->stdin_fd, STDIN_FILENO) — restores the original.
**        close(saved->stdin_fd) — backup no longer needed.
**        Mark field as -1 so a hypothetical second call is a no-op.
**    Same for stdout.
**
**  No return value: failure here is exceedingly rare (dup2 of a known-
**  valid fd onto a standard fd basically always succeeds). If it ever
**  did fail, the caller has no good recovery anyway.
** ----------------------------------------------------------------------------
*/
void	restore_stdfds(t_saved_fds *saved)
{
	if (saved->stdin_fd >= 0)
	{
		dup2(saved->stdin_fd, STDIN_FILENO);
		close(saved->stdin_fd);
		saved->stdin_fd = -1;
	}
	if (saved->stdout_fd >= 0)
	{
		dup2(saved->stdout_fd, STDOUT_FILENO);
		close(saved->stdout_fd);
		saved->stdout_fd = -1;
	}
}
