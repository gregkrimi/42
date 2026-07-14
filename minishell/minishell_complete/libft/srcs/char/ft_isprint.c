/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:37:53 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_isprint
** ----------
** Tests whether `c` is a "printable" ASCII byte — one that
** actually shows ink on the screen.
**
** WHAT "PRINTABLE" MEANS PRECISELY
** In ASCII, codes 32-126 are the printable set: that's the
** space character, the digits, all the letters, and every
** symbol on a US keyboard. Code 32 is the space — controversial
** in some definitions but counted as printable because it
** consumes horizontal space when rendered. Code 127 (DEL) and
** all codes below 32 (NUL, tab, newline, escape, ...) are
** unprintable control characters.
**
** WHY THIS DIFFERS FROM `ft_isascii`
** `ft_isascii` accepts 0-127 (every ASCII code, control or not).
** `ft_isprint` is a strict subset: only codes that produce
** visible output. So every printable character is ASCII, but
** not every ASCII character is printable.
**
** TYPICAL USE
** When you're writing user-facing output and need to filter or
** escape "weird" characters. For example, a hex dump tool will
** print `c` directly if `ft_isprint(c)` is true and otherwise
** show a `.` placeholder.
**
** RETURN VALUE
** 1 if `c` is printable, 0 otherwise.
*/

#include "libft.h"

int	ft_isprint(int c)
{
	if (c >= 32 && c <= 126)
		return (1);
	return (0);
}
