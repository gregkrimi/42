/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putendl_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:38:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_putendl_fd
** -------------
** Writes the string `s` followed by a newline to fd `fd`.
**
** WHAT THE NAME MEANS
** "endl" stands for "end line" — borrowed from C++'s
** `std::endl` stream manipulator. Idiomatically: "put this
** string and then end the line."
**
** WHY THIS IS USEFUL
** The single most common output pattern is "print this
** message, then a newline". Without this function, every
** caller writes:
**     ft_putstr_fd("error: bad input", fd);
**     ft_putchar_fd('\n', fd);
** With it, one call:
**     ft_putendl_fd("error: bad input", fd);
**
** It also pairs nicely with `STDERR_FILENO` for clean
** error reporting:
**     ft_putendl_fd("Usage: ./prog file", STDERR_FILENO);
**
** WHY WE BUILD ON `ft_putstr_fd` AND `ft_putchar_fd`
** Reuse — the libft theme. The body is just two calls.
** This produces TWO `write` system calls per invocation
** (one for the string, one for the newline). For
** super-hot paths you might inline both into one `write`,
** but the two-call version is plenty fast for normal use.
**
** NULL GUARD
** `if (!s) return;` — same defensive pattern as
** `ft_putstr_fd`. Note that `ft_putstr_fd` would already
** handle NULL safely; we duplicate the check here so we
** also skip the trailing newline when `s` is NULL.
** Otherwise calling `ft_putendl_fd(NULL, fd)` would
** silently print just "\n", which is probably not what
** you want.
**
** RETURN VALUE
** None.
*/

#include "libft.h"

void	ft_putendl_fd(char *s, int fd)
{
	if (!s)
		return ;
	ft_putstr_fd(s, fd);
	ft_putchar_fd('\n', fd);
}
