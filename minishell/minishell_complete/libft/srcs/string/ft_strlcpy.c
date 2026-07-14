/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strlcpy
** ----------
** Safer cousin of `strcpy`. Copies up to `dstsize - 1` bytes
** from `src` into `dst`, then null-terminates `dst`.
** Returns the LENGTH OF SRC (not the number of bytes copied),
** which is what lets callers detect truncation.
**
** Mirrors BSD's `strlcpy`. Different behavior from the libc
** `strcpy`/`strncpy` family — read carefully.
**
** WHY NOT JUST USE `strcpy`?
** `strcpy(dst, src)` will happily overflow `dst` if `src` is
** longer than the destination buffer. This is the classic
** buffer-overflow bug behind countless security CVEs.
**
** WHY NOT JUST USE `strncpy`?
** `strncpy(dst, src, n)` is safer than `strcpy` but has its
** own pitfalls: it does NOT guarantee null termination if
** `src` is `n` bytes or longer, AND it pads short sources
** with zeros up to `n` bytes (wasteful for large buffers).
** `strlcpy` fixes both: always null-terminates, never pads.
**
** PARAMETER `dstsize` IS THE TOTAL BUFFER SIZE
** This is the size of the destination buffer in bytes,
** INCLUDING the room for the trailing '\0'. Callers typically
** pass `sizeof(buf)` for stack arrays, or the size they
** allocated on the heap. Passing 0 is allowed: the function
** does nothing and returns `src_len` so the caller can find
** out how big a buffer they actually need.
**
** STEP BY STEP
**
** 1. MEASURE SRC
**    `src_len = ft_strlen(src);` — we need this for the
**    return value and we'll see why we measure it up front
**    in step 5.
**
** 2. ZERO-DESTINATION CASE
**    `if (dstsize == 0) return (src_len);` — caller passed a
**    zero-length buffer. We can't even write a terminator.
**    We just return how long `src` would have been.
**
** 3. COPY LOOP
**    `while (src[i] != '\0' && i + 1 < dstsize)`
**    Copy bytes one at a time as long as:
**    a) we haven't hit the end of src, AND
**    b) we still have room in dst for AT LEAST one more
**       data byte plus the terminator (`i + 1 < dstsize`
**       means "after writing this byte we'll still have at
**       least 1 byte left for the '\0'").
**
** 4. TERMINATE
**    `dst[i] = '\0';` — always. Even if we copied 0 bytes,
**    even if we ran out of room mid-string. `dst` always
**    ends with a null after this function.
**
** 5. RETURN SRC_LEN, NOT THE COPY COUNT
**    This is the genius of `strlcpy`. Callers can compare:
**       `if (ft_strlcpy(buf, name, sizeof(buf)) >= sizeof(buf))`
**    If the return is >= the buffer size, the source was
**    too big and the result was truncated. They learn this
**    from one return value, no second `strlen` call needed.
**
** RETURN VALUE
** The length of `src` (NOT the number of bytes written).
*/

#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;
	size_t	src_len;

	src_len = ft_strlen(src);
	if (dstsize == 0)
		return (src_len);
	i = 0;
	while (src[i] != '\0' && i + 1 < dstsize)
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (src_len);
}
