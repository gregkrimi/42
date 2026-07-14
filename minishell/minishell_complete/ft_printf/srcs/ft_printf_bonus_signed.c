/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_signed.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Decimal number printers: %d, %i, %u.
**
** This file produces the digits and sign for decimal
** numbers, then hands off to `ftpf_num_print` (which
** already knows how to do width, precision, and padding).
**
** The split between this file and num.c follows the same
** principle as everywhere else in libft: each file owns
** ONE concept. num.c owns the layout. This file owns
** "produce a decimal digit string and figure out the sign".
*/

#include "ft_printf_bonus.h"

/*
** ftpf_signed_setup
** -----------------
** Looks at the signed input `n` and decides:
**   1. Whether a sign character should appear (and which).
**   2. The unsigned magnitude to send to `ftpf_utoa_base`.
**
** OUTPUT PARAMETERS (caller's pointers)
**   *sign — the sign character ('-' for negative, '+' or
**           ' ' for positive when those flags are set, or
**           0 meaning "no sign character").
**   *u    — the unsigned absolute value of `n`.
**
** STEP 1 — WIDEN TO long
** `val = (long)n;`
** Same INT_MIN trap as in ft_itoa: if `n` is INT_MIN
** (-2147483648), then `-val` would have to be +2147483648,
** which doesn't fit in `int`. By widening to `long` first,
** the negation is safe and produces the right magnitude.
**
** STEP 2 — DECIDE THE SIGN
** Three cases:
**
**   `val < 0`  → sign = '-'; u = (unsigned long)(-val)
**       The minus is required for negatives. The cast
**       through `unsigned long` after negating gives us
**       the magnitude as a positive number, which
**       `ftpf_utoa_base` can chew on.
**
**   `f->plus`  → sign = '+'; u = (unsigned long)val
**       The user asked for a sign on positives via the
**       '+' flag. Show '+'.
**
**   `f->space` → sign = ' '; u = (unsigned long)val
**       The user asked for the ' ' flag, which means
**       "leading space on non-negative numbers". This
**       only kicks in if '+' wasn't also set (the parser
**       already cleared `f->space` when both were set).
**
**   default    → sign = 0; u = (unsigned long)val
**       No sign character; just the digits.
**
** WHY USE unsigned long FOR `u`
** Because the digit producer (`ftpf_utoa_base`) takes
** `unsigned long`. Using a wide unsigned type also dodges
** any signed-arithmetic surprises at the boundary cases.
*/
static void	ftpf_signed_setup(t_fmt *f, int n,
			char *sign, unsigned long *u)
{
	long	val;

	val = (long)n;
	*sign = 0;
	if (val < 0)
	{
		*sign = '-';
		*u = (unsigned long)(-val);
	}
	else
	{
		*u = (unsigned long)val;
		if (f->plus)
			*sign = '+';
		else if (f->space)
			*sign = ' ';
	}
}

/*
** ftpf_print_signed — public, handles %d and %i
** ---------------------------------------------
** Walkthrough:
**   1. Compute sign and absolute value via the helper.
**   2. Convert the absolute value to a decimal digit
**      string. "0123456789" is the digit alphabet for
**      base 10.
**   3. NULL-check `digits` — out of memory means we
**      return -1.
**   4. Call `ftpf_num_print` with the digits, sign, and
**      no prefix (decimals don't have one).
**   5. Free the digits buffer (we own it).
**   6. Return whatever `ftpf_num_print` returned.
**
** RETURN VALUE
** Bytes written, or -1 on allocation/write failure.
*/
int	ftpf_print_signed(t_fmt *f, int n)
{
	unsigned long	u;
	char			sign;
	char			*digits;
	int				res;

	ftpf_signed_setup(f, n, &sign, &u);
	digits = ftpf_utoa_base(u, "0123456789");
	if (!digits)
		return (-1);
	res = ftpf_num_print(f, sign, NULL, digits);
	free(digits);
	return (res);
}

/*
** ftpf_print_unsigned — public, handles %u
** ----------------------------------------
** Simpler than signed: there's no sign to figure out.
** Even the '+' and ' ' flags don't apply to %u (they're
** meaningful only for "this might be negative"
** conversions, and an unsigned number can't be negative).
**
** Walkthrough is the same as signed, minus the sign step.
**
** RETURN VALUE
** Bytes written, or -1 on allocation/write failure.
*/
int	ftpf_print_unsigned(t_fmt *f, unsigned int n)
{
	char	*digits;
	int		res;

	digits = ftpf_utoa_base((unsigned long)n, "0123456789");
	if (!digits)
		return (-1);
	res = ftpf_num_print(f, 0, NULL, digits);
	free(digits);
	return (res);
}
