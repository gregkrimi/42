/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_getenv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_getenv
** ---------
** Searches `envp` for an environment variable named `key`
** and returns a pointer to its value. Returns NULL if the
** variable is not set.
**
** Mirrors libc's `getenv` from `<stdlib.h>`, but takes the
** envp explicitly instead of reading the global `environ`
** variable (we can't use globals).
**
** WHAT IS `envp`, EXACTLY
** Every C program's `main` can be written with three args:
**     int main(int argc, char **argv, char **envp);
** `envp` is a NULL-terminated array of strings, where each
** string has the form `"KEY=value"`. Concrete example, what
** envp might look like when you run a program:
**
**     envp[0] = "PATH=/usr/local/bin:/usr/bin:/bin"
**     envp[1] = "HOME=/Users/nlouis-a"
**     envp[2] = "USER=nlouis-a"
**     envp[3] = "TERM=xterm-256color"
**     envp[4] = "LANG=en_US.UTF-8"
**     envp[5] = NULL                 ← terminator
**
** The kernel sets this up when it starts your program.
** Each entry is one shell variable from the parent
** process's environment.
**
** WHY YOU'D NEED `ft_getenv`
** Pipex is the main consumer: when the user types
** `cat | grep foo`, pipex needs to find the executable
** for `cat` and `grep` somewhere on disk. The standard
** answer is "look in each directory listed in PATH". To
** read PATH, pipex calls `ft_getenv(envp, "PATH")`.
**
** STEP BY STEP
**
** 1. NULL GUARDS
**    `if (!envp || !key) return (NULL);`
**    Defensive — both inputs must be valid.
**
** 2. MEASURE THE KEY
**    `klen = ft_strlen(key);` — we'll need this length to
**    compare envp entries against the key.
**
** 3. WALK envp UNTIL THE NULL SENTINEL
**    `while (envp[i])` — stop when we hit the NULL marker
**    at the end of the array.
**
** 4. CHECK EACH ENTRY
**    `ft_strncmp(envp[i], key, klen) == 0` — does the
**    entry start with our key? (We're matching the FIRST
**    klen bytes only, so a key like "PATH" would also
**    match an entry "PATHEXT=..." if we stopped here.)
**
**    `&& envp[i][klen] == '='` — to disambiguate, also
**    require that the byte AT position `klen` is the '='.
**    For "PATH" (klen=4) this means envp[i][4] must be
**    '=', which is true for "PATH=..." but not for
**    "PATHEXT=...". So both checks together precisely
**    identify the right entry.
**
** 5. RETURN POINTER TO THE VALUE
**    `return (envp[i] + klen + 1);` — skip past the key
**    and the '=' and return a pointer into the same
**    string at the start of the value. For
**    "PATH=/usr/bin", with klen=4, we return a pointer
**    to "/usr/bin".
**
** OWNERSHIP
** The returned pointer is INTO `envp[i]` — we do NOT copy
** the value. Callers must not free it, and they must not
** modify it (writing through this pointer would corrupt
** envp). If you need a modifiable copy, `ft_strdup` it.
**
** 6. NOT FOUND
** If we walk the whole array without a match, return NULL.
** Caller should check.
**
** RETURN VALUE
** Pointer to the value (read-only), or NULL if `key` is
** not in `envp`.
*/

#include "libft.h"

char	*ft_getenv(char **envp, const char *key)
{
	size_t	klen;
	int		i;

	if (!envp || !key)
		return (NULL);
	klen = ft_strlen(key);
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], key, klen) == 0 && envp[i][klen] == '=')
			return (envp[i] + klen + 1);
		i++;
	}
	return (NULL);
}
