/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:41:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_memchr
** ---------
** Searches the first `n` bytes of memory region `s` for the
** byte `c`. Returns a pointer to the first match, or NULL
** if not found within `n` bytes.
**
** Mirrors libc's `memchr` from `<string.h>`.
**
** HOW THIS DIFFERS FROM `ft_strchr`
** `ft_strchr` works on null-terminated STRINGS — it stops
** when it hits '\0', regardless of how many bytes have been
** scanned. `ft_memchr` works on RAW MEMORY of fixed length
** — it stops only after `n` bytes, ignoring null bytes
** inside the region.
**
** When you'd use this:
** - Searching binary data that might legally contain '\0'
**   bytes (file contents, network buffers, anything that
**   isn't a C string).
** - Finding the end of a line in a buffer where the line
**   is delimited by '\n' but the buffer length is known
**   in advance (think: parsing HTTP responses).
**
** PARAMETER `c` IS `int` BUT WE USE LOW BYTE ONLY
** Same convention as `memset`/`strchr`: the C standard
** specifies `int` for legacy reasons, but only the low 8
** bits matter. The cast `ch = (unsigned char)c` extracts
** them safely.
**
** STEP BY STEP
**
** 1. CAST TO byte pointers, capture the search byte.
**
** 2. WALK exactly `n` bytes (no early termination on '\0',
**    because raw memory might legitimately contain zeros).
**
** 3. RETURN ON FIRST MATCH. We cast away the const because
**    the libc convention says callers may want to mutate
**    through the returned pointer.
**
** 4. RETURN NULL IF NEVER FOUND.
**
** WHY NO NULL CHECK ON `s`
** Same as `memset` and `memcpy`: the libc convention is to
** trust the caller. A NULL `s` with `n > 0` will crash;
** with `n == 0` it returns NULL trivially without
** dereferencing. We don't add defensive checks that libc
** doesn't.
**
** RETURN VALUE
** Pointer to the first byte equal to `c` in the first `n`
** bytes of `s`, or NULL if absent.
*/

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t				i;
	const unsigned char	*p;
	unsigned char		ch;

	p = (const unsigned char *)s;
	ch = (unsigned char)c;
	i = 0;
	while (i < n)
	{
		if (p[i] == ch)
			return ((void *)&p[i]);
		i++;
	}
	return (NULL);
}
