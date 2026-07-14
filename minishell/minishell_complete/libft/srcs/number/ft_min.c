/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_min.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_min
** ------
** Returns the smaller of two integers `a` and `b`. If they're
** equal, returns either (effectively `a`).
**
** WHY HAVE THIS AS A NAMED FUNCTION?
** Without it, every "pick the smaller of these two" spot
** needs four norm-compliant lines:
**     if (a < b)
**         result = a;
**     else
**         result = b;
** With `ft_min` it's one expression: `result = ft_min(a, b);`
** That's the whole point of small wrapper functions —
** turning common four-line idioms into named one-liners
** that read like the intent.
**
** WHY NOT A `#define MIN(a, b) ((a) < (b) ? (a) : (b))` MACRO?
** A few reasons:
**   1. The norm forbids ternaries.
**   2. Multi-line macros are forbidden too.
**   3. Even when allowed, MIN-style macros are unsafe:
**      `MIN(i++, j)` evaluates `i++` twice. A real function
**      doesn't have that footgun.
**
** RETURN VALUE
** Whichever of `a`, `b` is smaller; `a` on tie.
*/

#include "libft.h"

int	ft_min(int a, int b)
{
	if (a < b)
		return (a);
	return (b);
}
