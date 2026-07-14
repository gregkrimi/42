/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_dispatch.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ftpf_print_conv — THE CONVERSION DISPATCHER
** ===========================================
**
** This function is the centerpiece of the printer side. It
** takes a parsed `t_fmt` and a variadic-arg cursor, and
** routes execution to the right printer based on the
** conversion letter.
**
** WHY THIS IS THE ONLY PLACE THAT KNOWS ABOUT va_arg
** Each conversion expects a SPECIFIC C type, which it
** must request from the variadic cursor:
**     %c   → char    (but read as int — see below)
**     %s   → char *
**     %p   → void *
**     %d/i → int
**     %u   → unsigned int
**     %x/X → unsigned int
**     %%   → no argument consumed
**
** The C standard says that `va_arg(ap, T)` HAS to be
** called with the EXACT type the caller passed (with some
** integer-promotion rules). Get the type wrong and you
** read whatever bytes happen to be on the variadic stack,
** which is undefined behavior.
**
** Because the per-conversion printers each take typed
** parameters (`int`, `char *`, etc.) instead of `va_list`,
** we centralize the type-correct `va_arg` extraction here.
** The dispatch sees the spec letter, knows which type to
** pull, pulls it, and hands it to a printer.
**
** WHY %c USES `va_arg(ap, int)` THEN CASTS TO `char`
** This is the "default argument promotion" rule. When a
** function takes `...`, any `char` argument the caller
** passes is promoted to `int` automatically before being
** placed on the variadic stack. So even though the user
** wrote `ft_printf("%c", 'A')`, the variadic stack
** actually has an `int` there. We have to retrieve it as
** `int` then narrow back to `char`. Same applies to
** `short` → `int` and `float` → `double`.
**
** WHY THE CHAIN OF `if`s INSTEAD OF A JUMP TABLE
** A real libc dispatch typically uses a switch statement
** or a function-pointer lookup table (where the spec
** character indexes directly into an array). The norm
** forbids both `switch` and complex constant tables, so
** the if/else chain is what we have. It's slightly slower
** but clearly correct.
**
** WHY THE CHAIN ENDS WITH `return (0)`
** If the spec letter wasn't one of the supported ones
** (e.g. `%z` or `%q`), we silently print nothing. The C
** standard says behavior is undefined for unknown
** conversions; returning 0 is the most conservative
** choice. (libc typically prints the literal `%z` text in
** that case, but we don't try to mimic that.)
**
** RETURN VALUE
** Whatever the called printer returns: bytes written, or
** -1 on write failure.
*/

#include "ft_printf_bonus.h"

int	ftpf_print_conv(t_fmt *f, va_list ap)
{
	if (f->spec == 'c')
		return (ftpf_print_char(f, (char)va_arg(ap, int)));
	if (f->spec == 's')
		return (ftpf_print_str(f, va_arg(ap, char *)));
	if (f->spec == 'p')
		return (ftpf_print_ptr(f, va_arg(ap, void *)));
	if (f->spec == 'd' || f->spec == 'i')
		return (ftpf_print_signed(f, va_arg(ap, int)));
	if (f->spec == 'u')
		return (ftpf_print_unsigned(f, va_arg(ap, unsigned int)));
	if (f->spec == 'x')
		return (ftpf_print_hex(f, va_arg(ap, unsigned int), 0));
	if (f->spec == 'X')
		return (ftpf_print_hex(f, va_arg(ap, unsigned int), 1));
	if (f->spec == '%')
		return (ftpf_print_percent(f));
	return (0);
}
