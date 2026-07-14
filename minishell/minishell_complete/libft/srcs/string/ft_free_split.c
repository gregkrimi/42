/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_split.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_free_split
** -------------
** Frees the array of strings returned by `ft_split` (or any
** other producer of NULL-terminated string arrays). After
** this call, neither the inner strings nor the outer pointer
** array remain in memory.
**
** WHY THIS FUNCTION EXISTS
** `ft_split` allocates two layers of memory:
**   1. A `char **` array of pointers, capped by a NULL.
**   2. A separate `char *` heap allocation for each word.
** Freeing both layers correctly is two-step. Forgetting
** either is a leak. Forgetting the inner step (just doing
** `free(arr)`) leaks every word — and there might be
** thousands. Wrapping the whole thing in one named helper
** removes the chance of getting it wrong.
**
** WHY THIS BELONGS IN LIBFT
** It's the destructor that pairs with `ft_split`. Library
** functions that allocate should ship with the matching
** deallocator; otherwise every caller has to write the same
** loop independently. (And in older versions of libft they
** did — that's exactly the duplication we removed.)
**
** WHY THE INPUT IS NULL-TERMINATED
** `ft_split` finishes its array with a NULL element. We
** rely on that sentinel to know when to stop the free loop.
** This means we don't need a separate `count` parameter,
** and array authors using this convention get free
** compatibility.
**
** STEP BY STEP
**
** 1. NULL GUARD
**    `if (!arr) return;`
**    Defensive — calling `free_split(NULL)` does nothing.
**    Mimics the behavior of plain `free(NULL)`, which is
**    a no-op by the C standard.
**
** 2. WALK AND FREE EACH STRING
**    `while (arr[i]) { free(arr[i]); i++; }`
**    Walk forward as long as we haven't hit the NULL
**    sentinel. For each non-NULL element, free that string.
**    After this loop, every inner allocation is gone.
**
** 3. FREE THE OUTER ARRAY
**    `free(arr);`
**    Now that all inner pointers are gone, we can safely
**    free the array itself. ORDER MATTERS: free the inner
**    strings FIRST. If we did `free(arr)` first, we'd lose
**    our pointer to the inner strings and leak them.
**
** RETURN VALUE
** None.
*/

#include "libft.h"

void	ft_free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}
