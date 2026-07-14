/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:40:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_bzero
** --------
** Zeros out the first `n` bytes of the memory region `s`.
** Returns nothing.
**
** Mirrors the BSD `bzero` function (also `explicit_bzero` on
** modern systems). It's a special case of `memset` with `c = 0`.
**
** WHY HAVE A SEPARATE FUNCTION FOR ZEROING?
** Two reasons, both about clarity:
**   1. Zeroing memory is a common, distinct operation.
**      Reading `ft_bzero(s, n)` instantly tells you "this
**      memory just got zeroed", whereas `ft_memset(s, 0, n)`
**      requires the reader to notice that the second
**      argument is 0.
**   2. Some libc implementations of `bzero` use compiler
**      tricks to prevent the optimizer from removing the
**      zeroing (which can matter when scrubbing secrets
**      from memory). Our version is a plain wrapper, but
**      the named function gives us a single place to add
**      that protection later if we ever care.
**
** WHY THIS IS A ONE-LINER
** It really is just `memset(s, 0, n)`. Reusing existing
** functions is the libft theme. (See: `ft_isalnum` →
** `ft_isalpha + ft_isdigit`, `ft_strdup` → `malloc + memcpy`.)
**
** RETURN VALUE
** None — operates in place.
*/

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	ft_memset(s, 0, n);
}
