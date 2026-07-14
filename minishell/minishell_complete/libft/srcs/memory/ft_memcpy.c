/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:41:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_memcpy
** ---------
** Copies `n` bytes from `src` to `dst`. Returns `dst`.
**
** Mirrors libc's `memcpy` from `<string.h>`.
**
** WHY THIS IS DIFFERENT FROM `ft_strdup` OR `ft_strjoin`
** Those are STRING functions: they care about null
** terminators and produce valid C strings. `ft_memcpy`
** is a MEMORY function: it copies exactly `n` raw bytes
** without caring what's in them. You can use it to copy
** strings (just include the terminator in `n`), but you
** can also use it to copy structs, arrays of integers,
** binary data — anything.
**
** A CRITICAL CAVEAT: NO OVERLAP
** `memcpy`'s contract says "the regions must not overlap".
** If you call `memcpy(buf+1, buf, 5)` to shift a string
** right by one, you'll get garbage in the middle because
** the early writes corrupt the bytes that haven't been
** read yet. The companion function `ft_memmove` handles
** overlapping regions correctly. Use `memcpy` only when
** you're sure there's no overlap; use `memmove` when in
** doubt.
**
** WHY THE NULL-CHECK CONDITION IS `dst && src` BOTH NULL
** Look closely: `if (!dst && !src) return (NULL);` —
** that's BOTH being NULL, not EITHER. The convention is
** that this exact case is undefined-but-tolerable: don't
** crash, just return NULL. If only one of them is NULL,
** that's caller error and we let it crash, matching libc
** behavior.
**
** WHY THE CASTS
** Same reasoning as `ft_memset`: we receive `void *`,
** but to actually walk memory byte by byte we need a
** concrete pointer type. `unsigned char *` for the
** destination (we'll write through it) and
** `const unsigned char *` for the source (read-only,
** preserves the const promise from the parameter).
**
** STEP BY STEP
**
** 1. NULL CHECK (both NULL → return NULL).
** 2. CAST both pointers to byte-pointer types.
** 3. LOOP `n` times, copying byte by byte.
** 4. RETURN `dst`, the original pointer (libc convention).
**
** ABOUT THE LOOP'S PERFORMANCE
** A real libc `memcpy` is hand-tuned to copy 8 bytes at a
** time on 64-bit systems, with SIMD acceleration for
** large blocks. Our byte-by-byte loop is much slower in
** absolute terms but identical in correctness. Norm-
** bounded code can't reach for those tricks.
**
** RETURN VALUE
** `dst`, or NULL if both inputs were NULL.
*/

#include "libft.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t				i;
	unsigned char		*d;
	const unsigned char	*s;

	if (!dst && !src)
		return (NULL);
	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}
