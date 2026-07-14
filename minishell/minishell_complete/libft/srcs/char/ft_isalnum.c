/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalnum.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:36:48 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_isalnum
** ----------
** Tests whether `c` is "alphanumeric": either a letter (A-Z, a-z)
** or a digit (0-9).
**
** WHY THIS FUNCTION EXISTS
** Many parsers care about identifier-shaped characters: the kind
** of byte that could legally be part of a variable name, a
** filename without symbols, or a URL slug. "Letter or digit" is
** the smallest building block for that kind of check. This is
** the rebuild of libc's `isalnum` from `<ctype.h>`.
**
** REUSE OF EXISTING LIBFT FUNCTIONS
** Notice we don't repeat the range checks from `ft_isalpha` and
** `ft_isdigit`. We compose the answer instead: "alphanumeric ==
** alpha OR digit". This is the textbook example of why a small
** library wins — once you have `ft_isalpha` and `ft_isdigit`,
** writing `ft_isalnum` is a one-liner. If we ever change what
** counts as a letter (we won't, ASCII is fixed), this function
** automatically picks up the change.
**
** SHORT-CIRCUIT EVALUATION
** The `||` operator is short-circuiting in C: if `ft_isalpha(c)`
** returns 1, `ft_isdigit(c)` is never called. So most callers
** pay for at most one of the two checks. Tiny optimization, but
** worth knowing because it underpins many idioms.
**
** RETURN VALUE
** 1 if alphanumeric, 0 otherwise.
*/

#include "libft.h"

int	ft_isalnum(int c)
{
	if (ft_isalpha(c) || ft_isdigit(c))
		return (1);
	return (0);
}
