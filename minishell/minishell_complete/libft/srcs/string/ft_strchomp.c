/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchomp.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_strchomp
** -----------
** Strips a single trailing newline ('\n') or carriage return
** ('\r') from `s`, in place. Does nothing if the string is
** empty or doesn't end with one of those characters.
**
** WHY THE NAME "chomp"
** Borrowed from Perl/Ruby, where `chomp` is the standard
** idiom for "remove the line ending if there is one". Lots
** of 42 students recognize the name from their first
** scripting language.
**
** WHY YOU NEED THIS
** Functions that read input line-by-line — `get_next_line`,
** `fgets`, network reads — typically include the trailing
** newline in the returned string. When you want to compare
** the line against a literal ("quit", "exit", a heredoc
** limiter), the trailing newline gets in the way. Strip it
** first, then compare.
**
** WHY HANDLE BOTH '\n' AND '\r'
** Different platforms terminate text lines differently:
**   - Unix:    just '\n'        (LF)
**   - Windows: "\r\n"            (CRLF)
**   - Old Mac: just '\r'         (CR — historical)
** A file written on one platform and read on another can
** end up with the "wrong" terminator left in. Stripping
** either covers all three cases — IF the input has CRLF
** we strip the trailing '\n' here, and the '\r' stays.
** That's intentional: this function is a one-shot strip,
** not a full normalizer. Most callers won't have CRLF; the
** ones that do can call this twice or use `ft_strtrim`.
**
** WHY MODIFY IN PLACE
** Most callers want the chomped string back without an
** extra allocation. In-place modification is the cheapest
** option. The '\n' or '\r' is overwritten with '\0', which
** effectively shortens the string by one byte. (The freed
** byte is still inside the buffer; we just stop counting
** it as part of the string.)
**
** STEP BY STEP
**
** 1. NULL GUARD
**    Defensive: do nothing if `s` is NULL.
**
** 2. MEASURE
**    `len = ft_strlen(s);` — find where the string ends.
**
** 3. CHECK AND CHOMP
**    If `len > 0` (the string isn't empty) AND the last
**    character is '\n' or '\r', overwrite that character
**    with '\0'. Subsequent calls to `ft_strlen` on this
**    string will return the new (shorter) length.
**
** RETURN VALUE
** None — operates in place.
*/

#include "libft.h"

void	ft_strchomp(char *s)
{
	size_t	len;

	if (!s)
		return ;
	len = ft_strlen(s);
	if (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
		s[len - 1] = '\0';
}
