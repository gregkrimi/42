/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_isnumeric.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_str_isnumeric
** ----------------
** Returns 1 if `s` represents a valid integer literal:
** an optional leading sign ('+' or '-'), followed by one or
** more decimal digits, with nothing else. Returns 0 otherwise.
**
** WHY THIS FUNCTION EXISTS
** Pairs with `ft_atoi` and `ft_atol`. Those parsers silently
** accept garbage — `ft_atoi("abc")` returns 0, indistinguishable
** from `ft_atoi("0")`. Callers that want to validate input
** before parsing it should call `ft_str_isnumeric` first; if
** it returns 1, the parser is guaranteed to find a real number.
**
** WHY THE NAME `str_is...` (NOT `is...`)
** The libc convention is that `is*` operates on a single
** character (`isdigit('5')`). Functions that ask "are ALL
** the characters in this string of type X?" deserve a
** different name to avoid confusion. So we use `str_is...`:
** "string-level is".
**
** STEP BY STEP
**
** 1. NULL OR EMPTY → NOT NUMERIC
**    `if (!s || !s[0]) return (0);`
**    A NULL pointer is invalid input. An empty string ("") is
**    not a valid integer literal — there have to be digits
**    somewhere.
**
** 2. OPTIONAL SIGN
**    `if (s[i] == '-' || s[i] == '+')`
**    Accept and skip a leading '+' or '-' if present.
**    Then check that ANOTHER character follows: a string
**    that's just "+" or "-" is NOT a valid number. The
**    `if (!s[i]) return (0);` after `i++` catches that case.
**
** 3. ALL REMAINING BYTES MUST BE DIGITS
**    Walk to the end of the string. The first non-digit
**    we find means the string isn't a clean integer literal,
**    so return 0. Note we use `ft_isdigit` here rather than
**    inlining the `'0' <= c <= '9'` check — reuse beats
**    repetition.
**
** 4. SUCCESS
**    If we walked all the way to the terminator without
**    finding a non-digit, return 1.
**
** WHAT THIS FUNCTION DOES NOT CHECK
** - Range overflow ("99999999999999999999" is "numeric" by
**   this function's definition, even though `ft_atoi`
**   would overflow). Pair with `ft_atol` and a manual
**   range check if you need bounded values.
** - Whitespace (the `ft_atoi` family allows leading
**   whitespace; this function does not). Strip whitespace
**   first if you need to allow it.
** - Bases other than 10. Hex, octal, binary literals are
**   all rejected.
**
** RETURN VALUE
** 1 if `s` is a valid signed decimal integer literal,
** 0 otherwise.
*/

#include "libft.h"

int	ft_str_isnumeric(const char *s)
{
	int	i;

	if (!s || !s[0])
		return (0);
	i = 0;
	if (s[i] == '-' || s[i] == '+')
	{
		i++;
		if (!s[i])
			return (0);
	}
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (0);
		i++;
	}
	return (1);
}
