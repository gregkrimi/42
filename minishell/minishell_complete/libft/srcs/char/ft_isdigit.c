/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:37:42 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_isdigit
** ----------
** Tests whether the byte `c` is one of the ten ASCII digits 0-9.
**
** WHY THIS FUNCTION EXISTS
** This is the rebuild of libc's `isdigit` from `<ctype.h>`.
** It's the most-used member of the `is*` family — every parser
** for numbers (think `ft_atoi`, `ft_atol`, `ft_str_isnumeric`)
** asks this question many times per call. Having it as a tiny,
** named function makes those callers read like prose instead of
** a wall of `'0' && '9'` comparisons.
**
** WHY ONE RANGE AND NOT TWO
** Unlike letters, ASCII digits are stored contiguously: '0' is
** code 48, '1' is 49, ... '9' is 57. So a single range check
** covers all ten of them.
**
** A USEFUL CONSEQUENCE OF THIS LAYOUT
** Because '0' through '9' are contiguous, the expression
** `c - '0'` converts the digit character to its numeric value
** (the character '7' has ASCII code 55; 55 - 48 = 7). That
** trick is what lets `ft_atoi` accumulate digits with
** `result = result * 10 + (s[i] - '0')`.
**
** PARAMETER TYPE
** Same reasoning as `ft_isalpha`: `int`, not `char`, to remain
** drop-in compatible with libc and to handle `EOF` cleanly.
**
** RETURN VALUE
** 1 if `c` is a digit, 0 otherwise.
*/

#include "libft.h"

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}
