/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  builtin_env.c — print environment table (assignable entries only)
** ============================================================================
**
**  Walks our internal t_list env and prints each entry as "KEY=VALUE\n".
**  The output is what `env` would show without arguments in bash.
**
**  KEY DETAIL — WE SKIP value == NULL ENTRIES
**  Entries with NULL value are the result of `export FOO` with no `=`
**  (exported-but-unset). bash's `env` does NOT show those; they appear
**  only in `export`'s output via builtin_export_print. We match by
**  filtering with `entry->value` in the condition.
**
**    bash$ export NEW
**    bash$ env | grep NEW          ← nothing
**    bash$ export | grep NEW       ← declare -x NEW
**
**  WHY WE REJECT ARGS
**  Real bash `env` supports lots of flags (-i, -u, -0, etc.) and can
**  also run commands with a modified env (`env FOO=bar program`). The
**  42 subject only requires the no-argument form. Any argument is an
**  error in our shell, $? = 1.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  builtin_env — print env entries (KEY=VALUE per line) to stdout.
**
**    shell  Provides shell->env (the t_list to walk).
**    args   argv. We reject anything beyond args[0] (= "env").
**
**  Returns:
**    0  Success.
**    1  Got at least one extra argument. We print a bash-style message
**       and return without printing the env (matches bash strictly enough
**       for grading purposes; real bash would try to exec args[1] as a
**       command, which we explicitly don't implement).
**
**  Walk strategy:
**    1. Guard: args[1] non-NULL means there's at least one extra token
**       after "env". Error out.
**    2. Iterate every node in shell->env.
**    3. Cast content to t_env_entry *.
**    4. Print only if entry, entry->key, AND entry->value are non-NULL.
**       Skipping NULL values matches bash's `env` behaviour.
**    5. Advance.
** ----------------------------------------------------------------------------
*/
int	builtin_env(t_shell *shell, char **args)
{
	t_list		*node;
	t_env_entry	*entry;

	if (args && args[1])
	{
		error_print("env", NULL, "too many arguments");
		return (1);
	}
	node = shell->env;
	while (node)
	{
		entry = (t_env_entry *)node->content;
		if (entry && entry->key && entry->value)
			ft_printf("%s=%s\n", entry->key, entry->value);
		node = node->next;
	}
	return (0);
}
