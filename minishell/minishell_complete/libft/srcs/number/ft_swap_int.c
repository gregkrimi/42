/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_swap_int.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_swap_int
** -----------
** Swaps the values of two integers via pointers. After this
** call, `*a` holds what `*b` did and vice versa.
**
** WHY POINTERS AND NOT VALUES
** C is "pass by value" — when you call `f(x, y)` the
** function gets COPIES of x and y, and any changes to those
** copies don't affect the caller's variables. To actually
** modify the caller's variables, the function needs their
** ADDRESSES (pointers), and dereferences them (`*a`, `*b`)
** to read and write the original storage.
**
** THE THREE-VARIABLE DANCE
**     tmp = *a;     // remember a's value
**     *a  = *b;     // overwrite a with b's value
**     *b  = tmp;    // overwrite b with a's old value
**
** A common bug is to skip `tmp` and write `*a = *b; *b = *a;`
** — that loses a's original value on line 1 because we
** overwrote it. The temporary variable holds the old value
** safely while we do the cross-write.
**
** WHY THE NULL CHECK
** `if (!a || !b) return;` — defensive. Calling with NULL
** pointers would crash on the dereference. Returning
** silently on NULL matches the same defensive style we use
** in `ft_strchomp`, `ft_striteri`, etc.
**
** WHY NOT THE XOR TRICK?
** There's a famous "swap without a temporary" idiom:
**     *a ^= *b; *b ^= *a; *a ^= *b;
** It works for ints but not for pointers, fails when `a == b`
** (zeroes the value!), and is harder to read. Modern compilers
** optimize the temp version just as well. Stick with clarity.
**
** RETURN VALUE
** None — modifies via pointers.
*/

#include "libft.h"

void	ft_swap_int(int *a, int *b)
{
	int	tmp;

	if (!a || !b)
		return ;
	tmp = *a;
	*a = *b;
	*b = tmp;
}
