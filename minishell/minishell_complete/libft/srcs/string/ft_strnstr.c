/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strnstr
** ----------
** Searches `haystack` for the first occurrence of the substring
** `needle`. Only the first `len` bytes of `haystack` are
** examined. Returns a pointer to the first matching position,
** or NULL if `needle` does not occur within the bound.
**
** Mirrors BSD's `strnstr`. (Glossary: "haystack" is the string
** you search inside, "needle" is what you're looking for.
** "Finding a needle in a haystack" is the metaphor.)
**
** EDGE CASE — EMPTY NEEDLE
** Convention: if `needle` is "", every string matches
** trivially at position 0. We return `haystack` directly.
**
** WHY THE BOUND `len`
** Plain `strstr` keeps walking until haystack ends. With
** `strnstr` you can say "only look in the first 100 bytes",
** which is useful when haystack might not be null-terminated
** (network buffers, memory-mapped regions) or when you only
** care about matches near the start.
**
** ALGORITHM — NAIVE BUT NORM-FRIENDLY
** This is the schoolbook string-search algorithm. For each
** starting position `i` in haystack, try to match needle
** byte-by-byte starting there. If we make it all the way
** through needle (`j == needle_len`), we've found a match
** and return.
**
** Complexity: O(haystack_len * needle_len) in the worst case.
** Real-world libc implementations use Boyer-Moore or
** Two-Way for better performance, but those are far above
** norm-bounded line counts.
**
** STEP BY STEP
**
** 1. EMPTY NEEDLE SHORTCUT
**    Return `haystack` cast to non-const because the libc
**    convention allows callers to write through the result.
**
** 2. MEASURE NEEDLE
**    `needle_len = ft_strlen(needle);` — used both for the
**    inner loop bound and for the haystack overflow check.
**
** 3. OUTER LOOP — STARTING POSITIONS
**    The condition `i + needle_len <= len` is the bound check.
**    There's no point starting a comparison at position `i`
**    if there isn't enough room left for the entire needle
**    (would-be match would extend past the bound `len`).
**    Combined with `haystack[i] != '\0'`, this stops the
**    search as soon as either the bound or the actual end
**    of haystack is reached.
**
** 4. INNER LOOP — TRY THE MATCH
**    Walk both strings in parallel. Stop when we find a
**    mismatch or hit `needle_len`. If we hit `needle_len`,
**    we walked through all of needle without a mismatch —
**    that's a match.
**
** 5. IF MATCHED, RETURN POINTER INTO HAYSTACK
**    `return ((char *)&haystack[i]);` returns the start of
**    the match. Same const-cast pattern as `ft_strchr`.
**
** 6. ADVANCE
**    `i++;` — try the next starting position.
**
** RETURN VALUE
** Pointer to the first match in haystack, or NULL.
*/

#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	size_t	i;
	size_t	j;
	size_t	needle_len;

	if (*needle == '\0')
		return ((char *)haystack);
	needle_len = ft_strlen(needle);
	i = 0;
	while (haystack[i] != '\0' && i + needle_len <= len)
	{
		j = 0;
		while (j < needle_len && haystack[i + j] == needle[j])
			j++;
		if (j == needle_len)
			return ((char *)&haystack[i]);
		i++;
	}
	return (NULL);
}
