/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:43:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_striteri
** -----------
** Walks the string `s` and applies the function `f` to each
** character IN PLACE. The function `f` receives the character's
** index AND a pointer to the character itself, so it can mutate
** the string as it sees fit.
**
** WHAT'S A "FUNCTION POINTER" AND WHY?
** In C, you can pass a function as an argument to another
** function by passing a pointer to it. The parameter type
** `void (*f)(unsigned int, char *)` means "f is a pointer
** to a function that takes (unsigned int, char *) and
** returns void". This pattern is called a "callback".
**
** Why use callbacks? They let you write a generic loop ONCE
** (the walk) and parameterize it with different per-element
** behaviors (the work). Want to convert a string to upper
** case? Pass a callback that uppercases. Want to redact
** every vowel? Pass a callback that overwrites vowels with
** '*'. The walk code stays the same.
**
** WHY `unsigned int` FOR THE INDEX?
** Subject requirement. The libft project locks this
** signature so callbacks have a predictable shape.
**
** WHY `char *` (NOT `char`) FOR THE BYTE?
** Because we want `f` to be able to MODIFY the byte. Passing
** `char` by value would only let `f` see the byte, not
** change it. Passing `char *` gives `f` write access to
** that exact memory cell.
**
** STEP BY STEP
**
** 1. NULL CHECK
**    If either `s` or `f` is NULL, the function does
**    nothing. This is defensive — saves callers from
**    crashing if they accidentally pass NULL.
**
** 2. WALK THE STRING
**    `while (s[i] != '\0')` walks until we hit the null
**    terminator. The terminator is NOT passed to `f`.
**
** 3. APPLY THE CALLBACK
**    `f(i, &s[i]);` — call the callback with the current
**    index and the address of the current byte. After this
**    line returns, `s[i]` may have been modified.
**
** EXAMPLE USE
**     void uppercase_at(unsigned int i, char *c) {
**         (void)i;
**         if (*c >= 'a' && *c <= 'z') *c -= 32;
**     }
**     char buf[] = "hello";
**     ft_striteri(buf, uppercase_at);
**     // buf is now "HELLO"
**
** RETURN VALUE
** None — modifications happen in place.
*/

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int, char *))
{
	unsigned int	i;

	if (!s || !f)
		return ;
	i = 0;
	while (s[i] != '\0')
	{
		f(i, &s[i]);
		i++;
	}
}
