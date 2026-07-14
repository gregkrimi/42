/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_str.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** String output: handles the %s conversion.
**
** WHAT %s SUPPORTS
**   - Width: minimum field width (pads if string is shorter).
**   - Precision: MAXIMUM characters to print (truncates if
**     string is longer). This is the opposite direction
**     from how precision works for numbers.
**   - Minus flag: left-justify (pad on right instead of left).
**   - NULL string: per the C standard, libc prints "(null)".
**     We match that.
**
** EXAMPLES
**   %s        of "hello"      → "hello"
**   %10s      of "hi"         → "        hi"
**   %-10s     of "hi"         → "hi        "
**   %.3s      of "hello"      → "hel"
**   %10.3s    of "hello"      → "       hel"
**
** TWO FUNCTIONS — ONE PRIVATE WRITER, ONE PUBLIC PRINTER
*/

#include "ft_printf_bonus.h"

/*
** ftpf_write_str_body
** -------------------
** Internal helper that does the actual writing once all
** the lengths and padding have been computed.
**
** STEP 1 — LEFT-SIDE PADDING (when not left-justified)
** `if (!f->minus && pad > 0) { res = putnchar(' ', pad); }`
** No '0' flag handling here because zero-padding doesn't
** apply to strings (the parser already cleared `f->zero`
** for spec=='s').
**
** STEP 2 — THE STRING ITSELF
** `if (len > 0 && write(1, s, len) < 0) return (-1);`
** Writes exactly `len` bytes from `s`. The `len` was
** clamped by the public function based on precision.
**
** STEP 3 — RIGHT-SIDE PADDING (when left-justified)
** Symmetric to step 1.
**
** STEP 4 — RETURN TOTAL BYTES WRITTEN
** `res + len` aggregates: left padding bytes + string bytes
** + right padding bytes (when applicable, the right side
** added its `pad` to `res` before falling through).
**
** WHY THIS HELPER EXISTS
** Pulls the writing logic out of the public function so
** the public function can focus on length computation.
** Also keeps each function under the 25-line norm cap.
*/
static int	ftpf_write_str_body(t_fmt *f, const char *s, int len, int pad)
{
	int	res;

	res = 0;
	if (!f->minus && pad > 0)
	{
		res = ftpf_putnchar(' ', pad);
		if (res < 0)
			return (-1);
	}
	if (len > 0 && write(1, s, len) < 0)
		return (-1);
	if (f->minus && pad > 0)
	{
		if (ftpf_putnchar(' ', pad) < 0)
			return (-1);
		res += pad;
	}
	return (res + len);
}

/*
** ftpf_print_str — public, called by the dispatcher
** -------------------------------------------------
** STEP 1 — HANDLE NULL
** `if (!s) s = "(null)";`
** Per C99/POSIX convention, %s on a NULL pointer prints
** "(null)". We swap the pointer to a literal so the rest
** of the code can be uniform.
**
** STEP 2 — MEASURE
** `len = (int)ft_strlen(s);` — full length of the string.
**
** STEP 3 — APPLY PRECISION
** `if (f->has_precision && f->precision < len) len = f->precision;`
** Precision LIMITS the number of characters printed. If
** the user wrote ".3", only the first 3 bytes get
** written. If precision is greater than the actual length,
** we use the actual length (no padding from precision).
**
** STEP 4 — COMPUTE WIDTH PADDING
** `if (f->width > len) pad = f->width - len;`
** If the resulting `len` is shorter than the requested
** field width, we'll need to pad. The padding goes on
** the left if `minus` is not set, or on the right if it is.
**
** STEP 5 — DELEGATE TO THE WRITER.
*/
int	ftpf_print_str(t_fmt *f, const char *s)
{
	int	len;
	int	pad;

	if (!s)
		s = "(null)";
	len = (int)ft_strlen(s);
	if (f->has_precision && f->precision < len)
		len = f->precision;
	pad = 0;
	if (f->width > len)
		pad = f->width - len;
	return (ftpf_write_str_body(f, s, len, pad));
}
