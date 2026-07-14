/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:42:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strdup
** ---------
** Allocates a new string on the heap and copies `s` into it.
** Returns a pointer to the new string, or NULL if allocation
** fails. The caller is responsible for `free()`-ing the result.
**
** Mirrors libc's `strdup` from `<string.h>`.
**
** WHY YOU NEED THIS
** A C string is just a pointer into someone else's memory.
** If you want a string you OWN — one you can keep around
** after the function that gave it to you returns, or one you
** can modify without affecting the original — you need a
** fresh allocation with the contents copied in. That's
** exactly `strdup`.
**
** STEP BY STEP
** 1. `len = ft_strlen(s)` — find out how many bytes we need
**    to copy (not counting the null terminator).
** 2. `malloc(len + 1)` — allocate one extra byte for the
**    terminating '\0'. This is the universal "+1" you'll see
**    everywhere in C string code. Forgetting it is one of the
**    most common bugs in C.
** 3. NULL check on `dup` — `malloc` can fail if the system
**    is out of memory. We propagate that failure to the
**    caller as NULL. Always check `malloc`'s return value.
** 4. `ft_memcpy(dup, s, len + 1)` — copy `len + 1` bytes,
**    which copies the data AND the trailing '\0' in one go.
**    No need for a separate `dup[len] = '\0'` line.
**
** WHY USE `ft_memcpy` INSTEAD OF A `while (s[i]) ...` LOOP?
** `ft_memcpy` is faster on real hardware (it copies a word
** at a time when possible), and the byte count is already
** known from the `ft_strlen` call. A hand-rolled loop would
** read each byte twice — once to check for '\0', once to
** copy. `ft_memcpy` reads each byte once.
**
** WHY THE `(char *)` CAST ON `malloc`'s RETURN
** `malloc` returns `void *` (a generic pointer). The cast to
** `(char *)` is technically unnecessary in C — you can
** assign `void *` to any other pointer type without a cast —
** but the libft project style includes it for readability.
**
** ON FAILURE
** Returns NULL. The caller MUST check the return value before
** using the result.
*/

#include "libft.h"

char	*ft_strdup(const char *s)
{
	size_t	len;
	char	*dup;

	len = ft_strlen(s);
	dup = (char *)malloc((len + 1) * sizeof(char));
	if (!dup)
		return (NULL);
	ft_memcpy(dup, s, len + 1);
	return (dup);
}
