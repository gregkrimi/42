/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:42:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_memmove — OVERVIEW
** =====================
** Copies `len` bytes from `src` to `dst`, just like `memcpy`,
** BUT correctly handles the case where the source and
** destination regions OVERLAP in memory. Returns `dst`.
**
** Mirrors libc's `memmove` from `<string.h>`.
**
** WHEN DO REGIONS OVERLAP?
** Most often when you're shifting bytes within the same
** buffer. Example:
**
**     char buf[] = "abcdef";
**     ft_memmove(buf + 1, buf, 5);
**
** This wants to shift "abcde" one byte to the right,
** producing "aabcde". Source = `buf` (offset 0), dest =
** `buf + 1`. Their byte ranges OVERLAP: positions 1-4 are
** in both. If you used a naive forward copy:
**
**     buf[1] = buf[0];  // 'a'  → buf is "aacdef"
**     buf[2] = buf[1];  // 'a'! → buf is "aaadef"
**     buf[3] = buf[2];  // 'a'! → buf is "aaaaef"
**     ...
**
** The first write to `buf[1]` corrupted the source byte for
** the second write. You'd end up with all 'a's instead of
** the intended right-shift. This is the classic
** "memcpy fails on overlap" bug.
**
** THE FIX: COPY DIRECTION DEPENDS ON OVERLAP DIRECTION
** If `dst > src`: the destination is to the RIGHT of the
** source. Forward copying would clobber later source bytes
** before reading them. We need to copy BACKWARDS (start
** at the end and walk down). The above example becomes:
**
**     buf[5] = buf[4];  // 'e' → buf is "abcdee"
**     buf[4] = buf[3];  // 'd' → buf is "abcdde"
**     buf[3] = buf[2];  // 'c' → buf is "abccde"
**     buf[2] = buf[1];  // 'b' → buf is "abbcde"
**     buf[1] = buf[0];  // 'a' → buf is "aabcde"
**
** Each write happens AFTER its corresponding read, so the
** source data is never corrupted before being copied.
**
** If `dst <= src`: the destination is to the LEFT (or
** equal). Forward copying is safe — we read each byte
** before any later byte gets written.
**
** IF dst == src, BOTH DIRECTIONS WORK
** The function is essentially a no-op when the two pointers
** are equal. Either direction does the right thing.
**
** WHY NOT JUST ALWAYS COPY BACKWARDS?
** It would work, but most callers don't have overlap.
** Backward copying is slightly less cache-friendly than
** forward (CPUs are optimized for forward access patterns),
** so we choose the right direction based on the situation.
*/

#include "libft.h"

/*
** copy_forward — helper used when dst <= src.
** Walks indices 0 to len-1, copying low addresses first.
*/
static void	copy_forward(unsigned char *d, const unsigned char *s,
		size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		d[i] = s[i];
		i++;
	}
}

/*
** copy_backward — helper used when dst > src.
** Walks indices len-1 down to 0, copying high addresses
** first. The pre-decrement (i-- before the assignment)
** is the standard trick for "loop from len-1 down to 0
** with a size_t counter that can't go negative".
*/
static void	copy_backward(unsigned char *d, const unsigned char *s,
		size_t len)
{
	size_t	i;

	i = len;
	while (i > 0)
	{
		i--;
		d[i] = s[i];
	}
}

/*
** ft_memmove — public entry point.
** 1. NULL guard (same convention as ft_memcpy: both NULL
**    is the only "soft" failure mode).
** 2. Cast both pointers to byte-pointer types.
** 3. Compare `d > s`. If so, copy backwards; else forward.
** 4. Return `dst`.
**
** WHY COMPARING POINTERS LIKE THIS IS LEGAL
** The C standard says comparing pointers with `<`, `>`, etc.
** is only defined when both point into the same array (or
** one past the end of the same array). For overlap
** detection that's exactly the case — if `dst` and `src`
** overlap, they're in the same memory region, so the
** comparison is well-defined.
**
** If they don't overlap (different allocations), the
** comparison is technically undefined behavior, but in
** practice every compiler implements it as a numeric
** address compare, and either branch produces correct
** results. So we don't worry about it.
*/
void	*ft_memmove(void *dst, const void *src, size_t len)
{
	unsigned char		*d;
	const unsigned char	*s;

	if (!dst && !src)
		return (NULL);
	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	if (d > s)
		copy_backward(d, s, len);
	else
		copy_forward(d, s, len);
	return (dst);
}
