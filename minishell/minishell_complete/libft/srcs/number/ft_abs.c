/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_abs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_abs
** ------
** Returns the absolute value of `n`. The absolute value of a
** number is its distance from zero, ignoring sign:
** `ft_abs(5)` is 5, `ft_abs(-5)` is also 5.
**
** Mirrors libc's `abs` from `<stdlib.h>`.
**
** WHY THIS FUNCTION EXISTS
** Used everywhere "distance" or "magnitude" matters: cost
** functions, Manhattan distance for grid AI (so_long enemy
** chasing the player), comparison heuristics. Without
** `ft_abs` these spots all have to write `(x < 0 ? -x : x)`
** — and we can't use ternaries per the norm.
**
** WHY IT TAKES `int` AND NOT `long`
** Matches libc's `abs` signature. For larger values use
** `labs` (long) or `llabs` (long long), which we haven't
** rebuilt. If you need the absolute value of a `long`,
** copy the body and change the type — it's three lines.
**
** A LURKING EDGE CASE: INT_MIN
** On a typical 32-bit `int`, the range is -2147483648 to
** +2147483647. Notice the negative side goes ONE step
** further than the positive side. So `ft_abs(INT_MIN)`
** computes `-INT_MIN` which is +2147483648 — but that
** value doesn't fit in an `int`! The result overflows and
** silently becomes... `INT_MIN` again. We don't guard
** against this because libc's `abs` doesn't either; it's
** the caller's job to avoid passing `INT_MIN`. If you
** can't avoid it, parse the number into a `long` first.
**
** RETURN VALUE
** `n` if `n >= 0`, `-n` otherwise.
*/

#include "libft.h"

int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}
