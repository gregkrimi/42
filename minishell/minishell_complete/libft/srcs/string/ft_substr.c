/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_substr
** ---------
** Extracts a substring from `s`, starting at index `start` and
** at most `len` bytes long. Allocates a fresh string on the
** heap; caller must `free` it.
**
** Example: `ft_substr("hello world", 6, 5)` returns a new
** string containing `"world"`.
**
** This is one of libft's higher-level functions: many other
** functions (`ft_split`, `ft_strtrim`) call it under the hood.
**
** PARAMETER `start` IS `unsigned int` BY SUBJECT REQUIREMENT
** A negative start would be meaningless, so the prototype
** uses an unsigned type. This is locked by the libft subject;
** we don't get to choose `size_t` instead.
**
** PARAMETER `len` IS `size_t`
** The length of the requested slice. `size_t` is the natural
** type for "size of a memory region". The function clamps
** this internally so callers can pass huge values like
** `(size_t)-1` to mean "as much as possible".
**
** STEP-BY-STEP WALKTHROUGH
**
** 1. NULL-CHECK
**    `if (!s) return (NULL);` — passing a NULL source is
**    undefined input; we return NULL rather than crash.
**
** 2. MEASURE THE SOURCE
**    `s_len = ft_strlen(s);` — we need the source length to
**    know whether `start` is even inside the string.
**
** 3. START-OUT-OF-BOUNDS CASE
**    `if (start >= s_len) return ft_calloc(1, 1);`
**    If `start` is past the end, the substring is empty.
**    We return a freshly-allocated 1-byte buffer containing
**    just '\0'. Why allocate at all instead of returning
**    NULL? Because the caller's mental model is "I will own
**    and free the returned string." Returning NULL here
**    would force them to add a special-case branch. Returning
**    an empty string lets them treat the result uniformly.
**    `ft_calloc(1, 1)` zeros the byte, giving us "" for free.
**
** 4. CLAMP `len`
**    `if (len > s_len - start) len = s_len - start;`
**    The caller asked for `len` bytes, but only `s_len - start`
**    bytes actually exist past `start`. We shrink `len` if
**    necessary so we never read past the end of `s`. This is
**    why callers can pass insanely large `len` values like
**    `SIZE_MAX` and still get correct results.
**
** 5. ALLOCATE
**    `malloc(len + 1)` — the +1 is for the terminator. Same
**    +1 as in `ft_strdup`.
**
** 6. COPY AND TERMINATE
**    `ft_memcpy(sub, s + start, len);` copies the requested
**    slice. We then explicitly write `sub[len] = '\0'`
**    because `ft_memcpy` doesn't terminate strings (it just
**    copies bytes — it doesn't know it's working with a string).
**
** ON FAILURE
** Returns NULL if `s` is NULL or if any allocation fails.
*/

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	s_len;
	char	*sub;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		return ((char *)ft_calloc(1, 1));
	if (len > s_len - start)
		len = s_len - start;
	sub = (char *)malloc((len + 1) * sizeof(char));
	if (!sub)
		return (NULL);
	ft_memcpy(sub, s + start, len);
	sub[len] = '\0';
	return (sub);
}
