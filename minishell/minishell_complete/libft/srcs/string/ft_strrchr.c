/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strrchr
** ----------
** Sibling of `ft_strchr`. Searches `s` for the LAST occurrence
** of the byte `c` (the `r` in the name stands for "reverse",
** meaning "rightmost match"). Returns a pointer to that byte,
** or NULL if `c` is not present.
**
** WHY YOU WANT THIS VARIANT
** Classic use case: getting the file extension from a path.
** If `path = "report.draft.txt"`, then
** `ft_strrchr(path, '.')` points at the `.` before `txt`,
** while `ft_strchr` would point at the `.` before `draft`.
** Same idea for splitting a directory from a filename with
** the last `/`.
**
** TWO IMPLEMENTATION STRATEGIES (we chose the simpler one)
** A truly fast version walks from the end of the string
** backwards. We instead walk forward, remembering the LAST
** match in `last`, and return that at the end. The forward
** walk is slightly slower (we always read every byte even if
** the match is near the start) but it's much simpler to reason
** about and we don't have to call `ft_strlen` first to find
** the end. For norm-bounded code, simpler wins.
**
** THE THREE LOCAL VARIABLES
** - `i`: walking index through `s`. Declared `int` to match
**        the original libft style; `size_t` would also work.
** - `ch`: the search target, cast to `unsigned char` for the
**        same signed-char-vs-positive-int reason explained in
**        `ft_strchr.c`.
** - `last`: pointer to the most recent match seen so far.
**        Starts as NULL ("no match yet"). Every time we find
**        `c` in the loop, we update `last`. After the loop
**        finishes, `last` holds the pointer to the rightmost
**        match — which is exactly what we want.
**
** THE TRAILING `if (ch == '\0')` BLOCK
** Same edge case as `ft_strchr`: searching for the null byte
** must return a pointer to the terminator, not NULL. We could
** have folded this into the main loop, but the post-loop
** check keeps the loop body simple.
**
** WHY WE WRITE `(char *)&s[i]` INSTEAD OF JUST `s + i`
** They produce the exact same pointer. `&s[i]` reads as "the
** address of the i-th element of s", which spells out the
** intent: "I want the address of THIS byte." Pure style.
**
** RETURN VALUE
** Pointer to the last occurrence of `c` in `s`, OR pointer to
** the trailing '\0' if `c == 0`, OR NULL if `c` is absent.
*/

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int				i;
	unsigned char	ch;
	char			*last;

	ch = (unsigned char)c;
	last = NULL;
	i = 0;
	while (s[i] != '\0')
	{
		if ((unsigned char)s[i] == ch)
			last = (char *)&s[i];
		i++;
	}
	if (ch == '\0')
		return ((char *)&s[i]);
	return (last);
}
