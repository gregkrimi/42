/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_printf — THE PUBLIC ENTRY POINT
** ==================================
** This file ties the whole printf machinery together. The
** flow is:
**     ft_printf  (public, takes the variadic args)
**         |
**         v
**     ftpf_process  (walks the format string)
**         |
**         v
**     ftpf_step     (handles one piece per call)
**       /     \
**      v       v
**     ftpf_write_char   ftpf_handle_format
**         (raw byte)        (calls parser → dispatch)
**
** ABOUT VARIADIC FUNCTIONS (the "..." in the prototype)
** C doesn't normally let you write a function that takes
** an unknown number of arguments — but printf needs that.
** The variadic mechanism is defined in <stdarg.h> and
** works like this:
**
**   1. The function prototype ends with `...`:
**         int ft_printf(const char *format, ...);
**      The `format` is a normal "fixed" parameter; the
**      `...` placeholder represents zero or more extra
**      arguments of any types.
**
**   2. Inside the function we declare a `va_list ap` —
**      this is the "argument cursor".
**
**   3. `va_start(ap, format)` initializes the cursor,
**      pointing it at the first argument AFTER `format`.
**      You always pass it the LAST FIXED parameter — the
**      one before the `...` — so it knows where the
**      variable part begins.
**
**   4. `va_arg(ap, TYPE)` reads the NEXT argument as the
**      given type and advances the cursor. The CALLER and
**      CALLEE must agree on the types — the compiler
**      can't check this for you. That's why printf-style
**      bugs are so notorious: pass an `int` and read it
**      as `char *` and you're dereferencing garbage.
**
**   5. `va_end(ap)` cleans up. On most platforms it's a
**      no-op, but the standard requires the call so we
**      make it. Don't skip it.
**
** STEP-BY-STEP THROUGH THIS FILE'S FUNCTIONS
*/

#include "ft_printf_bonus.h"

/*
** ftpf_handle_format
** ------------------
** Called when `ftpf_step` saw a '%' followed by something.
** Job: skip the '%', parse the conversion specifier into a
** local `t_fmt`, then dispatch to the right printer.
**
** STEP 1 — SKIP THE '%'
**   `(*i)++;` — `*i` was pointing at '%', now it points at
**   whatever comes next. Note: `i` is a pointer to the
**   caller's index because we want our advances to
**   propagate up; otherwise the outer walk would loop on
**   the same '%' forever.
**
** STEP 2 — TRAILING '%' AT END OF FORMAT STRING
**   `if (!fmt[*i]) return (0);` — this catches `printf("...%")`
**   where the % is the last character. We just print
**   nothing for it. Returns 0 (no bytes written).
**
** STEP 3 — PARSE
**   `if (!ftpf_parse_format(fmt, i, &f)) return (0);` —
**   parse fills `f` and advances `*i` past the spec
**   letter. Returns 0 if the parse fails.
**
** STEP 4 — DISPATCH AND RETURN BYTE COUNT
**   `ftpf_print_conv(&f, ap)` actually produces the output
**   and returns how many bytes it wrote.
*/
static int	ftpf_handle_format(const char *fmt, int *i, va_list ap)
{
	t_fmt	f;
	int		res;

	(*i)++;
	if (!fmt[*i])
		return (0);
	if (!ftpf_parse_format(fmt, i, &f))
		return (0);
	res = ftpf_print_conv(&f, ap);
	return (res);
}

/*
** ftpf_write_char
** ---------------
** Writes a single literal character (one that wasn't a
** '%') and returns 1 on success or -1 on failure.
**
** Why a wrapper around `write` instead of just calling
** write? Because we want a uniform return convention:
** every helper returns either "bytes written" or "-1 on
** error", and the outer code aggregates that. Inlining
** the write call would mix the convention.
*/
static int	ftpf_write_char(char c)
{
	if (write(1, &c, 1) < 0)
		return (-1);
	return (1);
}

/*
** ftpf_step
** ---------
** Handles ONE piece of the format string per call. A piece
** is either:
**   - a "%X" conversion (handed off to ftpf_handle_format), or
**   - a single literal byte (handed off to ftpf_write_char).
**
** The condition `fmt[*i] == '%' && fmt[*i + 1]` says
** "we're at a '%' AND there's something after it." If the
** '%' is the very last byte of the format string, we treat
** it as a literal (no conversion to do).
**
** WHY THIS HELPER EXISTS
** Pulled out for readability and to keep `ftpf_process`
** under the 25-line limit.
*/
static int	ftpf_step(const char *fmt, int *i, va_list ap)
{
	if (fmt[*i] == '%' && fmt[*i + 1])
		return (ftpf_handle_format(fmt, i, ap));
	return (ftpf_write_char(fmt[(*i)++]));
}

/*
** ftpf_process
** ------------
** The main loop. Walks the format string from left to
** right, calling `ftpf_step` for each piece, accumulating
** the byte count.
**
** ERROR HANDLING
** If any step returns negative (write failure), we abort
** the whole printf with -1. Otherwise we add the step's
** return value to `count`.
**
** WHY `i` IS PASSED BY POINTER
** Because `ftpf_step` (and below it `ftpf_handle_format`,
** and below that the parser) all advance `i` themselves —
** by 1 for a literal byte, by however-many for a '%'
** spec. We let them mutate our index instead of trying to
** "guess" how far to advance based on their return.
*/
static int	ftpf_process(const char *fmt, va_list ap)
{
	int	i;
	int	count;
	int	res;

	i = 0;
	count = 0;
	while (fmt[i])
	{
		res = ftpf_step(fmt, &i, ap);
		if (res < 0)
			return (-1);
		count += res;
	}
	return (count);
}

/*
** ft_printf — public entry point
** ------------------------------
** 1. Reject NULL format string up front.
** 2. Initialize the variadic cursor with `va_start`.
** 3. Run the main processor.
** 4. Tear down the cursor with `va_end`.
** 5. Return the total bytes written, or -1 on error.
**
** WHY `va_end` STILL RUNS ON ERROR
** Because we capture `ftpf_process`'s return into `res`
** FIRST, then run `va_end`, then return. We never skip
** the cleanup. (If we returned `ftpf_process(...)`
** directly, we'd skip `va_end` on every call. That would
** technically still work on Linux, but would be a portable
** bug.)
*/
int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		res;

	if (!format)
		return (-1);
	va_start(ap, format);
	res = ftpf_process(format, ap);
	va_end(ap);
	return (res);
}
