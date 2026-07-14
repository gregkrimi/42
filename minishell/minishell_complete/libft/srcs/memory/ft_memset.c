/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:41:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_memset
** ---------
** Fills the first `len` bytes of the memory region `b` with
** the byte value `c`. Returns `b`.
**
** Mirrors libc's `memset` from `<string.h>`.
**
** WHY THIS IS THE FOUNDATION
** `memset` is the lowest-level "do something to every byte"
** function. `ft_bzero` is just `ft_memset(b, 0, n)`.
** `ft_calloc` calls `ft_bzero` after malloc to zero the
** block. So `ft_memset` is at the bottom of the dependency
** stack — almost everything else is built on top.
**
** PARAMETER `void *b` — WHY `void *`?
** This function operates on raw memory, not a specific
** type. `void *` means "pointer to bytes, type unknown".
** Callers can pass an `int *`, `struct foo *`, `char *`,
** anything — the implicit conversion to `void *` happens
** for free in C. The cost: we can't dereference `b`
** directly (you can't `*b` a `void *`). We have to cast
** it to a concrete pointer type first. We choose
** `unsigned char *` to walk the memory one byte at a time.
**
** PARAMETER `int c` — WHY `int` AND THEN CAST TO `unsigned char`
** Same story as the `is*` family. `c` is `int` for libc
** compatibility (legacy reasons going back to K&R C).
** Inside the function we only use the LOW 8 BITS of `c`,
** which `(unsigned char)c` extracts. So if you call
** `ft_memset(buf, 0xFFAABB42, 100)`, every byte gets set
** to 0x42 (the low byte of the int), not to anything
** weirder.
**
** WHY `unsigned char *p` AND NOT `char *p`
** Same signed-vs-unsigned reason as in `ft_strchr`. Going
** through `unsigned char` ensures the comparison
** `p[i] == ch` works correctly for byte values 128-255.
**
** STEP BY STEP
**
** 1. CAST TO BYTE POINTER
**    `p = (unsigned char *)b;` lets us walk `b` byte by
**    byte using `p[i]` indexing.
**
** 2. WALK AND WRITE
**    Loop from 0 to len-1, setting each byte to `(unsigned
**    char)c`. The cast inside the loop (technically
**    redundant since the assignment to a `unsigned char`
**    cell would do it implicitly) is kept for clarity:
**    "we are explicitly storing a byte here".
**
** 3. RETURN `b`, NOT `p`
**    Even though `p` and `b` point to the same place, the
**    libc convention is to return the input pointer with
**    its original type. That keeps the caller from having
**    to cast.
**
** WHY NO NULL CHECK
** The libc `memset` does not null-check its input. Calling
** `memset(NULL, 0, 100)` is undefined behavior. We follow
** the same convention. If callers want safety they can
** check before calling.
**
** RETURN VALUE
** `b` (the same pointer passed in).
*/

#include "libft.h"

void	*ft_memset(void *b, int c, size_t len)
{
	size_t			i;
	unsigned char	*p;

	p = (unsigned char *)b;
	i = 0;
	while (i < len)
	{
		p[i] = (unsigned char)c;
		i++;
	}
	return (b);
}
