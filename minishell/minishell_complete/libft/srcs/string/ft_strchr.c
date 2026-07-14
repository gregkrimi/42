/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:42:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strchr
** ---------
** Searches the string `s` for the first occurrence of the
** character `c`. Returns a pointer to that byte inside `s`,
** or NULL if `c` is not present.
**
** Mirrors libc's `strchr` from `<string.h>`.
**
** WHY THE PARAMETER `c` IS AN `int`, NOT A `char`
** Same reason as the `is*` family: matches the libc convention
** so this is a drop-in replacement, and the wider type lets us
** handle the special "empty string" case below.
**
** WHY THE CAST TO `unsigned char`
** Inside the function we cast `c` to `unsigned char` and store
** it in `ch`, then compare against `(unsigned char)s[i]`.
** Reason: on platforms where `char` is signed, a byte like
** 0xC3 (part of a UTF-8 sequence) gets stored as a negative
** number. Comparing a positive `int c` against a negative
** `char s[i]` directly would never match. Going through
** `unsigned char` makes both sides agree on "this is just a
** byte, codes 0-255".
**
** WHY THE LOOP USES INDEXING (`s[i]`) INSTEAD OF POINTER ARITH
** Two equivalent ways to walk a string in C:
**   - indexed:   `i = 0; while (s[i]) i++;`
**   - pointer:   `while (*s) s++;`
** Both compile to nearly identical code. We use the indexed
** form because the libft project — and many norm enforcers —
** prefer the more explicit, easier-to-read variant.
**
** WHY THE `if (ch == '\0')` AT THE END
** The standard says `strchr(s, '\0')` should return a pointer
** to the terminating null byte itself, not NULL. Our main loop
** stops *before* checking the null byte (the condition is
** `s[i] != '\0'`), so if the caller searches for `'\0'`, we
** never matched it inside the loop. The post-loop check fixes
** that: `s[i]` at this point IS the null byte, so we return
** its address. This subtlety matters when callers use
** `ft_strchr` to locate end-of-string.
**
** WHY THE `(char *)` CAST ON THE RETURN
** We declared the input as `const char *` (we promise not to
** modify it). The return type is `char *` (no const) because
** the libc convention is that callers may want to write
** through the returned pointer. The cast peels off the const,
** which is the standard library's same trick. It's not pretty,
** but it's how the C standard defines this family of functions.
**
** RETURN VALUE
** Pointer to the first occurrence of `c` in `s`, OR pointer to
** the trailing '\0' if `c == 0`, OR NULL if `c` is absent.
*/

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	size_t			i;
	unsigned char	ch;

	ch = (unsigned char)c;
	i = 0;
	while (s[i] != '\0')
	{
		if ((unsigned char)s[i] == ch)
			return ((char *)&s[i]);
		i++;
	}
	if (ch == '\0')
		return ((char *)&s[i]);
	return (NULL);
}
