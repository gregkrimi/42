/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:42:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strlen
** ---------
** Returns the number of bytes in the string `s`, NOT counting the
** terminating null byte. So `ft_strlen("hello")` returns 5,
** `ft_strlen("")` returns 0.
**
** WHAT A C STRING IS, EXACTLY
** A C "string" is just a sequence of bytes in memory, ending
** with a single zero byte (`'\0'`, also called the null
** terminator). The string itself doesn't carry its length —
** there's no header, no pointer to "the end", no metadata.
** The only way to know how long a string is is to walk it byte
** by byte until you hit the zero. That's exactly what this
** function does. This design is fast and tiny, but it's also
** the reason a runaway loop on a non-terminated buffer crashes
** a C program: the walk doesn't know to stop.
**
** RETURN TYPE — WHY `size_t`?
** `size_t` is C's official "size of an object" type. It's an
** unsigned integer wide enough to represent any object size on
** the target platform (32 bits on a 32-bit system, 64 on
** 64-bit). Returning `int` would have a 2-billion-byte cap on
** 64-bit systems, which is too small for things like memory-
** mapped files. `size_t` is the right tool for the job.
**
** WHY `len` STARTS AT 0
** We're counting the number of non-null bytes seen so far.
** Before we look at any byte, that count is 0. Standard.
**
** PARAMETER — WHY `const char *`?
** `const` says "I won't modify what `s` points to." This lets
** callers safely pass in string literals (which are stored in
** read-only memory) or any other read-only buffer. It's a
** contract the compiler enforces.
**
** RETURN VALUE
** The length of the string, as a `size_t`.
*/

#include "libft.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (len);
}
