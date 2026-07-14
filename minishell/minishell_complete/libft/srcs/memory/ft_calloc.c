/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_calloc
** ---------
** Allocates memory for an array of `nmemb` elements, each of
** size `size` bytes, and zero-initializes the entire block.
** Returns a pointer to the new block, or NULL on failure.
**
** Mirrors libc's `calloc` from `<stdlib.h>`.
**
** WHY HAVE THIS WHEN WE ALREADY HAVE `malloc` + `bzero`?
** Two reasons:
**
** 1. CONVENIENCE
**    The pattern "allocate room for N things and zero them"
**    is incredibly common. Doing it as one call instead of
**    two is cleaner, harder to get wrong (you can't forget
**    the bzero), and reads as "I want N zeroed Ts" instead
**    of two separate steps.
**
** 2. SAFETY — THIS IS THE INTERESTING PART
**    Computing `nmemb * size` looks innocent but can OVERFLOW
**    silently. If `nmemb` and `size` are both large enough,
**    their product wraps around past `SIZE_MAX` and becomes
**    a SMALL number. Then `malloc` happily allocates a tiny
**    buffer, and the caller — thinking they have a huge one
**    — writes way past the end. Buffer overflow, security
**    bug, the works. Real CVEs have been filed for exactly
**    this in real codebases.
**
** THE OVERFLOW CHECK, EXPLAINED
**
**     if (nmemb != 0 && size != 0 && nmemb > SIZE_MAX / size)
**         return (NULL);
**
** Read it as: "if BOTH operands are non-zero, AND the
** would-be product `nmemb * size` would exceed `SIZE_MAX`,
** refuse the allocation."
**
** WHY THE FORMULA WORKS
** We want to check: is `nmemb * size > SIZE_MAX`?
** If we computed `nmemb * size` directly, the multiplication
** would overflow and the result would be wrong — that's the
** problem we're trying to detect, and we can't use the buggy
** computation to detect itself.
**
** Trick: divide instead of multiply. The check
** `nmemb > SIZE_MAX / size` rearranges the same inequality:
**    nmemb * size > SIZE_MAX
**    nmemb        > SIZE_MAX / size  (dividing both sides by size)
**
** Division can't overflow (it produces a smaller-or-equal
** result), so we sidestep the wraparound entirely. If `nmemb`
** is bigger than `SIZE_MAX / size`, we know the multiplication
** would overflow, and we bail out with NULL.
**
** WHY THE `nmemb != 0 && size != 0` GUARD
** If either is zero, the product is zero and there's nothing
** to overflow. Skipping the guard would break for `size == 0`
** because we'd divide by zero. The check is also cheap, so
** doing it explicitly is the right move.
**
** WHY THE BEHAVIOR FOR ZERO-SIZED ALLOCATIONS
** `ft_calloc(0, size)` or `ft_calloc(nmemb, 0)` falls through
** the overflow check (skipped due to the zero guard) and into
** `malloc(0)`. Per the C standard, `malloc(0)` may return
** NULL or a unique non-NULL pointer that can't be dereferenced
** but can be passed to `free`. Either is fine; the caller
** should check the return regardless.
**
** STEP BY STEP
**
** 1. OVERFLOW CHECK as described above.
** 2. CALL `malloc(nmemb * size)`. By this point we KNOW the
**    multiplication won't overflow.
** 3. NULL-CHECK `malloc`'s return — out of memory, propagate.
** 4. ZERO THE BLOCK with `ft_bzero` (which calls `ft_memset`).
** 5. RETURN the zeroed block.
**
** RETURN VALUE
** Pointer to the new zeroed block, or NULL on overflow or
** allocation failure.
*/

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;

	if (nmemb != 0 && size != 0 && nmemb > SIZE_MAX / size)
		return (NULL);
	ptr = malloc(nmemb * size);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, nmemb * size);
	return (ptr);
}
