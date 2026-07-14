/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:38:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_itoa — OVERVIEW
** ==================
** Converts the integer `n` to a freshly-allocated decimal
** string. Returns the string, or NULL if allocation fails.
** Caller frees.
**
** Examples:
**   `ft_itoa(0)`           → "0"
**   `ft_itoa(42)`          → "42"
**   `ft_itoa(-7)`          → "-7"
**   `ft_itoa(-2147483648)` → "-2147483648"  (INT_MIN works!)
**
** The function name is "itoa" — the inverse of "atoi" —
** "integer to ASCII".
**
** WHY THE TWO-PASS DESIGN
** We need to know how many bytes to allocate before we
** start writing characters. Decimal digits don't have a
** fixed length: 0 is 1 char, -2147483648 is 11 chars. So
** we have a helper that COUNTS first, then we allocate
** exactly that many bytes plus 1 for '\0', then we fill
** in the digits.
**
** WHY USE `long` INTERNALLY INSTEAD OF JUST `int`
** This is the most subtle part of the function. Look at
** the "negate the negative" pattern:
**
**     if (n < 0)
**         n = -n;
**
** For most negative ints this works fine: -5 becomes 5.
** But on a typical 32-bit `int`, the range is asymmetric:
** -2147483648 to +2147483647. The minimum is one step
** further negative than the maximum is positive. So
** `-(INT_MIN)` would have to be 2147483648 — a value that
** doesn't fit in `int`. The negation overflows and gives
** us back INT_MIN!
**
** Concretely: if we tried this with `int n`:
**     n = INT_MIN;     // n is -2147483648
**     n = -n;          // intended +2147483648, actual: -2147483648
** The body would loop forever (n stays negative).
**
** Fix: copy `n` into a `long` first. `long` is 64-bit on
** 42's target, so it has plenty of room for +2147483648,
** and the negation works correctly.
*/

#include "libft.h"

/*
** count_digits
** ------------
** Returns the number of CHARACTERS the decimal representation
** of `n` will occupy, INCLUDING a leading '-' for negative
** values. So count_digits(0) is 1, count_digits(42) is 2,
** count_digits(-7) is 2 ("-" plus "7"), and
** count_digits(-100) is 4.
**
** WHY `n == 0` IS A SPECIAL CASE
** Most numbers have at least one digit, but the standard
** "divide by 10 until you hit zero" loop never enters when
** n is already zero. So we hard-code that one byte for "0".
**
** THE LOOP — DIVIDING BY 10 TO COUNT DIGITS
**     while (n > 0) { n /= 10; len++; }
** Each pass strips one digit off the right of n:
**     147 → 14 → 1 → 0  (3 passes, 3 digits)
** This is the textbook "how many decimal digits" algorithm.
**
** WHY WE NEGATE NEGATIVE INPUT FIRST
** The loop only counts positive remainders. If we started
** with a negative `n`, dividing by 10 in C either rounds
** toward zero (well-defined since C99) or it produces
** weird signs depending on the compiler version. Cleanest
** approach: count the '-' character, then negate `n` so
** the rest of the function only deals with positives.
*/
static size_t	count_digits(long n)
{
	size_t	len;

	if (n == 0)
		return (1);
	len = 0;
	if (n < 0)
	{
		len++;
		n = -n;
	}
	while (n > 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}

/*
** ft_itoa — main entry
** --------------------
**
** STEP 1 — WIDEN TO long
** `nbr = (long)n;` — copying the int into a `long` so the
** subsequent negation can't overflow (see the OVERVIEW
** comment for why this matters).
**
** STEP 2 — MEASURE
** `len = count_digits(nbr);` — find out how many bytes
** we need. This includes the '-' for negatives.
**
** STEP 3 — ALLOCATE
** `len + 1` bytes: `len` for the digits/sign, +1 for the
** trailing '\0'. Same +1 pattern as `ft_strdup`.
**
** STEP 4 — TERMINATE NOW
** `str[len] = '\0';` — write the terminator first. Why
** first? Because we're about to fill `str` from the END
** moving backwards (the digit-extraction loop produces
** digits in reverse order). Writing the terminator now
** means we don't have to remember to do it later, and it
** anchors the right end of the string.
**
** STEP 5 — ZERO IS A SPECIAL CASE
** `if (nbr == 0) str[0] = '0';`
** count_digits returned 1 for zero, we allocated 2 bytes
** and wrote '\0' at index 1. Now we need to put a '0' at
** index 0 manually because the digit-extraction loop
** below skips when nbr is already 0.
**
** STEP 6 — HANDLE THE SIGN
** `if (nbr < 0) { str[0] = '-'; nbr = -nbr; }`
** Write the '-' at the leftmost position, then flip nbr
** positive so the rest of the algorithm works on a
** positive number. Because `nbr` is `long`, the negation
** is safe even for INT_MIN.
**
** STEP 7 — FILL DIGITS, BACKWARDS
**     while (nbr > 0)
**         str[--len] = (char)('0' + (nbr % 10)),
**         nbr /= 10;
**
** Each iteration:
**   - Take `nbr % 10` to get the LAST decimal digit.
**     For 147, that's 7.
**   - Add '0' to convert it to a character ('0'+7 = '7').
**   - Pre-decrement `len` and write at that index. So we
**     fill str[len-1], then str[len-2], etc., going
**     backwards toward index 0 (or 1 if there's a sign).
**   - Divide nbr by 10 to drop the digit we just used.
**     147 → 14, then next iteration takes 4, etc.
**
** Why backwards? Because `nbr % 10` gives us digits from
** least-significant to most-significant — exactly the
** opposite order from how we want them in the string.
** Writing them right-to-left undoes the reversal.
**
** RETURN VALUE
** Pointer to the new string, or NULL on allocation failure.
*/
char	*ft_itoa(int n)
{
	long	nbr;
	size_t	len;
	char	*str;

	nbr = (long)n;
	len = count_digits(nbr);
	str = (char *)malloc((len + 1) * sizeof(char));
	if (!str)
		return (NULL);
	str[len] = '\0';
	if (nbr == 0)
		str[0] = '0';
	if (nbr < 0)
	{
		str[0] = '-';
		nbr = -nbr;
	}
	while (nbr > 0)
	{
		str[--len] = (char)('0' + (nbr % 10));
		nbr /= 10;
	}
	return (str);
}
