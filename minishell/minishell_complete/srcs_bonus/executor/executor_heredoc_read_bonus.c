/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_heredoc_read_bonus.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  Why this file exists — reading the heredoc body WITHOUT readline.
**
**  A heredoc (cat << EOF) collects body lines until the delimiter. The
**  obvious tool is readline("> "), but readline puts the terminal into
**  its own "raw" editing mode and installs internal signal bookkeeping.
**  When the user presses Ctrl-C to abort a heredoc, we have to force
**  readline to return early — and doing that (closing stdin, or any other
**  trick) interrupts readline mid-cycle and leaves its internal display
**  state half-finished. The visible symptom: the NEXT Ctrl-C at the
**  normal prompt prints an extra blank line (two newlines instead of one),
**  and it keeps happening until a normal command resets readline.
**
**  The fix is to not involve readline at all for the body. Between
**  commands the terminal is in its ordinary "canonical" (line-buffered)
**  mode: the kernel echoes what you type, gives us a whole line on Enter,
**  echoes "^C" and raises SIGINT on Ctrl-C, and signals EOF on Ctrl-D.
**  A plain read() loop in that mode behaves exactly like bash's heredoc:
**  natural echo, natural Ctrl-C, natural Ctrl-D — and readline's state is
**  never touched, so the prompt afterwards is always clean.
** ----------------------------------------------------------------------------
*/

/*
** ----------------------------------------------------------------------------
**  heredoc_append — grow a heredoc line by one character.
**
**    line  The string built so far (heap-allocated). Freed here.
**    c     The next character to append.
**
**  Returns a NEW heap string equal to line + c, and frees the old one.
**  Returns NULL on allocation failure (the caller stops and reports it).
**
**  We build the line one character at a time because read() hands us one
**  byte at a time here. ft_strjoin makes a fresh joined string; we free
**  the previous buffer so nothing leaks. (For the short lines a heredoc
**  body contains, the repeated joins are perfectly fast enough.)
** ----------------------------------------------------------------------------
*/
static char	*heredoc_append(char *line, char c)
{
	char	buf[2];
	char	*res;

	buf[0] = c;
	buf[1] = '\0';
	res = ft_strjoin(line, buf);
	free(line);
	return (res);
}

/*
** ----------------------------------------------------------------------------
**  read_heredoc_line — read ONE heredoc body line from standard input.
**
**  Returns a heap-allocated line WITHOUT its trailing newline (just like
**  readline did), or NULL for one of two reasons the caller tells apart
**  by inspecting g_signal:
**    - g_signal == SIGINT  → the user pressed Ctrl-C (abort the heredoc).
**    - g_signal == 0       → end-of-input on an empty line, i.e. Ctrl-D
**                            or a closed pipe (heredoc ends, like EOF).
**
**  How it works:
**    1. Print "> " — but only when stdin is an interactive terminal.
**       When input is piped (a script or a tester) bash prints no "> ",
**       so neither do we; that keeps piped output byte-for-byte clean.
**    2. read() one byte at a time, appending until we hit '\n' or stop.
**       Because the terminal is line-buffered, the first read() blocks
**       until the user presses Enter; the kernel already echoed the text.
**    3. Stop conditions:
**         n == 1 and c == '\n' → a complete line; return it.
**         n < 0  (EINTR)       → a signal interrupted read(); return NULL.
**                                Our SIGINT handler set g_signal already.
**         n == 0 (EOF)         → Ctrl-D / closed input. If the line so far
**                                is empty, return NULL (heredoc ends);
**                                otherwise return the partial line, which
**                                is what bash submits on Ctrl-D mid-line.
**
**  No SA_RESTART on our heredoc SIGINT handler means read() really does
**  return -1/EINTR on Ctrl-C instead of silently restarting — that is the
**  whole mechanism that lets a plain read() loop be cancellable.
** ----------------------------------------------------------------------------
*/
char	*read_heredoc_line(void)
{
	char	*line;
	char	c;
	int		n;

	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "> ", 2);
	line = ft_strdup("");
	if (!line)
		return (NULL);
	n = read(STDIN_FILENO, &c, 1);
	while (n == 1 && c != '\n')
	{
		line = heredoc_append(line, c);
		if (!line)
			return (NULL);
		n = read(STDIN_FILENO, &c, 1);
	}
	if (n < 0 || (n == 0 && line[0] == '\0'))
		return (free(line), NULL);
	return (line);
}
