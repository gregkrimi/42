/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isascii.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:37:09 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_isascii
** ----------
** Tests whether `c` falls inside the original 7-bit ASCII range
** (codes 0 through 127, inclusive).
**
** A QUICK HISTORY LESSON THAT EXPLAINS THE RANGE
** The original ASCII standard from 1963 defined exactly 128
** characters, encoded in 7 bits (codes 0-127). Codes 0-31 plus
** 127 are "control characters" (newline, tab, escape, etc.);
** codes 32-126 are "printable" (space, letters, digits, symbols).
** When 8-bit bytes became the norm, the upper 128 codes (128-255)
** got reused for various incompatible "extended ASCII" tables
** (Latin-1, Windows-1252, ...) and eventually for UTF-8
** continuation bytes. So "is this a real ASCII character?"
** specifically means "is this code in the original 7-bit range?"
**
** WHY YOU MIGHT WANT THIS CHECK
** Validating that a string is pure ASCII (no Unicode multi-byte
** sequences, no extended-Latin bytes) — for instance when you're
** about to pass it to an old protocol that doesn't speak UTF-8.
**
** WHY THE LOWER BOUND IS 0 AND NOT, SAY, 32
** Every code from 0 (NUL) to 127 (DEL) is technically "ASCII",
** even the unprintable ones. If you only want printable
** characters, that's a different question — see `ft_isprint`.
**
** RETURN VALUE
** 1 if `c` is a valid ASCII code, 0 otherwise.
*/

#include "libft.h"

int	ft_isascii(int c)
{
	if (c >= 0 && c <= 127)
		return (1);
	return (0);
}
