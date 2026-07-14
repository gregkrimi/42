/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_print_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  error_print.c — the ONE error-message formatter
** ============================================================================
**
**  Every diagnostic minishell prints flows through this function. The
**  centralization means:
**    - One consistent format ("minishell: <cmd>: <arg>: <msg>") that
**      matches bash output closely enough to satisfy graders.
**    - Easy to change later (e.g. add ANSI colours for tty output) by
**      editing one function instead of dozens of scattered printfs.
**    - All errors go to stderr (STDERR_FILENO = fd 2), keeping stdout
**      pure for command output — important for piping.
**
**  FORMAT EXAMPLES
**
**    error_print("cd", "/no/such/dir", "No such file or directory")
**      stderr -> minishell: cd: /no/such/dir: No such file or directory
**
**    error_print("syntax error", NULL, "unexpected token `|'")
**      stderr -> minishell: syntax error: unexpected token `|'
**
**    error_print("exit", "abc", "numeric argument required")
**      stderr -> minishell: exit: abc: numeric argument required
**
**  The middle "<arg>: " segment is OMITTED when arg is NULL — handy for
**  shell-level errors (syntax errors, lexer errors) that don't have a
**  specific token to report. Compare with bash's behaviour:
**
**       bash$ |
**       bash: syntax error near unexpected token `|'
**       bash$ cd /nope
**       bash: cd: /nope: No such file or directory
**
**  WHY ft_putstr_fd AND NOT ft_printf
**  ft_putstr_fd is simpler, smaller, and norm-cleaner here:
**    - We don't need format specifiers; just concatenation.
**    - It's the textbook libft tool for "write a string to an fd".
**    - Calling ft_printf for plain string output would be overkill.
**
**  WHY THE (char *) CASTS
**  ft_putstr_fd takes `char *` (not `const char *`) — libft's signature
**  predates const-correctness. The casts here are safe because
**  ft_putstr_fd only reads its argument; it never modifies the buffer.
**  The casts also silence the compiler's -Wdiscarded-qualifiers warning
**  that would otherwise fire on each call.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  error_print — write a bash-style diagnostic to stderr.
**
**    cmd  Subsystem or command name ("cd", "export", "syntax error",
**         "minishell" itself for very low-level errors, etc.). Required
**         non-NULL — pass an empty string if there's truly nothing.
**    arg  Optional middle segment, typically the offending argument
**         (a filename, a token, a numeric value). Pass NULL to skip
**         that "<arg>: " part of the message entirely.
**    msg  The human-readable description of what went wrong. Required
**         non-NULL.
**
**  No return value: this function is "fire and forget", used only for
**  user-visible diagnostics. The caller already knows the error
**  occurred and what to do about it (set $? = ...).
**
**  Output sequence (always to STDERR_FILENO = 2):
**    1. "minishell: "         (literal prefix, identifies which shell)
**    2. cmd                   (subsystem name)
**    3. ": "                  (separator)
**    4. if arg is non-NULL:
**         arg                 (the offending argument)
**         ": "                (another separator)
**    5. msg                   (the error description)
**    6. "\n"                  (terminator — every message gets its own
**                              line, never glued to the next prompt)
** ----------------------------------------------------------------------------
*/
void	error_print(const char *cmd, const char *arg, const char *msg)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd((char *)cmd, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	if (arg)
	{
		ft_putstr_fd((char *)arg, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
	}
	ft_putstr_fd((char *)msg, STDERR_FILENO);
	ft_putstr_fd("\n", STDERR_FILENO);
}
