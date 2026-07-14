/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:41:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_memcmp
** ---------
** Compares the first `n` bytes of `s1` and `s2`. Returns:
**   0   if the bytes are equal up to that point,
**  <0   if the first differing byte is smaller in `s1`,
**  >0   if the first differing byte is smaller in `s2`.
**
** Mirrors libc's `memcmp` from `<string.h>`.
**
** HOW THIS DIFFERS FROM `ft_strncmp`
** Sibling function, almost the same body, with one key
** difference:
**   - `strncmp` stops early if it hits a '\0' in EITHER
**     string. It's for null-terminated text.
**   - `memcmp` does NOT stop on '\0'. It compares all `n`
**     bytes regardless of content. It's for binary data.
**
** This matters when comparing structs: a struct's padding
** bytes may legitimately contain zeros, and `strncmp` would
** stop at the first one and report false equality between
** structs that aren't actually equal.
**
** WHY THE BYTE-POINTER PATTERN AGAIN
** Same as the rest of the `mem*` family: cast to
** `const unsigned char *` to walk byte by byte. The
** unsigned-vs-signed reasoning is the same as in
** `ft_strncmp`: byte values 128-255 must compare correctly.
**
** STEP BY STEP
**
** 1. CAST TO `const unsigned char *`.
**
** 2. WALK `n` BYTES.
**
** 3. ON FIRST DIFFERENCE, RETURN THE BYTE DIFFERENCE.
**    The sign tells the caller which side was smaller; the
**    magnitude doesn't matter. (Most callers only check
**    against zero / sign.)
**
** 4. IF WE WALKED THE WHOLE LENGTH WITHOUT A DIFFERENCE,
**    RETURN 0. That's the "equal" answer.
**
** RETURN VALUE
** 0 for equal-up-to-`n`, negative if `s1 < s2` byte-wise,
** positive otherwise.
*/

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t				i;
	const unsigned char	*p1;
	const unsigned char	*p2;

	p1 = (const unsigned char *)s1;
	p2 = (const unsigned char *)s2;
	i = 0;
	while (i < n)
	{
		if (p1[i] != p2[i])
			return (p1[i] - p2[i]);
		i++;
	}
	return (0);
}
