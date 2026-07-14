/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  builtin_export.c — set or list exported env entries
** ============================================================================
**
**  bash semantics we implement:
**
**    export                  Print all entries (sorted) in `declare -x` form
**                             — handled by builtin_export_print.c.
**    export FOO               "Exported but unset": entry exists, value=NULL.
**                            Won't appear in env's output but will in export's.
**    export FOO=bar          Set FOO to "bar". Replace existing, or append.
**    export FOO=             Set FOO to empty string (DIFFERENT from above).
**    export 1foo=bar         Error: identifier must start with [A-Za-z_].
**    export a b c=1          Process each in turn; partial failures don't
**                            stop processing later args. $? = 1 if ANY failed.
**
**  IDENTIFIER VALIDATION
**  is_valid_identifier enforces shell-variable naming rules:
**    First char: [A-Za-z_]
**    Subsequent: [A-Za-z0-9_]  until end-of-string or '='
**  This is_ helper is exposed (non-static) because builtin_unset
**  also needs it.
**
**  HOW WE SPLIT "KEY=VALUE" WITHOUT MODIFYING THE INPUT
**  ft_strchr finds the '=' position. ft_substr makes a heap copy of
**  the key portion. eq+1 points at the value portion (a pointer into
**  the original string, not a copy). env_set duplicates value
**  internally, so it's safe to pass that borrowed pointer.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  is_valid_identifier — true if s is a legal shell variable name.
**
**    s  String to check. NULL or empty returns 0 (invalid).
**
**  Rules:
**    1. First char: must be a letter (upper or lower) OR underscore.
**    2. Subsequent chars (until end OR until '='): must be letter,
**       digit, or underscore.
**
**  We stop scanning at '=' because callers pass either:
**    - a plain name (e.g. "FOO")           — never reaches '='
**    - a NAME=VALUE pair (e.g. "FOO=bar") — we want to validate the NAME
**
**  Implementation: explicit character-range tests instead of ft_isalpha
**  etc. to keep the function self-contained and easy to read.
** ----------------------------------------------------------------------------
*/
int	is_valid_identifier(const char *s)
{
	int	i;

	if (!s || !*s)
		return (0);
	if (!((s[0] >= 'a' && s[0] <= 'z') || (s[0] >= 'A' && s[0] <= 'Z')
			|| s[0] == '_'))
		return (0);
	i = 1;
	while (s[i] && s[i] != '=')
	{
		if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z')
				|| (s[i] >= '0' && s[i] <= '9') || s[i] == '_'))
			return (0);
		i++;
	}
	return (1);
}

/*
** ----------------------------------------------------------------------------
**  export_set_arg — process one "NAME" or "NAME=VALUE" argument.
**
**    shell  For env access (set/find).
**    arg    The argv slot. Either "NAME" or "NAME=VALUE".
**
**  Returns 0 on success, 1 on any error.
**
**  Step by step:
**    1. is_valid_identifier validates the NAME portion (stops at '=').
**       On failure: print "export: <arg>: not a valid identifier",
**       return 1.
**
**    2. ft_strchr for '='. Two paths:
**
**    PATH A — no '=':
**      Argument is just "NAME". This is `export FOO` (no value).
**        - If FOO already exists in env, do nothing. bash leaves the
**          current value intact and just (re-)marks it as exported.
**        - Else, env_set with value = NULL (exported but unset).
**      Return 0.
**
**    PATH B — '=' present:
**      Extract NAME via ft_substr (length = eq - arg). Pass NAME and
**      (eq + 1) to env_set. eq+1 points at the byte after '=' — that
**      points into `arg` so we don't allocate; env_set dup's it.
**      Free our extracted NAME after env_set returns.
**      Return 1 if env_set failed (alloc), 0 otherwise.
** ----------------------------------------------------------------------------
*/
static int	export_set_arg(t_shell *shell, const char *arg)
{
	const char	*eq;
	char		*key;
	int			ret;

	if (!is_valid_identifier(arg))
	{
		error_print("export", arg, "not a valid identifier");
		return (1);
	}
	eq = ft_strchr(arg, '=');
	if (!eq)
	{
		if (!env_entry_find(shell->env, arg))
			env_set(&shell->env, arg, NULL);
		return (0);
	}
	key = ft_substr(arg, 0, eq - arg);
	if (!key)
		return (1);
	ret = env_set(&shell->env, key, eq + 1);
	free(key);
	if (ret < 0)
		return (1);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  builtin_export — public entry. Either list (no args) or set (with args).
**
**    shell  Provides env.
**    args   argv. args[0] = "export".
**
**  Returns 0 if every operation succeeded, 1 if any failed.
**
**  Flow:
**    1. No args → delegate to export_print_all (in builtin_export_print.c)
**       which sorts and prints every entry in `declare -x` format.
**    2. Has args → loop from i=1, process each via export_set_arg.
**       Track failure in `status`: if any single arg failed, $? is 1
**       at the end. We don't break the loop on failure — bash continues
**       processing later args even after one fails.
** ----------------------------------------------------------------------------
*/
int	builtin_export(t_shell *shell, char **args)
{
	int	i;
	int	status;

	if (!args || !args[1])
		return (export_print_all(shell->env));
	status = 0;
	i = 1;
	while (args[i])
	{
		if (export_set_arg(shell, args[i]) != 0)
			status = 1;
		i++;
	}
	return (status);
}
