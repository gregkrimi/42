/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:35:48 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_atoi
** -------
** Parses the string `nptr` as a signed decimal integer and
** returns it as `int`. Same lenient parsing as libc's `atoi`
** from `<stdlib.h>`: skips leading whitespace, accepts an
** optional sign, then consumes digits.
**
** WHY THIS IS A ONE-LINER
** All the actual parsing logic lives in `ft_atol`, which
** does exactly the same job but parses into a wider `long`.
** `ft_atoi` is the same function with a different return
** type, so we just call `ft_atol` and cast to `int`. The
** cast truncates the result to fit in 32 bits; if the input
** number was bigger than `INT_MAX` the high bits are
** silently lost, which matches what libc `atoi` would do.
**
** WHY THIS DESIGN — ONE PARSER, TWO ENTRY POINTS
** Maintenance: if we ever fix a bug in the parser (say, add
** support for tab characters in the whitespace skip), both
** `ft_atoi` and `ft_atol` get the fix automatically. We
** don't have two parallel parsers to keep in sync. Reuse
** is the libft theme.
**
** WHEN YOU'D STILL CALL `ft_atoi` DIRECTLY
** When you know the number fits in `int` and you want an
** `int`. It's slightly cheaper than `(int)ft_atol(...)`
** at every call site, and the named function reads more
** clearly: "I want an int from this string."
**
** WHEN YOU'D PREFER `ft_atol`
** When the input might overflow `int`, or when you
** specifically need to detect overflow (parse into long,
** check against INT_MIN/INT_MAX, then cast).
**
** RETURN VALUE
** The parsed integer as `int`. Truncates if the value
** wouldn't fit; returns 0 if no digits were found.
*/

#include "libft.h"

int	ft_atoi(const char *nptr)
{
	return ((int)ft_atol(nptr));
}
