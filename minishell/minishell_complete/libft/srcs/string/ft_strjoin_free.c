/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin_free.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strjoin_free
** ---------------
** Like `ft_strjoin`, but takes ownership of `s1`: it frees
** `s1` before returning, and the caller no longer needs to
** track that pointer.
**
** Returns a freshly-allocated string containing `s1 + s2`,
** or NULL on failure.
**
** WHY THIS VARIANT EXISTS
** A common pattern in C is to grow a string by repeatedly
** concatenating chunks onto it:
**
**     stash = ft_strjoin(stash, chunk);
**     // ...but now the OLD `stash` is leaked!
**
** Plain `ft_strjoin` doesn't free the old buffer, so naive
** loops like the above leak memory every iteration. The fix
** is to free the old buffer right after building the new one.
** That's exactly what this function does, in one call:
**
**     stash = ft_strjoin_free(stash, chunk);
**     // old stash freed automatically; new one assigned in.
**
** This pattern is used heavily by `get_next_line` (where we
** keep accumulating bytes from `read()` until we have a full
** line), and by pipex's path-building code.
**
** WHY NOT FREE `s2` TOO?
** Convention. We free the LEFT operand only, so `s2` can be
** a string literal or any memory the caller still owns. If
** we freed both, callers couldn't pass literals like
** `ft_strjoin_free(buf, "/")` because freeing a literal is
** undefined behavior.
**
** STEP BY STEP
**
** 1. SPECIAL CASE — `s2` IS NULL
**    If `s2` is NULL, we still need to clean up `s1` if it
**    exists, then return NULL to signal failure. This branch
**    handles that defensively.
**
** 2. SPECIAL CASE — `s1` IS NULL
**    On the first iteration of a loop, `s1` is typically
**    NULL because we haven't built anything yet. To avoid
**    special-casing the loop body, we transparently treat
**    NULL as an empty string by calling `ft_strdup("")`.
**    Now `s1` points to a real (heap-allocated) empty
**    string and the rest of the function can proceed
**    uniformly.
**
** 3. CHECK THE STRDUP DIDN'T FAIL
**    If `ft_strdup("")` returns NULL (out of memory), there's
**    nothing to free and nothing to do — return NULL.
**
** 4. JOIN
**    `res = ft_strjoin(s1, s2);` — build the combined string.
**    May fail and return NULL.
**
** 5. FREE THE OLD LEFT BUFFER
**    Whether the join succeeded or failed, `s1` was real
**    memory that we own. Free it.
**
** 6. RETURN
**    Either the new combined string, or NULL if the join
**    failed. Either way, `s1` has been cleaned up.
**
** ON FAILURE
** Returns NULL. The `s1` pointer the caller passed in is
** ALWAYS freed by this function (success or failure), so
** the caller should never `free(s1)` themselves after
** calling this. Use the return value as the new owner.
*/

#include "libft.h"

char	*ft_strjoin_free(char *s1, char const *s2)
{
	char	*res;

	if (!s2)
	{
		if (s1)
			free(s1);
		return (NULL);
	}
	if (!s1)
		s1 = ft_strdup("");
	if (!s1)
		return (NULL);
	res = ft_strjoin(s1, s2);
	free(s1);
	return (res);
}
