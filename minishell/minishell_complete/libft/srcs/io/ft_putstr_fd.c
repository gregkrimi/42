/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:38:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_putstr_fd
** ------------
** Writes the entire string `s` (everything up to but not
** including the '\0') to file descriptor `fd`.
**
** WHY MEASURE LENGTH BEFORE WRITING
** The `write` system call wants to know exactly how many
** bytes to send. We can't just pass the string and let
** `write` figure it out — `write` doesn't know about C
** string semantics, it just sends a fixed number of bytes
** from a buffer. So we call `ft_strlen` to measure first.
**
** WHY THIS IS BETTER THAN A LOOP OF SINGLE-BYTE WRITES
** The naive alternative would be:
**     while (*s) ft_putchar_fd(*s++, fd);
** That works, but every `write(fd, ..., 1)` is a kernel
** call. Doing N kernel calls for an N-byte string is
** wasteful. One `write(fd, s, len)` is one kernel call
** that delivers the whole string. Big speedup for long
** strings.
**
** NULL GUARD
** `if (!s) return;` — defensive. `write(fd, NULL, ...)`
** would crash. Returning silently on NULL is consistent
** with how we handle NULL elsewhere in libft.
**
** RETURN VALUE
** None.
*/

#include "libft.h"

void	ft_putstr_fd(char *s, int fd)
{
	if (!s)
		return ;
	write(fd, s, ft_strlen(s));
}
