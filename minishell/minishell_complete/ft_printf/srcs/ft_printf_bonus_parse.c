/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_parse.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** THE PARSER — turning a "%-05.3d" specifier into a t_fmt
** =======================================================
**
** A printf conversion specifier follows a fixed grammar:
**     %[flags][width][.precision]<conv>
**
** Each section is OPTIONAL except the conversion letter
** at the end. Examples and what they mean:
**     %d       → no flags, no width, no precision, conv=d
**     %5d      → width=5, conv=d
**     %.3d     → precision=3, conv=d
**     %-10s    → minus flag, width=10, conv=s
**     %+05d    → plus flag, zero flag, width=5, conv=d
**     %#x      → hash flag, conv=x
**
** The parser walks the spec left-to-right. Because the
** grammar is unambiguous (each section uses different
** characters), we can parse each section in turn:
**     1. ftpf_parse_flags     — eats flag characters
**     2. ftpf_parse_width     — eats digits (the width)
**     3. ftpf_parse_precision — eats '.' then more digits
**     4. spec letter is whatever comes last
**
** This file contains 5 functions:
**     1. ftpf_fmt_init
**     2. ftpf_parse_flags
**     3. ftpf_parse_width
**     4. ftpf_parse_precision
**     5. ftpf_parse_format  (the orchestrator)
**
** Five in one file is the norm's max — splitting any
** further would force a new file.
*/

#include "ft_printf_bonus.h"

/*
** ftpf_fmt_init
** -------------
** Resets every field of `t_fmt` to its "no flag, no
** number" default. Called once per spec parse, before any
** of the section parsers runs.
**
** Why a separate function? Without it, the orchestrator
** would have 9 zero-assignments at the top, which is
** cleaner as a named init.
*/
void	ftpf_fmt_init(t_fmt *f)
{
	f->minus = 0;
	f->zero = 0;
	f->hash = 0;
	f->space = 0;
	f->plus = 0;
	f->width = 0;
	f->precision = 0;
	f->has_precision = 0;
	f->spec = 0;
}

/*
** ftpf_parse_flags
** ----------------
** Reads zero or more flag characters. Each flag character
** sets a bit in `t_fmt`. Flags can appear in ANY order and
** the same flag can appear multiple times (we just keep
** the bit set, no error).
**
** The five flags:
**   '-' → minus  (left-justify)
**   '0' → zero   (pad with zeros)
**   '#' → hash   (alternate form for hex)
**   ' ' → space  (leading space on positive numbers)
**   '+' → plus   (always print sign)
**
** The loop condition `while (s[*i] == '-' || ... )` keeps
** consuming as long as the current byte is a recognized
** flag. The first non-flag byte stops the loop, and the
** caller's `*i` is left pointing at it.
*/
void	ftpf_parse_flags(const char *s, int *i, t_fmt *f)
{
	while (s[*i] == '-' || s[*i] == '0' || s[*i] == '#'
		|| s[*i] == ' ' || s[*i] == '+')
	{
		if (s[*i] == '-')
			f->minus = 1;
		else if (s[*i] == '0')
			f->zero = 1;
		else if (s[*i] == '#')
			f->hash = 1;
		else if (s[*i] == ' ')
			f->space = 1;
		else if (s[*i] == '+')
			f->plus = 1;
		(*i)++;
	}
}

/*
** ftpf_parse_width
** ----------------
** Reads zero or more decimal digits and accumulates them
** into `f->width`. Stops at the first non-digit byte.
**
** Same accumulation idiom as ft_atoi:
**     width = width * 10 + (digit value)
** Each new digit shifts the existing value left by one
** decimal place and adds the new units digit.
**
** No width specifier? The loop runs zero times, `f->width`
** stays at 0 (set by `ftpf_fmt_init`). Width 0 means "no
** minimum width".
*/
void	ftpf_parse_width(const char *s, int *i, t_fmt *f)
{
	while (ft_isdigit(s[*i]))
	{
		f->width = f->width * 10 + (s[*i] - '0');
		(*i)++;
	}
}

/*
** ftpf_parse_precision
** --------------------
** Precision is "DOT followed by digits", e.g. ".3" in
** "%.3d". Different from width because:
**   - it's prefixed by a '.'
**   - "no precision specified" and "precision = 0" mean
**     different things, so we track them separately with
**     the `has_precision` flag.
**
** STEP 1 — IS THERE A '.'?
** If not, return immediately and leave precision fields
** at their default (0 for both). The `has_precision`
** flag stays at 0 because no precision was specified.
**
** STEP 2 — MARK AND RESET
** `f->has_precision = 1;` records "the user wrote a .".
** `f->precision = 0;` resets in case of unusual specs
** like ".." (parsing as "precision specified, value 0").
**
** STEP 3 — SKIP THE '.' AND READ DIGITS
** Same accumulation as width.
**
** WHY DOES "PRECISION = 0" MATTER?
** Because of edge cases like "%.0d" applied to value 0:
**   - "%d"  of 0 prints "0"
**   - "%.0d" of 0 prints NOTHING
** The C standard says "if precision is zero AND value is
** zero, no characters are printed". Without distinguishing
** "user wrote .0" from "user wrote nothing", we couldn't
** implement that rule correctly.
*/
void	ftpf_parse_precision(const char *s, int *i, t_fmt *f)
{
	if (s[*i] != '.')
		return ;
	f->has_precision = 1;
	f->precision = 0;
	(*i)++;
	while (ft_isdigit(s[*i]))
	{
		f->precision = f->precision * 10 + (s[*i] - '0');
		(*i)++;
	}
}

/*
** ftpf_parse_format — THE ORCHESTRATOR
** ------------------------------------
** Runs the four sub-parsers in order, then handles the
** conversion letter and a few flag-precedence rules that
** the C standard mandates.
**
** STEP 1 — INITIALIZE THE STRUCT.
**
** STEP 2 — PARSE EACH SECTION IN GRAMMAR ORDER.
** The order matters: flags MUST come before width, width
** before precision. Our parsers each stop at the first
** byte they don't recognize, so calling them in sequence
** processes the spec left-to-right.
**
** STEP 3 — CAPTURE THE SPEC LETTER.
** Whatever byte we're on now should be the conversion
** letter. We just store it.
**
** STEP 4 — APPLY FLAG-PRECEDENCE RULES.
** The C standard defines what happens when contradictory
** flags appear:
**   - `+` and ` ` both ask for a leading sign character,
**     but they conflict. Per the standard, `+` wins:
**     "If the space and + flags both appear, the space is
**     ignored." Set `space = 0` when `plus` is set.
**   - `-` (left-justify) and `0` (zero-pad) conflict.
**     "If the - flag appears, the 0 flag is ignored."
**     So `minus → zero = 0`.
**   - `0` only makes sense for numeric conversions.
**     For %s, %c, %% it's silently ignored. We zero it
**     out here so the per-conversion printers don't have
**     to remember.
**
** STEP 5 — SANITY CHECK.
** If we never got a spec letter (the format string ended
** mid-spec), return 0 to signal a failed parse.
**
** STEP 6 — ADVANCE PAST THE SPEC LETTER.
** `(*i)++` so the outer walk continues AFTER the spec.
**
** RETURN VALUE
**   1 — parsed successfully, `f` is filled in.
**   0 — parse failed, caller should give up on this spec.
*/
int	ftpf_parse_format(const char *s, int *i, t_fmt *f)
{
	ftpf_fmt_init(f);
	ftpf_parse_flags(s, i, f);
	ftpf_parse_width(s, i, f);
	ftpf_parse_precision(s, i, f);
	f->spec = s[*i];
	if (f->plus)
		f->space = 0;
	if (f->minus)
		f->zero = 0;
	if (f->spec == 's' || f->spec == 'c' || f->spec == '%')
		f->zero = 0;
	if (!f->spec)
		return (0);
	(*i)++;
	return (1);
}
