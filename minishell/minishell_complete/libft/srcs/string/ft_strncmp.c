/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strncmp
** ----------
** Compares at most the first `n` bytes of `s1` and `s2`.
** Returns:
**   0   if the strings are equal up to that point,
**  <0   if `s1` is "less than" `s2` (first differing byte is
**       smaller in `s1`),
**  >0   if `s1` is "greater than" `s2`.
**
** Mirrors libc's `strncmp` from `<string.h>`.
**
** WHY THE BOUND `n` MATTERS
** Plain `strcmp` walks both strings until it finds a
** difference or hits a null terminator. `strncmp` adds a
** safety bound: stop after at most `n` bytes regardless. This
** lets you compare prefixes ("does this string start with
** 'http://'?") without first checking lengths, and protects
** against unterminated buffers.
**
** WHY THE CAST TO `const unsigned char *`
** Same reason as `ft_strchr`: on platforms where `char` is
** signed, byte values 128-255 (high bit set) become negative.
** A negative `char` minus a positive `char` would give the
** wrong ordering. Casting to `unsigned char` makes the
** subtraction return the difference between byte values
** 0-255, which is what callers expect. This is critical for
** `ft_strncmp` to behave exactly like libc's `strncmp` on
** UTF-8 input or any non-ASCII bytes.
**
** WHY WE RETURN `str1[i] - str2[i]`
** Standard library convention: the return value is non-zero
** when the strings differ, with the SIGN telling you which is
** "smaller" lexicographically. The exact magnitude doesn't
** matter for most callers (everyone tests `< 0`, `> 0`, or
** `== 0`), but the byte difference is the cheapest answer
** that satisfies the ordering contract.
**
** WHY THE LOOP CONDITION HAS A `||`
** `while (i < n && (str1[i] != '\0' || str2[i] != '\0'))`
** This stops the loop in any of these cases:
**   - we've compared `n` bytes (`i < n` becomes false), OR
**   - BOTH strings have ended at the same time (both bytes
**     are '\0' so neither side of the OR is true).
** If only ONE string ended, we keep going: that's the case
** where one string is a prefix of the other (e.g. "abc" vs
** "abcd"). The loop will compare the '\0' on the shorter
** side against the next char on the longer one and return a
** nonzero difference, correctly reporting "abc < abcd".
**
** WHY i STARTS AT 0 AND THE COMPARISON DOESN'T NEED A SEPARATE
** "BOTH STRINGS EQUAL UP TO HERE" CHECK
** If we exit the loop normally, it means we never found a
** differing byte within the bound. By definition the strings
** match up to that point, so we return 0.
**
** RETURN VALUE
** 0 for equal-up-to-`n`, negative for `s1 < s2`, positive for
** `s1 > s2`.
*/

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t				i;
	const unsigned char	*str1;
	const unsigned char	*str2;

	str1 = (const unsigned char *)s1;
	str2 = (const unsigned char *)s2;
	i = 0;
	while (i < n && (str1[i] != '\0' || str2[i] != '\0'))
	{
		if (str1[i] != str2[i])
			return (str1[i] - str2[i]);
		i++;
	}
	return (0);
}
