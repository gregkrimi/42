/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strjoin
** ----------
** Concatenates `s1` and `s2` into a NEW heap-allocated string
** and returns it. The two source strings are not modified.
** Caller is responsible for `free()`-ing the result.
**
** Example: `ft_strjoin("Hello, ", "world!")` returns a new
** string `"Hello, world!"`.
**
** PARAMETERS — `char const *`
** Both inputs are read-only. We promise not to modify them.
** This lets callers pass string literals or already-owned
** strings that they want to keep using afterwards.
**
** STEP BY STEP
**
** 1. NULL CHECK
**    Either input being NULL is treated as an error. Some
**    libc implementations of `strcat` would crash here; we
**    return NULL cleanly so the caller can detect failure.
**
** 2. MEASURE BOTH STRINGS
**    `len1` and `len2` hold the lengths excluding terminators.
**    We measure them once, up front, and reuse the values.
**    Re-walking the strings later would be a waste.
**
** 3. ALLOCATE
**    `malloc(len1 + len2 + 1)` — `len1 + len2` bytes for the
**    combined contents, plus 1 for the trailing '\0'. The
**    arithmetic is straightforward but easy to off-by-one.
**
** 4. COPY S1 INTO THE FIRST HALF
**    `ft_memcpy(res, s1, len1);` — copy the first `len1` bytes.
**    We do NOT include `s1`'s null terminator here because we
**    don't want '\0' sitting in the middle of the output.
**
** 5. COPY S2 INTO THE SECOND HALF
**    `ft_memcpy(res + len1, s2, len2);` — start at offset
**    `len1` (right after `s1`'s data ends) and copy `len2`
**    bytes from `s2`.
**
** 6. TERMINATE
**    `res[len1 + len2] = '\0';` — the very last byte gets the
**    null terminator. Without this line, the result would not
**    be a valid C string.
**
** WHY USE `ft_memcpy` TWICE INSTEAD OF A LOOP?
** Two `ft_memcpy` calls are clear and fast. A hand-rolled
** double loop would be longer, slower, and easier to get
** wrong. `ft_memcpy` is the right tool here because we know
** all the lengths in advance.
**
** ON FAILURE
** Returns NULL if either input is NULL or if `malloc` fails.
*/

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len1;
	size_t	len2;
	char	*res;

	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	res = (char *)malloc((len1 + len2 + 1) * sizeof(char));
	if (!res)
		return (NULL);
	ft_memcpy(res, s1, len1);
	ft_memcpy(res + len1, s2, len2);
	res[len1 + len2] = '\0';
	return (res);
}
