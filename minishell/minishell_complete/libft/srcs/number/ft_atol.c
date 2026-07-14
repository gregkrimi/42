/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_atol
** -------
** Parses the string `s` as a base-10 signed integer literal
** and returns the result as a `long`. Lenient about leading
** whitespace, accepts an optional '+' or '-' sign, then
** consumes as many digits as it can find. Stops at the first
** non-digit and returns the value parsed so far.
**
** Mirrors libc's `atol` from `<stdlib.h>`. (The function name
** comes from "ASCII to long".)
**
** WHY HAVE THIS WHEN WE ALREADY HAVE `ft_atoi`?
** `ft_atoi` returns `int`, which has a ~2-billion ceiling on
** typical systems. That's not enough for:
**   - Timestamps in milliseconds (seconds-since-epoch fits
**     in `int`, but milliseconds-since-epoch is around
**     1.7 trillion today — well past `int`).
**   - Push_swap input validation: to detect that "9999999999"
**     is out of `int` range, we have to parse into a wider
**     type and check the bounds afterward. We can't use
**     `ft_atoi` for that — it would already have truncated.
**   - Philo's `time_to_die` arguments, which are
**     milliseconds.
** `ft_atol` parses into a `long`, giving us 64-bit room on
** every modern platform.
**
** AND IT'S ALSO THE BACKEND FOR `ft_atoi`
** Since `ft_atol` does the same parsing logic but with more
** range, our `ft_atoi` is just a thin wrapper that calls
** `ft_atol` and casts to `int`. One source of truth, no
** duplicated code.
**
** STEP BY STEP
**
** 1. INITIALIZE LOCALS
**    `result` will accumulate the digits.
**    `sign` is +1 or -1, applied at the end.
**    `i` is our walking index through `s`.
**
** 2. SKIP LEADING WHITESPACE
**    `while (s[i] == ' ' || (s[i] >= 9 && s[i] <= 13)) i++;`
**    This skips space, plus all 5 ASCII whitespace control
**    bytes. Their codes 9-13 are:
**      9 = '\t' (horizontal tab)
**      10 = '\n' (newline)
**      11 = '\v' (vertical tab)
**      12 = '\f' (form feed)
**      13 = '\r' (carriage return)
**    Compact way to write it: just check if the byte is in
**    that range. This matches libc `atoi`'s behavior.
**
** 3. HANDLE OPTIONAL SIGN
**    A single '+' or '-' is consumed if present. We update
**    `sign` accordingly. After this block, `i` points at
**    what should be the first digit. Multiple signs (like
**    "--5") are NOT supported — only one is consumed, and
**    the second '-' would fail the digit check on the next
**    line. This matches libc.
**
** 4. ACCUMULATE DIGITS
**    `while (ft_isdigit(s[i]))` walks until a non-digit.
**    Each iteration applies the textbook "shift left and
**    add new digit" idiom:
**       result = result * 10 + (current digit's value)
**    So parsing "147" goes:
**       result = 0  * 10 + 1 = 1
**       result = 1  * 10 + 4 = 14
**       result = 14 * 10 + 7 = 147
**    The trick `s[i] - '0'` converts the digit character to
**    its numeric value (the ASCII codes for '0'..'9' are
**    contiguous, so subtracting '0'=48 gives 0..9 directly).
**
** 5. APPLY SIGN AND RETURN
**    `return (result * sign);` — multiplying by ±1 gives
**    the signed result.
**
** WHAT THIS DOESN'T DO
** - Detect overflow. If the parsed number doesn't fit in a
**   `long`, the multiplication wraps silently and you get
**   garbage. Guarding against this is the caller's job
**   (push_swap does this manually after calling).
** - Reject unparseable input. `ft_atol("hello")` returns
**   0 indistinguishably from `ft_atol("0")`. If you need
**   "is this a valid number?" semantics, call
**   `ft_str_isnumeric` first.
** - Handle bases other than 10. No "0x", no "0b" prefixes.
**
** RETURN VALUE
** The parsed signed integer as a `long`. Returns 0 if the
** string contains no digits at all (matching libc atoi).
*/

#include "libft.h"

long	ft_atol(const char *s)
{
	long	result;
	int		sign;
	int		i;

	result = 0;
	sign = 1;
	i = 0;
	while (s[i] == ' ' || (s[i] >= 9 && s[i] <= 13))
		i++;
	if (s[i] == '-' || s[i] == '+')
	{
		if (s[i] == '-')
			sign = -1;
		i++;
	}
	while (ft_isdigit(s[i]))
	{
		result = result * 10 + (s[i] - '0');
		i++;
	}
	return (result * sign);
}
