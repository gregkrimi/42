/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:37:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_isalpha
** ----------
** Tests whether the byte `c` is a letter (A-Z or a-z) in the ASCII set.
**
** WHY THIS FUNCTION EXISTS
** A program reading user input often needs to know "is this byte
** something a human typed as part of a word?" The standard libc
** answer is `<ctype.h>`'s `isalpha`. Because the libft project
** forbids using libc functions outside a tiny allow-list, we
** rebuild the same primitive ourselves.
**
** PARAMETER TYPE — WHY `int` AND NOT `char`?
** This matches the libc convention. The reason it's `int` is
** historical but still important: `isXX` family functions must be
** able to receive the value `EOF` (typically -1) returned by
** `getc`/`getchar` without ambiguity. A `char` could be signed or
** unsigned depending on the platform, which would make `EOF`
** indistinguishable from the byte `0xFF` if `char` were unsigned.
** Promoting to `int` sidesteps that whole class of bugs. Even
** though we don't return `EOF` here, we keep the prototype
** consistent so a future-you can drop in `ft_isalpha` anywhere
** the libc `isalpha` would have worked.
**
** WHY THE TWO RANGES
** The ASCII table puts the 26 uppercase letters at codes 65-90
** ('A'-'Z') and the 26 lowercase letters at codes 97-122 ('a'-'z').
** The two ranges are NOT contiguous; there are six "gap" bytes in
** between (`[`, `\`, `]`, `^`, `_`, backtick) at codes 91-96, so
** we cannot test a single range — two ranges, OR'd together.
**
** WHY USE CHARACTER LITERALS LIKE 'A' INSTEAD OF NUMBERS LIKE 65?
** They compile to the exact same machine code, but `'A'` reads as
** "an uppercase A" while `65` would force the reader to remember
** ASCII codes by heart. Always prefer the character form when the
** intent is "this is a letter".
**
** RETURN VALUE
** Returns 1 if `c` is a letter, 0 otherwise. The libc `isalpha`
** returns "non-zero" rather than specifically 1; we tighten that
** to exactly 1 for predictability (so callers can do
** `if (ft_isalpha(x) == 1)` without surprises).
*/

#include "libft.h"

int	ft_isalpha(int c)
{
	if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
		return (1);
	return (0);
}
