/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/25 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_dollar.c — RESOLVE ONE $-EXPANSION  (+ word-split marking)
** ============================================================================
**
**  Called by expand_vars's main loop when input[i] is a '$' that starts
**  a variable reference (and we are not inside single quotes).
**
**  TWO CASES
**    1. $?    — substitute the decimal form of shell->last_status.
**    2. $NAME — scan the identifier, look NAME up in env. Unset → "".
**
**  WHAT WE RETURN
**  Unlike before, expand_dollar no longer takes the output accumulator.
**  It RETURNS a freshly-allocated string holding just the substituted
**  value; expand_vars joins it onto the accumulator. This keeps the
**  parameter count within the 42 norm's limit of 4 once we add the
**  `mark` flag below.
**
**  THE `mark` FLAG — WORD SPLITTING
**  In bash, an UNQUOTED $VAR whose value contains whitespace is split
**  into several arguments:  X="a b"; echo $X   →  argv = echo,a,b
**  A DOUBLE-QUOTED "$X" is NOT split.
**
**  We record split points by replacing every whitespace byte that came
**  from an unquoted expansion with the control byte SPLIT_MARK (0x1F,
**  a normally-unused "unit separator"). Later, rebuild_argv splits each
**  argv slot on SPLIT_MARK. expand_vars passes mark = 1 only when the
**  expansion happens OUTSIDE quotes (state 0); inside double quotes it
**  passes mark = 0, so the value's spaces stay literal.
**
**  WHAT WE DON'T HANDLE (deliberately, per subject scope)
**    ${BRACED}, $0..$9, $$, $!, $#, backslash escapes.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  scan_ident_end — index of the byte just past the identifier at i.
**
**  Identifier chars: '_', [A-Za-z], [0-9]. The caller already checked
**  that input[i] is a valid STARTER (letter or _), so accepting digits
**  here is safe — the name is well-formed.
** ----------------------------------------------------------------------------
*/
static int	scan_ident_end(const char *input, int i)
{
	while (input[i] == '_' || (input[i] >= 'a' && input[i] <= 'z')
		|| (input[i] >= 'A' && input[i] <= 'Z')
		|| (input[i] >= '0' && input[i] <= '9'))
		i++;
	return (i);
}

/*
** ----------------------------------------------------------------------------
**  to_splittable — turn every whitespace byte of `s` into SPLIT_MARK.
**
**  Applied IN PLACE to a value string we own. After this, rebuild_argv
**  can find the split points. Whitespace = space, tab, newline (the
**  default IFS set). Called only for unquoted expansions.
** ----------------------------------------------------------------------------
*/
static void	to_splittable(char *s)
{
	while (*s)
	{
		if (*s == ' ' || *s == '\t' || *s == '\n')
			*s = SPLIT_MARK;
		s++;
	}
}

/*
** ----------------------------------------------------------------------------
**  get_dollar_value — produce the OWNED value string for one $-ref.
**
**    input  Source string.
**    i      In/out cursor. Enters pointing at the first char AFTER the
**           '$'. Exits pointing past the whole reference.
**    shell  For env_get / last_status.
**
**  Returns a freshly-allocated string (caller frees), or NULL on alloc
**  failure. An unset variable yields a fresh "" — never NULL — so the
**  caller can tell "unset" (empty string) from "alloc failed" (NULL).
** ----------------------------------------------------------------------------
*/
static char	*get_dollar_value(const char *input, int *i, t_shell *shell)
{
	char	*name;
	char	*value;
	int		start;

	if (input[*i] == '?')
	{
		(*i)++;
		return (ft_itoa(shell->last_status));
	}
	start = *i;
	*i = scan_ident_end(input, *i);
	name = ft_substr(input, start, *i - start);
	if (!name)
		return (NULL);
	value = env_get(shell->env, name);
	free(name);
	if (!value)
		return (ft_strdup(""));
	return (ft_strdup(value));
}

/*
** ----------------------------------------------------------------------------
**  expand_dollar — public entry. Return the substituted value of one
**                  $-reference, marked for word splitting if `mark`.
**
**    input  Source string.
**    i      In/out cursor. Enters pointing AT the '$'. Exits past the
**           whole reference.
**    shell  For env / last_status.
**    mark   1 → this expansion is unquoted, so whitespace in the value
**           becomes SPLIT_MARK. 0 → value kept verbatim.
**
**  Returns the owned value string, or NULL on alloc failure.
** ----------------------------------------------------------------------------
*/
char	*expand_dollar(const char *input, int *i, t_shell *shell, int mark)
{
	char	*value;

	(*i)++;
	value = get_dollar_value(input, i, shell);
	if (value && mark)
		to_splittable(value);
	return (value);
}
