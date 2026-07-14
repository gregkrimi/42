/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_num.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ftpf_num_print — THE GENERIC NUMBER FORMATTER
** =============================================
**
** This is the most complex single piece of the printf
** library. It produces the formatted output for any
** number conversion (%d, %i, %u, %x, %X, %p) given:
**   - the parsed format options (`t_fmt *f`),
**   - an optional sign character ('+', '-', ' ', or 0),
**   - an optional prefix string ("0x", "0X", or NULL),
**   - the digit string already produced by ftpf_utoa_base.
**
** The per-conversion files (signed, hex_ptr, ...) all do
** the same thing differently: figure out their digits,
** prefix, and sign, then call this function.
**
** THE LAYOUT OF A FORMATTED NUMBER
**
** A number is up to 5 sections, in this order:
**     [width pad][sign][prefix][zero pad][digits][right pad]
**
** Concrete examples to anchor that:
**     printf("%10d", 42)      → "        42"   (width pad)
**     printf("%-10d", 42)     → "42        "   (right pad)
**     printf("%+d", 42)       → "+42"          (sign)
**     printf("%#x", 255)      → "0xff"         (prefix)
**     printf("%.5d", 42)      → "00042"        (zero pad
**                                              from precision)
**     printf("%010d", 42)     → "0000000042"   (zero pad
**                                              from width)
**     printf("%+10.5d", 42)   → "    +00042"   (everything!)
**
** STRATEGY
**   1. ftpf_num_setup_lengths — compute every length up
**      front. After this, `n` knows exactly how many
**      bytes go in each section.
**   2. Write the sections in order, propagating any
**      write errors as -1.
**   3. Return the total bytes written.
*/

#include "ft_printf_bonus.h"

/*
** ftpf_num_setup_lengths
** ----------------------
** Computes every length in `n` based on `f` and what's
** already in `n` (digits, prefix, sign).
**
** STEP 1 — START WITH RAW DIGIT LENGTH
** `n->d_len = (int)ft_strlen(n->digits);`
**
** STEP 2 — SPECIAL CASE: %.0d OF VALUE 0
** `is_zero = (n->d_len == 1 && n->digits[0] == '0');`
** If digits is "0" AND has_precision AND precision == 0,
** the C standard says: print NOTHING for the digits.
** Set `d_len = 0`, which suppresses the digit-write.
** Note that other things (sign, prefix, zero padding)
** still apply if asked for.
**
** STEP 3 — PREFIX LENGTH
** `n->pre_len = ft_strlen(n->prefix)` if prefix is set,
** else 0. Prefix is "0x"/"0X" for hex, "0x" for pointer,
** NULL for decimals.
**
** STEP 4 — PRECISION-DRIVEN ZERO PADDING
** `if (f->has_precision && f->precision > n->d_len)`
**   `n->zeros = f->precision - n->d_len;`
** Precision asks for at LEAST that many digits; if our
** actual digit count is shorter, we pad with zeros until
** we reach precision. (These zeros sit between prefix
** and digits, NOT before the prefix.)
**
** STEP 5 — TOTAL "CONTENT" LENGTH
** Add up sign + prefix + zero pad + digits. This is what
** would print if there were no width specified.
**
** STEP 6 — WIDTH-DRIVEN PADDING
** `if (f->width > n->total) n->pad = f->width - n->total;`
** If width exceeds the content length, we'll need
** additional padding (spaces, or '0' if `f->zero`).
**
** STEP 7 — CANCEL ZERO FLAG WHEN PRECISION OR MINUS APPLIES
** The C standard says the '0' flag is overridden by:
**   - has_precision (zero-padding is done by precision
**     instead, after the prefix).
**   - minus flag (left-justify uses spaces on the right).
** We zero out `f->zero` here so the writers know to use
** spaces for width padding.
*/
static void	ftpf_num_setup_lengths(t_fmt *f, t_numfmt *n)
{
	int	is_zero;

	n->d_len = (int)ft_strlen(n->digits);
	is_zero = (n->d_len == 1 && n->digits[0] == '0');
	if (f->has_precision && f->precision == 0 && is_zero)
		n->d_len = 0;
	n->pre_len = 0;
	if (n->prefix)
		n->pre_len = (int)ft_strlen(n->prefix);
	n->zeros = 0;
	if (f->has_precision && f->precision > n->d_len)
		n->zeros = f->precision - n->d_len;
	n->total = n->d_len + n->zeros + n->pre_len;
	if (n->sign)
		n->total++;
	n->pad = 0;
	if (f->width > n->total)
		n->pad = f->width - n->total;
	if (f->has_precision || f->minus)
		f->zero = 0;
}

/*
** ftpf_num_write_left
** -------------------
** Emits the LEFTMOST padding section: spaces that come
** BEFORE the sign and prefix.
**
** Only runs when:
**   - we're not left-justifying (`!f->minus`), AND
**   - there's actual padding needed (`n->pad > 0`), AND
**   - the '0' flag is NOT in effect.
**
** If `f->zero` IS set, the padding is zeros instead, and
** they need to come AFTER the sign and prefix (otherwise
** "0+42" would look weird; we want "+0042"). That case is
** handled by `ftpf_num_write_zero_pad` below.
*/
static int	ftpf_num_write_left(t_fmt *f, t_numfmt *n)
{
	if (!f->minus && n->pad > 0 && !f->zero)
		return (ftpf_putnchar(' ', n->pad));
	return (0);
}

/*
** ftpf_num_write_zero_pad
** -----------------------
** Emits the zero-padding section that sits between the
** prefix and the digits.
**
** TWO SOURCES OF ZEROS — UNIFIED HERE
**   1. PRECISION zeros — `n->zeros` is set when precision
**      exceeds digit count.
**   2. ZERO-FLAG zeros — when `%05d` is used and there's
**      no precision, the '0' flag converts width padding
**      into zero padding.
**
** The block in the middle "promotes" `n->pad` zeros into
** `zeros` if the '0' flag is in effect (and we're not
** left-justifying — the parser already cleared `f->zero`
** for `f->minus`, so `!f->minus` is implied):
**     zeros += n->pad;
**     n->total += n->pad;
**     n->pad = 0;
** After this, `pad` is consumed (so right padding won't
** double-count) and `zeros` carries everything.
**
** The final `if (zeros <= 0) return (0);` guards against
** the no-zero-padding case.
*/
static int	ftpf_num_write_zero_pad(t_fmt *f, t_numfmt *n)
{
	int	zeros;

	zeros = n->zeros;
	if (!f->minus && n->pad > 0 && f->zero)
	{
		zeros += n->pad;
		n->total += n->pad;
		n->pad = 0;
	}
	if (zeros <= 0)
		return (0);
	return (ftpf_putnchar('0', zeros));
}

/*
** ftpf_num_write_right
** --------------------
** Emits the right-side padding (spaces) for left-justified
** output. Only runs when `f->minus` is set and there's
** padding to emit.
*/
static int	ftpf_num_write_right(t_fmt *f, t_numfmt *n)
{
	if (f->minus && n->pad > 0)
		return (ftpf_putnchar(' ', n->pad));
	return (0);
}

/*
** ftpf_num_print — public, called by signed/unsigned/hex/ptr
** ----------------------------------------------------------
** Wires the four write helpers in the correct order, with
** error propagation throughout.
**
** OUTPUT ORDER
**   1. Left padding (spaces).
**   2. Sign character (if any).
**   3. Prefix (if any).
**   4. Zero padding (precision and/or '0' flag).
**   5. Digits.
**   6. Right padding (spaces, only for left-justify).
**
** Each `write` is checked; any failure propagates as -1
** all the way up.
**
** RETURN VALUE
** `n->total + n->pad` is the total bytes written. Note
** that zero-pad-promotion may have already moved the pad
** count into total, so this sum is correct in both cases.
*/
int	ftpf_num_print(t_fmt *f, char sign, const char *prefix, char *digits)
{
	t_numfmt	n;

	n.sign = sign;
	n.prefix = prefix;
	n.digits = digits;
	ftpf_num_setup_lengths(f, &n);
	if (ftpf_num_write_left(f, &n) < 0)
		return (-1);
	if (n.sign && write(1, &n.sign, 1) < 0)
		return (-1);
	if (n.pre_len > 0 && write(1, n.prefix, n.pre_len) < 0)
		return (-1);
	if (ftpf_num_write_zero_pad(f, &n) < 0)
		return (-1);
	if (n.d_len > 0 && write(1, n.digits, n.d_len) < 0)
		return (-1);
	if (ftpf_num_write_right(f, &n) < 0)
		return (-1);
	return (n.total + n.pad);
}
