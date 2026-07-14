/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_hex_ptr.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Hexadecimal number printers: %x, %X, %p.
**
** Same architecture as the signed/unsigned printers:
** produce digits + figure out the prefix, then hand off
** to `ftpf_num_print`.
**
** WHAT %x AND %X PRODUCE
**   %x  — lowercase hex, no prefix unless `#` flag is set.
**         e.g. printf("%x", 255) → "ff"
**         e.g. printf("%#x", 255) → "0xff"
**   %X  — uppercase hex, same prefix logic.
**         e.g. printf("%X", 255) → "FF"
**         e.g. printf("%#X", 255) → "0XFF"
**   %p  — pointer in lowercase hex, ALWAYS with "0x" prefix.
**         e.g. printf("%p", ptr) → "0x55a8b3c00010"
**         Special case: NULL → "(nil)" (per glibc convention).
**
** WHY %x AND %X SHARE A PRINTER
** The only difference is the digit alphabet (lowercase
** vs uppercase) and the prefix string ("0x" vs "0X").
** A boolean parameter flips both. One function, two
** behaviors, no duplicate code.
*/

#include "ft_printf_bonus.h"

/*
** ftpf_set_hex_base
** -----------------
** Picks the right digit alphabet for the requested case.
**
** OUTPUT PARAMETER
**   `*base` — set to "0123456789ABCDEF" for uppercase
**             or "0123456789abcdef" for lowercase.
**
** WHY OUTPUT VIA POINTER INSTEAD OF RETURN
** This was the simplest way to satisfy the norm's argument
** count and 25-line limits while still reusing the helper
** between %x and %X. Returning a `char *` would also work;
** both styles are common.
*/
static void	ftpf_set_hex_base(int uppercase, char **base)
{
	if (uppercase)
		*base = "0123456789ABCDEF";
	else
		*base = "0123456789abcdef";
}

/*
** ftpf_get_hex_prefix
** -------------------
** Returns the prefix string for %x/%X, or NULL if none.
**
** RULES
**   - Without the '#' flag, no prefix.
**   - With '#' but value is 0, no prefix. This is per the
**     C standard: "for x and X conversions, a nonzero
**     result has 0x (or 0X) prefixed to it." Zero gets
**     no prefix even with '#'.
**   - With '#' AND nonzero value, prefix is "0X" for
**     uppercase, "0x" for lowercase.
**
** Note `U_case` is the parameter name (instead of
** `uppercase`) just to avoid shadowing — there's nothing
** wrong with the longer name, this version is readable.
*/
static const char	*ftpf_get_hex_prefix(t_fmt *f, unsigned int n, int U_case)
{
	if (!f->hash || n == 0)
		return (NULL);
	if (U_case)
		return ("0X");
	return ("0x");
}

/*
** ftpf_print_hex — public, handles %x and %X
** ------------------------------------------
** Walkthrough:
**   1. Pick the base alphabet based on case.
**   2. Convert the value to a hex digit string.
**   3. NULL-check `digits` (allocation failure).
**   4. Determine the prefix string ("0x", "0X", or NULL).
**   5. Hand off to `ftpf_num_print` (no sign character —
**      hex values are always rendered as unsigned).
**   6. Free the digits buffer.
**   7. Return what num_print returned.
**
** WHY THE SECOND ARGUMENT TO `ftpf_num_print` IS 0
** That's the `sign` parameter. Hex doesn't have signs;
** even %x of -1 prints "ffffffff" (the hex
** representation of the bit pattern, treated unsigned).
** So sign is always 0 here.
*/
int	ftpf_print_hex(t_fmt *f, unsigned int n, int uppercase)
{
	char		*base;
	char		*digits;
	const char	*prefix;
	int			res;

	ftpf_set_hex_base(uppercase, &base);
	digits = ftpf_utoa_base((unsigned long)n, base);
	if (!digits)
		return (-1);
	prefix = ftpf_get_hex_prefix(f, n, uppercase);
	res = ftpf_num_print(f, 0, prefix, digits);
	free(digits);
	return (res);
}

/*
** ftpf_print_ptr — public, handles %p
** -----------------------------------
** Pointers are printed as lowercase hex, always with the
** "0x" prefix (no flag required), with a special case for
** NULL.
**
** STEP 1 — NULL → "(nil)"
** glibc renders NULL pointers as the literal "(nil)".
** We delegate to `ftpf_print_str` so width/justify
** flags still work for "(nil)".
**
** STEP 2 — CAST POINTER TO INTEGER
** `addr = (unsigned long)ptr;`
** Pointers and `unsigned long` are the same size on
** 64-bit Linux/macOS, so this cast is well-defined here.
** (Strictly speaking, the C standard prefers `uintptr_t`
** from `<stdint.h>`, but `unsigned long` works on every
** 42 target.)
**
** STEP 3 — CONVERT TO HEX, SEND THROUGH num_print WITH "0x" PREFIX
** Same pipeline as %x. The "0x" prefix is hard-coded
** because %p always shows it.
**
** RETURN VALUE
** Bytes written, or -1 on allocation/write failure.
*/
int	ftpf_print_ptr(t_fmt *f, void *ptr)
{
	unsigned long	addr;
	char			*digits;
	int				res;

	if (!ptr)
		return (ftpf_print_str(f, "(nil)"));
	addr = (unsigned long)ptr;
	digits = ftpf_utoa_base(addr, "0123456789abcdef");
	if (!digits)
		return (-1);
	res = ftpf_num_print(f, 0, "0x", digits);
	free(digits);
	return (res);
}
