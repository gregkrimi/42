/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strtrim
** ----------
** Returns a freshly-allocated copy of `s1` with any leading
** AND trailing characters from `set` removed. Characters in
** the middle of the string are kept even if they're in `set`.
**
** Examples:
**   `ft_strtrim("  hello  ", " ")` → "hello"
**   `ft_strtrim("aaabaaa", "a")`   → "b"
**   `ft_strtrim("xxxhelloxxx", "x")` → "hello"
**   `ft_strtrim("...wait... ok", " .")` → "wait... ok"
**
** Caller must free the returned string.
**
** PARAMETERS
**   `s1`:  the string to trim. `char const *` because we
**          don't modify it; the result is a fresh copy.
**   `set`: a string containing the characters to strip.
**          ANY character that appears in this set is fair
**          game for trimming from the ends.
**
** ALGORITHM — TWO POINTERS
** The classic two-pointer trick: one walks in from the left
** finding the first non-set character, the other walks in
** from the right finding the last. Then we just `ft_substr`
** the slice between them.
**
** STEP BY STEP
**
** 1. NULL CHECKS
**    Either input being NULL is invalid; return NULL.
**
** 2. INITIALIZE POINTERS
**    `start = 0;` — beginning of the string.
**    `end = ft_strlen(s1);` — one past the last character
**    (i.e. the index of the trailing '\0'). The "end past
**    the last" convention is standard in C; the slice is
**    half-open [start, end).
**
** 3. ADVANCE start FROM THE LEFT
**    `while (s1[start] && ft_strchr(set, s1[start])) start++;`
**    Move `start` rightward as long as the current character
**    exists AND is in `set`. The `s1[start]` check stops us
**    if the entire string is made of set characters (we'd
**    end up at the terminator).
**    Why `ft_strchr`? It returns non-NULL if the character is
**    in `set`, NULL otherwise. That's exactly the membership
**    test we need.
**
** 4. RETREAT end FROM THE RIGHT
**    `while (end > start && ft_strchr(set, s1[end - 1])) end--;`
**    Move `end` leftward as long as the byte JUST BEFORE end
**    (i.e. `s1[end - 1]`) is in `set`. The `end > start`
**    guard prevents us from crossing past `start`, which
**    would corner-case-fail when the entire string is to
**    be stripped.
**
** 5. CARVE OUT THE SLICE
**    `ft_substr(s1, start, end - start)` allocates a new
**    string containing exactly the bytes from index `start`
**    up to (but not including) index `end`. If everything
**    was trimmed, `end - start == 0`, and `ft_substr`
**    returns an empty allocated string ("").
**
** WHY USE `ft_strchr` INSTEAD OF A NESTED LOOP?
** A naive version would scan `set` byte-by-byte for each
** position. `ft_strchr` does the same thing but the call is
** named — the line `while (s1[start] && ft_strchr(set, s1[start]))`
** reads as "while start points at a character that's in set".
** Reuse and clarity, the libft theme.
**
** ON FAILURE
** Returns NULL if either input is NULL, or if `ft_substr`'s
** internal allocation fails.
*/

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;

	if (!s1 || !set)
		return (NULL);
	start = 0;
	end = ft_strlen(s1);
	while (s1[start] && ft_strchr(set, s1[start]))
		start++;
	while (end > start && ft_strchr(set, s1[end - 1]))
		end--;
	return (ft_substr(s1, start, end - start));
}
