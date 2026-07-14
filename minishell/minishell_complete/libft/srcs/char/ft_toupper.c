/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_toupper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:44:12 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_toupper
** ----------
** If `c` is a lowercase letter (a-z), returns the uppercase
** version. Otherwise returns `c` unchanged.
**
** WHY 32?
** Look at the ASCII codes: 'a' is 97, 'A' is 65; 'b' is 98,
** 'B' is 66; ... 'z' is 122, 'Z' is 90. Every lowercase letter
** sits exactly 32 codes higher than its uppercase counterpart.
** This is not a coincidence: the original ASCII designers laid
** the table out so the difference is a single bit (bit 5, value
** 32). Subtracting 32 flips that bit off and turns lowercase
** into uppercase.
**
** BIT-FIDDLING ALTERNATIVE
** A more cryptic version would use `c & ~32` (clear bit 5),
** which works for letters but produces nonsense for any other
** byte. Our explicit subtraction is clearer and produces the
** identical result for the input range we accept.
**
** WHY WE RETURN `c` UNCHANGED FOR NON-LETTERS
** This matches libc's `toupper` contract: passing a digit or a
** symbol returns it unchanged. Callers can blindly run text
** through this function without first having to filter for
** letters.
**
** WHAT ABOUT NON-ASCII LETTERS?
** Letters from other scripts — Greek alpha, Cyrillic, Latin
** with accents — fall outside this function's scope. ASCII-only
** is intentional; full Unicode case-folding is a much harder
** problem that requires locale data. Don't reach for this
** function to uppercase "café".
**
** RETURN VALUE
** The uppercase equivalent of `c`, or `c` itself if it wasn't
** a lowercase letter.
*/

#include "libft.h"

int	ft_toupper(int c)
{
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}
