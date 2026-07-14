/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_char.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Character output: handles %c and %% conversions.
**
** WHAT'S INTERESTING ABOUT %c
** Despite being a single character, it still has to obey
** width and minus flags. So `%5c` prints 4 spaces and
** then the character (right-justified in a width-5 field),
** and `%-5c` prints the character followed by 4 spaces
** (left-justified). Even `%05c` is technically valid
** (zero-padding a character) — the parser allows it
** through, and we honor it for consistency, although it's
** weird-looking.
**
** ARCHITECTURE — THREE STATIC HELPERS + TWO PUBLIC PRINTERS
**   ftpf_char_left_pad   — emits left-side padding (when
**                          NOT left-justified)
**   ftpf_char_right_pad  — emits right-side padding (when
**                          left-justified)
**   ftpf_char_core       — orchestrates: left pad, the
**                          char itself, right pad
**   ftpf_print_char      — the public per-conversion entry
**   ftpf_print_percent   — trivial: just %c with '%'
*/

#include "ft_printf_bonus.h"

/*
** ftpf_char_left_pad
** ------------------
** Emits left-side padding before the character.
**
** SHORT-CIRCUITS
**   `pad <= 0` — there's no room to pad (width was
**       smaller than the char).
**   `f->minus` — left-justify mode means padding goes on
**       the RIGHT, not here.
**
** WHICH CHARACTER TO PAD WITH
**   By default, space.
**   If the user requested `0` flag (`%05c`), use '0'.
**   The `f->minus → zero=0` rule already applied during
**   parsing, so we won't hit this code path for `%-05c`.
*/
static int	ftpf_char_left_pad(t_fmt *f, int pad)
{
	char	pad_c;

	if (pad <= 0 || f->minus)
		return (0);
	pad_c = ' ';
	if (f->zero)
		pad_c = '0';
	return (ftpf_putnchar(pad_c, pad));
}

/*
** ftpf_char_right_pad
** -------------------
** Emits right-side padding after the character.
**
** Only runs when:
**   - there's padding to emit (pad > 0), AND
**   - left-justify mode is set (`f->minus`).
**
** Right padding is always spaces. The '0' flag never
** applies here because zero-padding-on-the-right makes no
** sense for any conversion.
*/
static int	ftpf_char_right_pad(t_fmt *f, int pad)
{
	if (pad <= 0 || !f->minus)
		return (0);
	return (ftpf_putnchar(' ', pad));
}

/*
** ftpf_char_core
** --------------
** Glues the three pieces together: left pad, the char
** itself, right pad. Tracks total bytes written and
** propagates errors.
**
** STEP-BY-STEP
**   1. Try left padding. Bail on error.
**   2. Add returned bytes to running total.
**   3. Write the char (one byte). Bail on error.
**   4. Try right padding. Bail on error.
**   5. Add returned bytes to running total.
**   6. Return total + 1 (the +1 is the char itself).
**
** Note that exactly one of left_pad and right_pad will
** actually emit anything — they're mutually exclusive
** because of the `minus`/`!minus` checks.
*/
static int	ftpf_char_core(t_fmt *f, char c, int pad)
{
	int	total;
	int	tmp;

	total = 0;
	tmp = ftpf_char_left_pad(f, pad);
	if (tmp < 0)
		return (-1);
	total += tmp;
	if (write(1, &c, 1) < 0)
		return (-1);
	tmp = ftpf_char_right_pad(f, pad);
	if (tmp < 0)
		return (-1);
	total += tmp;
	return (total + 1);
}

/*
** ftpf_print_char — public, called by the dispatcher
** --------------------------------------------------
** Computes how much padding is needed, then hands off
** to `ftpf_char_core`.
**
** PADDING MATH
**   pad = width - 1   (one byte for the char itself)
** If width is 0 or 1, pad stays at 0 (no padding needed
** because the char fills the field).
*/
int	ftpf_print_char(t_fmt *f, char c)
{
	int	pad;

	pad = 0;
	if (f->width > 1)
		pad = f->width - 1;
	return (ftpf_char_core(f, c, pad));
}

/*
** ftpf_print_percent — public, called by the dispatcher
** -----------------------------------------------------
** `%%` prints a literal '%'. Same width/justify behavior
** as `%c`, just with the character hard-coded. We pass
** through `ftpf_print_char` to inherit all the padding
** logic for free.
*/
int	ftpf_print_percent(t_fmt *f)
{
	return (ftpf_print_char(f, '%'));
}
