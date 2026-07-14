/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expander_bonus.c — PIPELINE-LEVEL EXPANSION + WILDCARD HOOK
** ============================================================================
**
**  Same shape as mandatory expander. ONE new responsibility: detect
**  wildcards (unquoted `*`) BEFORE expand_vars rewrites argv, then,
**  after standard expansion, call expand_wildcards_in_argv to
**  glob-expand the marked slots.
**
**  WHY DETECT WILDCARDS BEFORE EXPANSION
**  Bash does NOT glob-expand the RESULT of variable substitution.
**  Example: if $X = "*.c", then `echo $X` prints "*.c" literally,
**  whereas `echo *.c` (literal `*` in source) expands to all .c files.
**  We must therefore look at the ORIGINAL argv text (pre-expand_vars)
**  to decide whether each slot's `*` is "in scope" for globbing.
**
**  WE STORE THAT DECISION IN A PARALLEL int[] flags ARRAY
**  Indexed by argv slot. flags[i] == 1 iff the i-th original argv
**  string contained an unquoted '*'. After standard expansion has
**  run on every slot, we pass the flags + the now-expanded argv to
**  expand_wildcards_in_argv, which rebuilds argv accordingly.
**
**  WHY THE ALLOC IS n+1 INSTEAD OF n
**  ft_calloc(0, ...) is implementation-defined per the C standard
**  (some return NULL, some return a usable 1-byte allocation). The
**  +1 guarantees we always allocate at least 1 byte even for an empty
**  argv (cmd is just redirs), avoiding the NULL-from-calloc trap.
**
**  REDIRECTION-TARGET EXPANSION IS IN A SEPARATE FILE
**  expand_redir_target / resolve_redir_target live in
**  expand_redir_bonus.c — norm caps each file at 5 functions, and
**  this file is already full (expand_argv_slot, mark_and_expand_argv,
**  expand_cmd, expand_pipeline).
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  expand_argv_slot — run expand_vars + strip_quotes on one slot.
**  Identical to mandatory.
** ----------------------------------------------------------------------------
*/
int	expand_argv_slot(char **slot, t_shell *shell)
{
	char	*expanded;
	char	*stripped;

	expanded = expand_vars(*slot, shell);
	if (!expanded)
		return (-1);
	stripped = strip_quotes(expanded);
	free(expanded);
	if (!stripped)
		return (-1);
	free(*slot);
	*slot = stripped;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  mark_and_expand_argv — for each argv slot:
**                          1. Compute a 2-bit flag for the ORIGINAL
**                             slot text (must be done BEFORE the slot
**                             is rewritten by expansion).
**                          2. Run expand_argv_slot (variable expansion +
**                             quote stripping).
**
**    cmd        Holds the argv to process.
**    shell      Threaded through to expand_vars.
**    out_flags  Output: a fresh ft_calloc'd int[] sized to argv count +1.
**               Caller frees. NULL on alloc failure.
**
**  THE FLAG BITS (per slot, consumed later by expand_wildcards_in_argv)
**     bit 0 (value 1) — the slot contained an unquoted '*' → it is a
**                       glob pattern to expand against the cwd.
**     bit 1 (value 2) — the slot contained NO quote character → if it
**                       expands to "", the argument must be dropped
**                       entirely (bash's empty-unquoted-field rule, so
**                       `$EMPTY echo hi` runs `echo hi`).
**
**  Returns 0 on success, -1 on alloc fail or per-slot expansion failure.
**  On failure, *out_flags is freed (the function returns -1).
**
**  Key invariant: WE COMPUTE FLAGS[i] BEFORE WE EXPAND ARGV[i] in the
**  same iteration. Since expand_argv_slot only rewrites argv[i], not
**  argv[i+1..n], the next iteration still sees the original at i+1.
**  Combining the mark and expand into one loop is therefore safe.
** ----------------------------------------------------------------------------
*/
static int	mark_and_expand_argv(t_cmd *cmd, t_shell *shell, int **out_flags)
{
	int	*flags;
	int	n;
	int	i;

	n = 0;
	while (cmd->argv && cmd->argv[n])
		n++;
	flags = ft_calloc(n + 1, sizeof(int));
	if (!flags)
		return (-1);
	i = 0;
	while (cmd->argv && cmd->argv[i])
	{
		flags[i] = has_unquoted_star(cmd->argv[i]);
		if (!ft_strchr(cmd->argv[i], '\'') && !ft_strchr(cmd->argv[i], '"'))
			flags[i] |= 2;
		if (expand_argv_slot(&cmd->argv[i], shell) < 0)
			return (free(flags), -1);
		i++;
	}
	*out_flags = flags;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  expand_cmd — full expansion for one cmd: argv (with wildcards) + redirs.
**
**    shell  For env / status.
**    cmd    The cmd to expand.
**
**  Returns 0 on success, -1 on alloc failure.
**
**  Sequence:
**    1. mark_and_expand_argv: pre-mark wildcards, then run standard
**       expansion on each argv slot.
**    2. expand_wildcards_in_argv: rebuild argv replacing each marked
**       slot with glob matches. No-op if no slot was marked.
**    3. Walk redirs, expand each target.
**
**  On any failure: free the flags array (always allocated by step 1
**  even on per-slot fail — step 1 only NULL-returns before alloc).
** ----------------------------------------------------------------------------
*/
static int	expand_cmd(t_shell *shell, t_cmd *cmd)
{
	int		*flags;
	t_redir	*r;

	if (mark_and_expand_argv(cmd, shell, &flags) < 0)
		return (-1);
	if (expand_wildcards_in_argv(cmd, flags) < 0)
		return (free(flags), -1);
	free(flags);
	r = cmd->redirs;
	while (r)
	{
		if (expand_redir_target(r, shell) < 0)
			return (-1);
		r = r->next;
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  expand_pipeline — public. Walk a t_cmd list, expand each cmd.
**  Identical contract to mandatory; called by execute_pipeline just
**  before it runs a NODE_PIPELINE leaf of the AST (lazy expansion, so
**  the right side of `&&` / `||` sees the left side's state changes).
** ----------------------------------------------------------------------------
*/
int	expand_pipeline(t_shell *shell, t_cmd *cmds)
{
	while (cmds)
	{
		if (expand_cmd(shell, cmds) < 0)
			return (-1);
		cmds = cmds->next;
	}
	return (0);
}
