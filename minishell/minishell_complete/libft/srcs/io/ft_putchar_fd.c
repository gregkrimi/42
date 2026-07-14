/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putchar_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:38:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_putchar_fd
** -------------
** Writes the single character `c` to the file descriptor `fd`.
**
** WHAT'S A "FILE DESCRIPTOR"?
** A file descriptor (fd) is a small integer that the kernel
** uses to refer to an open file, pipe, socket, or terminal.
** Three of them are open by default for every program:
**   0 = STDIN_FILENO  (where input comes from, usually keyboard)
**   1 = STDOUT_FILENO (normal output, usually terminal)
**   2 = STDERR_FILENO (error output, also usually terminal)
** When you `open()` a file or `pipe()`, the kernel hands
** back a new fd (typically 3, 4, ...). All `read`, `write`,
** and `close` calls take an fd to identify which "thing"
** to operate on.
**
** WHY THIS FAMILY OF `*_fd` FUNCTIONS?
** The libft subject requires us to expose four output
** functions parameterized by fd. This lets callers route
** output to anywhere — stdout, stderr, a real file, a
** socket — without having to mess with `printf` etc.
**
** THE BODY IS A ONE-LINER
** `write(fd, &c, 1)` is the system call that actually
** sends bytes to the kernel. We pass:
**   - `fd`:  where to send.
**   - `&c`:  address of the byte to send. `write` takes a
**            buffer (a memory address), not a value, so
**            we give it the address of our local `c`.
**   - `1`:   how many bytes to write. Just one.
**
** WHY NO ERROR HANDLING
** `write` can fail (return -1) if the fd is invalid or the
** kernel buffer is full. We don't propagate the error
** because the libft signature is `void` — there's nowhere
** to return a status code. Callers who care about errors
** should call `write` directly.
**
** RETURN VALUE
** None.
*/

#include "libft.h"

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}
