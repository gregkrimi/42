/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort_int_tab.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_sort_int_tab
** ---------------
** Sorts the array `tab` of `size` integers in ascending
** order, in place. After this call, `tab[0]` is the smallest
** element and `tab[size - 1]` is the largest.
**
** ALGORITHM — SELECTION SORT (kind of)
** What we have here is the "every-pair" variant: for each
** position `i`, compare it against every position to its
** right and swap whenever the left one is bigger. It's not
** the cleanest selection sort (which would find the minimum
** in one pass and swap it once), but the result is the same
** and the code stays under 25 lines.
**
** Complexity: O(n²). Plenty fast for the small input
** push_swap throws at this (typically up to 500 ints).
** For real, large arrays, libc's `qsort` (O(n log n)) is
** the right tool — but we can't use it.
**
** WALKTHROUGH WITH AN EXAMPLE
** Input: [3, 1, 4, 1, 5]
**
** Outer iteration i=0, inner runs j=1..4:
**   j=1: tab[0]=3 > tab[1]=1, swap → [1, 3, 4, 1, 5]
**   j=2: tab[0]=1 < tab[2]=4, no swap
**   j=3: tab[0]=1 = tab[3]=1, no swap
**   j=4: tab[0]=1 < tab[4]=5, no swap
**   After i=0: tab[0] is the smallest.
**
** Outer iteration i=1, inner runs j=2..4:
**   j=2: tab[1]=3 < tab[2]=4, no swap
**   j=3: tab[1]=3 > tab[3]=1, swap → [1, 1, 4, 3, 5]
**   j=4: tab[1]=1 < tab[4]=5, no swap
**   After i=1: tab[0..1] are the two smallest, sorted.
**
** ...and so on. Each outer pass locks in one more position.
**
** WHY USE `ft_swap_int` INSTEAD OF AN INLINE SWAP
** The inline `tmp = a; a = b; b = tmp;` was the original
** version; we replaced it with `ft_swap_int(&tab[i], &tab[j])`
** as part of the libft cross-reuse pass. Same result, but
** now the swap logic lives in one place.
**
** RETURN VALUE
** None — sorts in place.
*/

#include "libft.h"

void	ft_sort_int_tab(int *tab, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size - 1)
	{
		j = i + 1;
		while (j < size)
		{
			if (tab[i] > tab[j])
				ft_swap_int(&tab[i], &tab[j]);
			j++;
		}
		i++;
	}
}
