/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  builtin_echo.c — print arguments, optionally without trailing newline
** ============================================================================
**
**  Bash's `echo` is one of the messiest builtins because of `-n`. The
**  42 subject only requires -n (no other flags like -e or -E), but the
**  parsing rule is:
**
**    Multiple `-n` are allowed and folded:   echo -n -n -n hi   -> "hi"
**    Stacked n's count as -n:                 echo -nnn hi      -> "hi"
**    A non-n character anywhere stops flag scanning AND that token
**    becomes a regular argument:              echo -nx hi       -> "-nx hi"
**
**  In short: a flag MUST match the regex `^-n+$`. Anything else is data.
**
**  OUTPUT FORMAT
**    - Arguments separated by single spaces.
**    - Trailing newline UNLESS at least one valid -n flag was seen.
**    - No quoting, no escapes (we don't support -e).
**
**  WHY shell IS UNUSED
**  echo doesn't read or modify shell state. The signature matches the
**  uniform builtin shape for dispatch_builtin's sake.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  echo_skip_n_flags — consume leading `-n+` tokens and report whether any
**                      were seen. Advances *i past them.
**
**    args  argv. We scan args[*i] forward.
**    i     In/out cursor. On entry: 1 (first arg after "echo").
**          On exit: index of the first non-flag argument.
**
**  Returns 1 if at least one valid -n flag was seen, 0 otherwise.
**
**  Algorithm:
**    For each token starting at args[*i]:
**      - Must begin with '-' and the second char must be 'n'.
**        (-n minimum length is 2; -<anything-else> isn't a flag.)
**      - Walk past every additional 'n' (k counts them).
**      - If after the n-run we're at '\0', the whole token is "-n...n",
**        which IS a flag: set has_n = 1, advance *i, continue scanning.
**      - Otherwise (e.g. -nx, -nnx, -n5), the token is data. Stop
**        scanning, return whatever has_n value we accumulated so far.
** ----------------------------------------------------------------------------
*/
static int	echo_skip_n_flags(char **args, int *i)
{
	int	has_n;
	int	k;

	has_n = 0;
	while (args[*i] && args[*i][0] == '-' && args[*i][1] == 'n')
	{
		k = 2;
		while (args[*i][k] == 'n')
			k++;
		if (args[*i][k] != '\0')
			return (has_n);
		has_n = 1;
		(*i)++;
	}
	return (has_n);
}

/*
** ----------------------------------------------------------------------------
**  builtin_echo — print args separated by spaces, optional trailing \n.
**
**    shell  Unused.
**    args   argv. args[0] is "echo".
**
**  Returns 0 always. echo doesn't fail (per bash; print errors are
**  silent — ft_printf doesn't report fd write failures here).
**
**  Step by step:
**    1. (void)shell — silence unused warning.
**    2. i = 1 — skip past argv[0] ("echo").
**    3. echo_skip_n_flags consumes any leading -n flags, sets
**       no_newline accordingly, and advances i.
**    4. Walk remaining args:
**       - print the arg
**       - if NOT the last arg, print a single space (separator)
**    5. If no -n flag was seen, print a trailing newline.
** ----------------------------------------------------------------------------
*/
int	builtin_echo(t_shell *shell, char **args)
{
	int	i;
	int	no_newline;

	(void)shell;
	i = 1;
	no_newline = echo_skip_n_flags(args, &i);
	while (args[i])
	{
		ft_printf("%s", args[i]);
		if (args[i + 1])
			ft_printf(" ");
		i++;
	}
	if (!no_newline)
		ft_printf("\n");
	return (0);
}
