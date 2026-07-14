/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_printf_bonus.h — THE INTERFACE OF MY ft_printf
** =================================================
**
** This is the public header for the ft_printf project. It
** declares the two helper structs (`t_fmt`, `t_numfmt`)
** and every internal function the implementation uses.
**
** WHAT ft_printf DOES, BRIEFLY
** ft_printf is a rebuild of libc's `printf`. It accepts a
** format string with `%`-conversions and a variable number
** of arguments, then assembles the output and writes it to
** stdout. So `ft_printf("hi %s, you are %d", "Alice", 30)`
** writes "hi Alice, you are 30".
**
** SUPPORTED CONVERSIONS
**   %c   — single character
**   %s   — null-terminated string
**   %p   — pointer (in lowercase hex with "0x" prefix)
**   %d   — signed decimal integer
**   %i   — synonym for %d
**   %u   — unsigned decimal integer
**   %x   — unsigned hex, lowercase
**   %X   — unsigned hex, uppercase
**   %%   — literal '%'
**
** SUPPORTED FLAGS, WIDTH, PRECISION
**   `-`  — left-justify within width
**   `0`  — pad with zeros (numbers only)
**   `#`  — alternate form: prepend "0x"/"0X" to %x/%X
**   ` `  — leading space on positive numbers
**   `+`  — leading sign on numbers
**   <N>  — minimum field width (e.g. %10d)
**   .<N> — precision (digits for numbers, max length for %s)
**
** ARCHITECTURE — TWO STRUCTS, FOUR LAYERS
**
** Layer 1 — the public entry point
**   `ft_printf` lives in ft_printf.c. Walks the format
**   string char by char, dispatches each `%...` to the
**   parser/printer pipeline, returns the total bytes
**   written.
**
** Layer 2 — the parser
**   `ftpf_parse_format` reads a `%...spec` segment of the
**   format string and fills a `t_fmt` struct with all the
**   options it found (flags, width, precision, the
**   conversion letter). Stops the moment it sees the
**   conversion letter.
**
** Layer 3 — the dispatch
**   `ftpf_print_conv` looks at `f->spec` and calls the
**   right per-conversion printer (`ftpf_print_signed`,
**   `ftpf_print_str`, etc.).
**
** Layer 4 — the per-conversion printers
**   Each printer knows how to format ONE kind of argument.
**   They share `ftpf_num_print` for the heavy lifting of
**   number formatting (padding, signs, prefixes, etc.).
**
** WHY TWO STRUCTS — t_fmt vs t_numfmt
**   `t_fmt` holds what we PARSED from the format string.
**   It's input to the printers.
**   `t_numfmt` holds intermediate computed lengths for
**   number formatting (digit count, prefix length, padding
**   counts). It's a private "scratchpad" used only inside
**   `ftpf_num_print` and its helpers.
**
** WHY THE `ftpf_` PREFIX ON INTERNAL FUNCTIONS
** "ftpf" is short for "ft printf". Everything in the
** library that isn't the public `ft_printf` itself uses
** the prefix, both to namespace these names away from
** anything else in the project and to make their internal
** nature obvious at a glance.
*/

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

/*
** SYSTEM INCLUDES
**   <stdarg.h> — the variadic-argument machinery
**                (`va_list`, `va_start`, `va_arg`, `va_end`).
**                Without this we can't read the `...`
**                arguments. Used in `ft_printf.c` and
**                `ft_printf_bonus_dispatch.c`.
**   "libft.h"  — gives us `ft_strlen`, `ft_isdigit`,
**                `ft_calloc`, etc. ft_printf is built ON
**                TOP of libft, not duplicating its work.
*/
# include <stdarg.h>
# include "libft.h"

/*
** t_fmt — THE PARSED FORMAT SPECIFIER
** -----------------------------------
** One instance is created per `%...` directive in the
** format string. Filled by the parser, consumed by the
** printers. Each field corresponds to one feature of the
** specifier syntax:
**
**   minus, zero, hash, space, plus
**       Boolean flags (0 or 1) for the five printf flag
**       characters: '-', '0', '#', ' ', '+'.
**
**   width
**       Minimum field width. If the formatted output is
**       shorter than this, padding is added.
**
**   precision
**       Meaning depends on conversion: for %d/%i/%u/%x/%X
**       it's the minimum digit count (zero-padded on the
**       left). For %s it's the maximum length to print.
**
**   has_precision
**       A separate flag because precision == 0 has a
**       distinct meaning (e.g. `%.0d` of value 0 prints
**       NOTHING) and we have to distinguish "user wrote
**       precision 0" from "user didn't write any precision."
**
**   spec
**       The conversion letter ('c', 's', 'd', etc.). Set
**       by the parser at the very end.
*/
typedef struct s_fmt
{
	int		minus;
	int		zero;
	int		hash;
	int		space;
	int		plus;
	int		width;
	int		precision;
	int		has_precision;
	char	spec;
}	t_fmt;

/*
** t_numfmt — INTERMEDIATE STATE FOR NUMBER FORMATTING
** ---------------------------------------------------
** Used internally by `ftpf_num_print` (and only there) to
** carry around the seven length values the formatting
** layout depends on. Splitting these into a struct keeps
** the helper signatures short — without it, every helper
** would take 7 separate parameters, blowing past norm
** limits.
**
**   sign       Optional leading sign character ('+', '-',
**              ' '), or 0 if no sign is to be printed.
**   prefix     Optional leading prefix ("0x", "0X"), or
**              NULL.
**   digits     Heap-allocated digit string (e.g. "147" or
**              "ff42"). Caller frees after num_print
**              returns.
**   d_len      Length of `digits` to actually print.
**              Sometimes set to 0 (e.g. value is 0 with
**              precision 0 — prints nothing).
**   pre_len    Length of `prefix`.
**   zeros      Number of '0' chars to add for precision
**              (left-pad zeros that come AFTER the sign
**              and prefix but BEFORE the digits).
**   pad        Number of width-padding bytes (spaces or
**              zeros, depending on flags).
**   total      The total content length (sign + prefix +
**              zeros + digits), used to decide how much
**              padding is needed.
*/
typedef struct s_numfmt
{
	char		sign;
	const char	*prefix;
	char		*digits;
	int			d_len;
	int			pre_len;
	int			zeros;
	int			pad;
	int			total;
}	t_numfmt;

/* parsing */
void	ftpf_fmt_init(t_fmt *f);
void	ftpf_parse_flags(const char *s, int *i, t_fmt *f);
void	ftpf_parse_width(const char *s, int *i, t_fmt *f);
void	ftpf_parse_precision(const char *s, int *i, t_fmt *f);
int		ftpf_parse_format(const char *s, int *i, t_fmt *f);

/* utils */
int		ftpf_putnchar(char c, int n);
char	*ftpf_utoa_base(unsigned long n, const char *base);

/* generic number output */
int		ftpf_num_print(t_fmt *f, char sign,
			const char *prefix, char *digits);

/* char / str / % */
int		ftpf_print_char(t_fmt *f, char c);
int		ftpf_print_str(t_fmt *f, const char *s);
int		ftpf_print_percent(t_fmt *f);

/* numbers */
int		ftpf_print_signed(t_fmt *f, int n);
int		ftpf_print_unsigned(t_fmt *f, unsigned int n);
int		ftpf_print_hex(t_fmt *f, unsigned int n, int uppercase);
int		ftpf_print_ptr(t_fmt *f, void *ptr);

/* dispatch */
int		ftpf_print_conv(t_fmt *f, va_list ap);

#endif
