/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:44:03 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_tolower
** ----------
** If `c` is an uppercase letter (A-Z), returns the lowercase
** version. Otherwise returns `c` unchanged.
**
** SAME 32-CODE TRICK AS ft_toupper
** The 26 uppercase letters at codes 65-90 each have a lowercase
** twin sitting exactly 32 codes higher (97-122). To go down the
** case ladder we ADD 32 instead of subtracting it. (This is bit
** 5 of the byte; setting it on flips uppercase to lowercase.)
**
** WHY YOU'D USE THIS
** Case-insensitive comparison is the most common use case:
** "HELLO" and "hello" should be considered equal in many
** contexts. Pipe both strings through `ft_tolower` (or both
** through `ft_toupper`) before comparing, and the case
** difference disappears.
**
** EDGE CASES
** Same as `ft_toupper`: works only on ASCII letters. Passing
** anything else returns it unchanged. Don't try to lowercase
** UTF-8 with this — it's a different problem entirely.
**
** RETURN VALUE
** The lowercase equivalent of `c`, or `c` itself if it wasn't
** an uppercase letter.
*/

#include "libft.h"

int	ft_tolower(int c)
{
	if (c >= 'A' && c <= 'Z')
		return (c + 32);
	return (c);
}
