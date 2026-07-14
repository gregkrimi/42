/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strmapi
** ----------
** Sibling of `ft_striteri`, but PRODUCES A NEW STRING instead
** of modifying `s` in place. Walks `s` and calls `f(i, c)`
** for each character; the values returned by `f` form the
** characters of the new string.
**
** WHY HAVE BOTH `striteri` AND `strmapi`?
** They serve different programming styles:
**   - `striteri`: imperative. "Modify these bytes in place."
**     Useful when you own the string and don't need the
**     original anymore.
**   - `strmapi`: functional. "Build a new string from the
**     old one without touching the source." Useful when the
**     source is read-only (like a string literal) or when
**     you need both the before and after.
**
** The `i` in both names stands for "indexed": the callback
** gets the position alongside the character.
**
** PARAMETER `s` IS `char const *`
** Read-only — we don't modify the source. That's the whole
** point of map: produce a new value.
**
** PARAMETER `f` HAS A DIFFERENT SIGNATURE FROM striteri's
** `char (*f)(unsigned int, char)` — takes index and char
** BY VALUE, returns the new char. No pointer dance because
** we're not modifying anything in place.
**
** STEP BY STEP
**
** 1. NULL CHECK
**    Either NULL means "I have nothing to map", return NULL.
**
** 2. MEASURE THE SOURCE
**    `len = ft_strlen(s);` so we know how big to allocate.
**
** 3. ALLOCATE
**    `len + 1` bytes — len for the data, 1 for the
**    terminator. Same +1 pattern you've seen all over
**    libft.
**
** 4. CHECK ALLOCATION
**    Out of memory → return NULL.
**
** 5. MAP LOOP
**    For each index `i`, call `f((unsigned int)i, s[i])`
**    and store the result in `res[i]`.
**
** 6. TERMINATE AND RETURN
**    `res[len] = '\0';` then return.
**
** EXAMPLE USE
**     char shift_one(unsigned int i, char c) {
**         (void)i;
**         return (c + 1);
**     }
**     char *out = ft_strmapi("HAL", shift_one);
**     // out is "IBM" (a tiny Easter egg from 2001 movie)
**
** ON FAILURE
** Returns NULL if `s` or `f` is NULL, or if `malloc` fails.
*/

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	size_t	i;
	size_t	len;
	char	*res;

	if (!s || !f)
		return (NULL);
	len = ft_strlen(s);
	res = (char *)malloc((len + 1) * sizeof(char));
	if (!res)
		return (NULL);
	i = 0;
	while (i < len)
	{
		res[i] = f((unsigned int)i, s[i]);
		i++;
	}
	res[len] = '\0';
	return (res);
}
