/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 09:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Two utility primitives shared by the per-conversion
** printers:
**   ftpf_putnchar     — write the same byte N times
**   ftpf_utoa_base    — convert an unsigned integer to a
**                       string in any base
**
** Plus one private helper, `ftpf_ulen`, used inside
** `ftpf_utoa_base` to count digits.
*/

#include "ft_printf_bonus.h"

/*
** ftpf_putnchar
** -------------
** Writes the single byte `c` to stdout `n` times. Used
** everywhere padding is needed (spaces, zeros).
**
** STEP BY STEP
**   total = 0;            // how many bytes we've written
**   while (n > 0) {
**       write 1 byte;     // each `write` may fail
**       total++;          // count it
**       n--;
**   }
**   return total;
**
** ON FAILURE
** If any of the `write` calls fails (e.g. broken pipe),
** return -1 immediately. The caller (typically a printer
** function) propagates this all the way up to the user's
** ft_printf call.
**
** WHY ONE BYTE AT A TIME
** A faster version would build an N-byte buffer and write
** it in one syscall. We don't do that here because it
** would require a stack buffer big enough for any
** plausible padding (which is hard to bound), or a
** malloc, which complicates the error path. The per-byte
** loop is plenty fast for typical printf use.
*/
int	ftpf_putnchar(char c, int n)
{
	int	total;

	total = 0;
	while (n > 0)
	{
		if (write(1, &c, 1) < 0)
			return (-1);
		total++;
		n--;
	}
	return (total);
}

/*
** ftpf_ulen — internal helper
** ---------------------------
** Returns how many characters the unsigned value `n` will
** occupy when written in base `base_len`. Examples:
**   ftpf_ulen(0,    10) → 1   (zero is one char)
**   ftpf_ulen(99,   10) → 2
**   ftpf_ulen(255,  16) → 2   (0xFF)
**   ftpf_ulen(256,  16) → 3   (0x100)
**
** ALGORITHM
** Start with len = 1 (every value is at least one digit).
** Repeatedly divide by the base, incrementing len each
** time, until n is too small to divide further.
**
**     while (n >= base_len) { n /= base_len; len++; }
**
** The condition `n >= base_len` is the right cutoff:
**   - If n is 0 to base_len-1, it's a single digit (we
**     already counted it as len = 1).
**   - If n is base_len or more, it has at least one more
**     digit beyond the first.
*/
static size_t	ftpf_ulen(unsigned long n, size_t base_len)
{
	size_t	len;

	len = 1;
	while (n >= base_len)
	{
		n /= base_len;
		len++;
	}
	return (len);
}

/*
** ftpf_utoa_base — UNSIGNED TO ASCII, ARBITRARY BASE
** --------------------------------------------------
** Converts the unsigned value `n` to a freshly-allocated
** string, written in the base defined by `base`. Returns
** the string, or NULL if allocation failed or `base` is
** invalid (length < 2).
**
** WHY "BASE" IS A STRING
** Instead of taking an integer base like `10` or `16`,
** we take the actual digit alphabet:
**   base 10 lowercase: "0123456789"
**   base 16 lowercase: "0123456789abcdef"
**   base 16 uppercase: "0123456789ABCDEF"
**   base 2:            "01"
**   base 32 weird:     anything you want, must be unique
**
** This makes hex easy: pass the right alphabet and we get
** the right case. Same code path for all bases.
**
** STEP BY STEP
**
** 1. MEASURE THE BASE.
**    `base_len = ft_strlen(base);`
**    `if (base_len < 2) return (NULL);`
**    Bases 0 or 1 don't make sense (you can't represent
**    numbers without at least two distinct symbols).
**
** 2. MEASURE THE OUTPUT.
**    `len = ftpf_ulen(n, base_len);` — see the helper.
**
** 3. ALLOCATE THE BUFFER.
**    `ft_calloc(len + 1, sizeof(char))` — `len` digits +
**    one terminator. We use calloc instead of malloc so
**    the terminator is automatically '\0'.
**
** 4. FILL THE STRING BACKWARDS.
**    `while (len--)` — predecrement loop. After the
**    decrement, `len` is the index we're about to write at.
**    
**    `str[len] = base[n % base_len];`
**    Take n modulo the base to get the LAST digit's value.
**    Use it as an index into the digit alphabet to get the
**    actual character. Store it at the current position.
**
**    `n /= base_len;` — strip the digit we just used,
**    leaving the remaining higher-order digits for the
**    next iteration.
**
**    Same backwards-fill trick as `ft_itoa`. Mod gives us
**    the LEAST-significant digit first; we want the
**    MOST-significant digit at index 0; writing right-to-
**    left undoes the reversal naturally.
**
** 5. RETURN.
**    The buffer is null-terminated (calloc) and contains
**    the digits in the right order.
**
** OWNERSHIP
** Caller frees the result.
*/
char	*ftpf_utoa_base(unsigned long n, const char *base)
{
	size_t			base_len;
	size_t			len;
	char			*str;

	base_len = ft_strlen(base);
	if (base_len < 2)
		return (NULL);
	len = ftpf_ulen(n, base_len);
	str = (char *)ft_calloc(len + 1, sizeof(char));
	if (!str)
		return (NULL);
	while (len--)
	{
		str[len] = base[n % base_len];
		n /= base_len;
	}
	return (str);
}
