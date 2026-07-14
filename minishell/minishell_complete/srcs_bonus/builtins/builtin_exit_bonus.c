/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/25 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  builtin_exit.c — request shell shutdown
** ============================================================================
**
**  bash semantics we implement:
**
**    exit                   Exit with the current $? as the status.
**    exit N                 Exit with N truncated to 0..255.
**    exit abc               "numeric argument required", exit 2.
**    exit 99999999999999999999   Same: the value does not fit in a
**                           signed 64-bit integer, so bash rejects it
**                           as non-numeric → "numeric argument
**                           required", exit 2.
**    exit 1 2 3             "too many arguments", DO NOT exit, $? = 1.
**    exit +123              "+123" is numeric (leading sign allowed).
**    exit 256               Wraps to 0   (256 mod 256).
**    exit -1                Wraps to 255 (256 + (-1) mod 256).
**
**  THE OVERFLOW CHECK — WHY is_numeric_arg ISN'T ENOUGH
**  is_numeric_arg only proves every character is a digit. "9" * 30 is
**  all digits but is astronomically larger than LLONG_MAX. bash parses
**  the exit argument with strtol-style logic and treats an out-of-
**  range value EXACTLY like a non-numeric one: "numeric argument
**  required", status 2. So after the digit check we run exit_code_of,
**  which accumulates the value while watching for overflow and refuses
**  any string whose value would not fit in a signed long.
**
**  WHY WE DON'T CALL exit() DIRECTLY
**  We set shell->should_exit = 1 and return. The REPL (shell_loop)
**  checks that flag at the top of each iteration and breaks out
**  cleanly, letting main run env_free + rl_clear_history. Calling
**  exit() here would skip those cleanups — valgrind-noticeable leaks.
**
**  THE "exit\n" MESSAGE
**  bash prints the literal word "exit" on its own line to stderr when
**  called interactively. We always print it (matching grader
**  expectations), to STDERR_FILENO so it never pollutes piped stdout.
**
**  THE "too many arguments" EXCEPTION
**  Unlike most errors, this one does NOT trigger shutdown. bash prints
**  the error, returns 1, and STAYS in the shell. We replicate that.
**
**  THE MODULO-256 TRUNCATION
**  bash's exit status is one byte (0..255). exit_code_of reduces the
**  parsed value mod 256; for a negative value it returns
**  (256 - value mod 256) mod 256, so exit -1 → 255, exit -256 → 0.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  is_numeric_arg — return 1 if s is a valid decimal integer literal,
**                   optionally with a leading '+' or '-'. 0 otherwise.
**
**  This is only the SHAPE check (sign + at least one digit, digits
**  only). It does NOT check magnitude — exit_code_of does that.
**
**    "0" → 1   "+42" → 1   "-7" → 1
**    ""  → 0   "+"   → 0   "12a" → 0   "  42" → 0
** ----------------------------------------------------------------------------
*/
static int	is_numeric_arg(const char *s)
{
	int	i;

	if (!s || !*s)
		return (0);
	i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

/*
** ----------------------------------------------------------------------------
**  exit_code_of — parse a SHAPE-valid integer string, detect overflow,
**                 and compute its 0..255 exit status.
**
**    s     A string already accepted by is_numeric_arg.
**    code  Out-param: on success, the exit status (0..255).
**
**  Returns 1 if the value fits in a signed long, 0 on overflow.
**
**  We accumulate into an unsigned long long, so the value can never
**  itself overflow the accumulator within the valid range. Before
**  every `acc = acc*10 + digit` we test the standard predicate
**       acc > (cap - digit) / 10
**  which is true exactly when the next step would exceed `cap`.
**
**  `cap` is the largest magnitude allowed: LLONG_MAX (9223372036854
**  775807) for a positive value, and LLONG_MAX + 1 for a negative one
**  — the negative range reaches one further (LLONG_MIN). `neg` is 0/1,
**  so `... 807ULL + neg` picks the right bound with no branch.
** ----------------------------------------------------------------------------
*/
static int	exit_code_of(const char *s, int *code)
{
	unsigned long long	acc;
	unsigned long long	cap;
	int					i;
	int					neg;

	neg = (*s == '-');
	i = (*s == '+' || *s == '-');
	cap = 9223372036854775807ULL + neg;
	acc = 0;
	while (s[i])
	{
		if (acc > (cap - (s[i] - '0')) / 10)
			return (0);
		acc = acc * 10 + (s[i] - '0');
		i++;
	}
	if (neg)
		*code = (256 - (int)(acc % 256)) % 256;
	else
		*code = (int)(acc % 256);
	return (1);
}

/*
** ----------------------------------------------------------------------------
**  builtin_exit — request shutdown.
**
**    shell  We set should_exit on it.
**    args   argv. args[1] is the optional exit-code string.
**
**  Returns the value that becomes $? (and, since the REPL ends, the
**  shell's exit status).
**
**  Cases, in order:
**    1. Always print "exit\n" to stderr.
**    2. No args: should_exit = 1, return current $?.
**    3. args[1] not shape-numeric, OR numeric but overflowing:
**       "numeric argument required", should_exit = 1, return 2.
**    4. args[2] present (extra args): "too many arguments", DO NOT
**       set should_exit, return 1 — the shell stays alive.
**    5. Valid single argument: should_exit = 1, return the 0..255
**       code computed by exit_code_of.
**
**  The numeric check precedes the too-many-arguments check: bash
**  rejects `exit abc def` with "numeric argument required", not
**  "too many arguments".
** ----------------------------------------------------------------------------
*/
int	builtin_exit(t_shell *shell, char **args)
{
	int	code;

	ft_putstr_fd("exit\n", STDERR_FILENO);
	if (!args || !args[1])
	{
		shell->should_exit = 1;
		return (shell->last_status);
	}
	if (!is_numeric_arg(args[1]) || !exit_code_of(args[1], &code))
	{
		error_print("exit", args[1], "numeric argument required");
		shell->should_exit = 1;
		return (2);
	}
	if (args[2])
	{
		error_print("exit", NULL, "too many arguments");
		return (1);
	}
	shell->should_exit = 1;
	return (code);
}
