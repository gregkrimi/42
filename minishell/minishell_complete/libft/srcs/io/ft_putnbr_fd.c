/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:38:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_putnbr_fd
** ------------
** Writes the integer `n` as a decimal string to fd `fd`.
** Handles negatives ("-42") and zero ("0") correctly.
** Different from `ft_itoa`: this writes directly to an fd
** instead of returning a heap-allocated string. No malloc,
** no free.
**
** ALGORITHM — RECURSION
** This is one of the libft functions where recursion is
** genuinely the cleanest fit. Think about how to print 147:
**     - First, print 14 (everything except the last digit).
**     - Then, print 7 (the last digit).
** And how to print 14?
**     - First, print 1.
**     - Then, print 4.
** And how to print 1? Just write the character '1'.
**
** That recursive structure maps directly to:
**     putnbr(n) {
**         if (n >= 10) {
**             putnbr(n / 10);   // all-but-last-digit
**             putnbr(n % 10);   // last digit (0..9)
**         } else {
**             write the single digit n
**         }
**     }
**
** Each call processes one digit. The recursion bottoms out
** when `n` is a single digit (0-9), and the calls return
** in reverse order, naturally writing the digits left-to-
** right.
**
** WHY THE `long nb`
** Same INT_MIN trap as in `ft_itoa`. If `n` is INT_MIN
** (-2147483648), then `n = -n` would overflow back to
** INT_MIN, the body would loop with negatives and break
** the algorithm. Widening to `long` first dodges that:
** `long` has plenty of room for +2147483648.
**
** STEP BY STEP (TRACE)
**
** Calling `ft_putnbr_fd(-42, 1)`:
**   1. nb = -42L, nb < 0, write '-' to fd 1, nb = 42.
**   2. nb >= 10, recurse with 42 / 10 = 4 and 42 % 10 = 2.
**      a. First call: ft_putnbr_fd(4, 1)
**         - nb = 4L, not negative.
**         - nb < 10, write '0' + 4 = '4' to fd 1.
**      b. Second call: ft_putnbr_fd(2, 1)
**         - nb = 2L.
**         - nb < 10, write '0' + 2 = '2' to fd 1.
**   3. Output is "-" + "4" + "2" = "-42". ✓
**
** WHY NOT JUST CALL `ft_itoa` AND THEN PRINT?
** Two reasons:
**   1. `ft_itoa` allocates. This function doesn't, which
**      matters when you're printing in a hot loop or
**      during error handling (where allocation may fail).
**   2. Some libft uses must work without `malloc` (write
**      to stderr from a signal handler, for instance).
**      A recursion-only printer always works.
**
** A NOTE ON RECURSION DEPTH
** Each recursive call uses one stack frame. An `int` has
** at most 11 decimal digits (counting the sign), so the
** recursion is at most 11 deep. No risk of stack overflow.
**
** RETURN VALUE
** None.
*/

#include "libft.h"

void	ft_putnbr_fd(int n, int fd)
{
	long	nb;

	nb = (long)n;
	if (nb < 0)
	{
		ft_putchar_fd('-', fd);
		nb = -nb;
	}
	if (nb >= 10)
	{
		ft_putnbr_fd((int)(nb / 10), fd);
		ft_putnbr_fd((int)(nb % 10), fd);
	}
	else
		ft_putchar_fd((char)('0' + nb), fd);
}
