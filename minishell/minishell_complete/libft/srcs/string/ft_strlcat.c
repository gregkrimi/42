/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strlcat
** ----------
** Sibling of `ft_strlcpy`. Appends `src` to the end of `dst`,
** producing the concatenation, but bounded so it cannot
** overflow `dst`. Returns the total length the result WOULD
** have been if there had been no truncation.
**
** Mirrors BSD's `strlcat`.
**
** CONTRACT — `dst` MUST ALREADY BE A VALID, NULL-TERMINATED
** STRING when this is called. If `dst` is uninitialized or
** missing its '\0', the function will read garbage and
** likely crash. Same precondition as libc's `strcat`.
**
** WHAT THE RETURN VALUE MEANS
** Returns `dstsize + src_len` if there was no room to append
** (truncation will have happened), or `strlen(initial_dst) +
** strlen(src)` if everything fit. The standard formula is
** "would-be length of the full concatenation". If the return
** is greater than `dstsize`, truncation occurred.
**
** STEP BY STEP
**
** 1. MEASURE BOTH STRINGS
**    `dst_len = ft_strlen(dst);` — find where dst ends.
**    `src_len = ft_strlen(src);` — find how much we'd add.
**
** 2. EARLY-EXIT FOR INVALID DST
**    `if (dstsize <= dst_len) return (dstsize + src_len);`
**    If dst is already longer than the buffer claims, we
**    can't append anything. The standard says to return
**    "what the length would have been", which in this odd
**    case is just `dstsize + src_len`. This branch is more
**    about defending against buggy callers than handling a
**    common case.
**
** 3. APPEND LOOP
**    `while (src[i] != '\0' && dst_len + i + 1 < dstsize)`
**    Walk through `src`. The condition says:
**      a) we haven't hit the end of src, AND
**      b) the position we're about to write at
**         (`dst_len + i`) is still within the buffer with
**         at least one byte left over for the terminator.
**    Each iteration writes one byte at `dst[dst_len + i]`
**    and advances `i`.
**
** 4. TERMINATE
**    `dst[dst_len + i] = '\0';` — always. Whether we copied
**    everything or stopped early, the result is null-
**    terminated.
**
** 5. RETURN
**    `dst_len + src_len` is the would-be total length: the
**    initial dst length plus everything we wanted to add
**    (regardless of whether all of it actually fit).
**
** WHY THIS DESIGN MATTERS FOR SECURITY
** Callers can chain `strlcat` calls and check truncation
** ONCE at the end:
**     ret = ft_strlcat(buf, "/", sizeof(buf));
**     ret = ft_strlcat(buf, name, sizeof(buf));
**     ret = ft_strlcat(buf, ".log", sizeof(buf));
**     if (ret >= sizeof(buf)) handle_truncation();
** The bounded behavior means a malicious or just-too-long
** input can't escape the buffer.
**
** RETURN VALUE
** `dst_len + src_len`. If this is >= `dstsize`, truncation
** occurred.
*/

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	dst_len;
	size_t	src_len;
	size_t	i;

	dst_len = ft_strlen(dst);
	src_len = ft_strlen(src);
	if (dstsize <= dst_len)
		return (dstsize + src_len);
	i = 0;
	while (src[i] != '\0' && dst_len + i + 1 < dstsize)
	{
		dst[dst_len + i] = src[i];
		i++;
	}
	dst[dst_len + i] = '\0';
	return (dst_len + src_len);
}
