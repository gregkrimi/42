/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expander.c — TOP-LEVEL EXPANSION (PIPELINE STAGE 3 of 4)
** ============================================================================
**
**  After parse() builds the t_cmd list, every argv slot and every redir
**  target still contains the RAW text from the input — quotes intact,
**  $variables unexpanded. The expander rewrites them in-place.
**
**  TWO STAGES PER STRING
**    1. expand_vars  — Walk the string, copy literal chars to a fresh
**                      buffer, but when we hit $NAME (or $?) substitute
**                      the value. Quote awareness is RESPECTED: inside
**                      single quotes, $ is literal; inside double
**                      quotes (or unquoted), $ expands.
**    2. strip_quotes — Walk the post-expansion string and DELETE the
**                      outer quote characters that signalled the regions
**                      above. The shell uses quotes as instructions; by
**                      the time the executor runs, they've done their
**                      job and shouldn't appear in argv.
**
**  EXAMPLE
**    Input argv slot:    "hello $USER, $? jobs"
**    After expand_vars:  "hello bob, 0 jobs"    (quotes still there)
**    After strip_quotes: hello bob, 0 jobs      (quotes gone)
**
**  HEREDOC TARGETS ARE SPECIAL
**  For a heredoc, the "target" is the DELIMITER (e.g. EOF in
**  `<< EOF`). The delimiter is matched LITERALLY against body lines,
**  so we don't expand $ inside it. We do strip quotes (so `<<"EOF"`
**  and `<<EOF` both produce delimiter "EOF"). The presence of any
**  quote in the original delimiter ALSO sets r->quoted = 1, which
**  later tells preprocess_heredocs to suppress $-expansion in body
**  lines.
**
**  WHY WE FREE *slot AND ASSIGN A NEW STRING
**  Each argv string in cmd is independently allocated. After we
**  produce a new (potentially-shorter) expanded+stripped version, we
**  swap it in: free the old, assign the new. cmd_free_list (run later)
**  walks argv freeing whatever pointers are there — works correctly
**  whether they're the originals or our replacements.
**
**  WHY THE EMPTY-STRING DROP ISN'T HERE
**  Bash drops argv slots that expanded to "" UNLESS they were quoted
**  ("$undef" stays as an empty arg; $undef alone disappears). We
**  don't implement this drop in this version — every argv slot
**  survives, even if empty. Acceptable for the 42 subject.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  expand_argv_slot — apply expand_vars + strip_quotes to one argv slot.
**
**    slot   Pointer to the argv slot. *slot is the current string; we
**           swap it for the new processed string.
**    shell  Provides env (for $VAR) and last_status (for $?).
**
**  Returns 0 on success, -1 on alloc failure.
**
**  Sequence:
**    1. expand_vars produces a new heap string with $-references
**       replaced by their values. May fail (return NULL) on alloc.
**    2. strip_quotes produces ANOTHER new string with quote chars
**       removed. We can free `expanded` now — it's served its
**       purpose.
**    3. Free the original *slot pointer.
**    4. Install `stripped` as the new value of *slot.
**
**  If expand_vars succeeds but strip_quotes fails, we leak `expanded`?
**  No — we free it BEFORE the strip_quotes NULL check. So either way,
**  expanded is freed exactly once.
** ----------------------------------------------------------------------------
*/
static int	expand_argv_slot(char **slot, t_shell *shell)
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
**  expand_redir_target — handle one redir's target string.
**
**    r      The redir node. We may set r->quoted as a side effect
**           (for heredoc).
**    shell  Provides env / last_status.
**
**  Returns 0 on success, -1 on alloc failure.
**
**  Two branches:
**
**    1. File redirs (REDIR_IN / REDIR_OUT / REDIR_APPEND):
**       Treat target like an argv slot — expand variables, strip
**       quotes. Filenames CAN contain $-expansions and quotes:
**           > "$LOGFILE"        → > /var/log/...
**           > 'literal $name'   → > literal $name
**       Delegated to expand_argv_slot, then unmark_splits restores any
**       SPLIT_MARK bytes to spaces: a redirection target is a single
**       filename and is never word-split in this implementation.
**
**    2. Heredoc (TOK_HEREDOC):
**       The target is the DELIMITER. We DO NOT expand $ inside the
**       delimiter — bash treats the delimiter literally. We DO strip
**       quotes (so EOF and "EOF" both produce delimiter "EOF").
**       BUT — the presence of any quote in the original delimiter
**       marks the body as "literal-only" (no $ expansion in body
**       lines either). We detect that by scanning for ' or " BEFORE
**       stripping, and set r->quoted = 1 if found. The heredoc
**       collection loop (preprocess_heredocs) reads r->quoted and
**       skips expand_vars on body lines accordingly.
** ----------------------------------------------------------------------------
*/
static int	expand_redir_target(t_redir *r, t_shell *shell)
{
	char	*stripped;

	if (r->type != TOK_HEREDOC)
	{
		if (expand_argv_slot(&r->target, shell) < 0)
			return (-1);
		unmark_splits(r->target);
		return (0);
	}
	if (ft_strchr(r->target, '\'') || ft_strchr(r->target, '"'))
		r->quoted = 1;
	stripped = strip_quotes(r->target);
	if (!stripped)
		return (-1);
	free(r->target);
	r->target = stripped;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  expand_cmd — apply expansion to every argv slot and every redir
**               target on one cmd, then drop empty unquoted args.
**
**    shell  For env / status access.
**    cmd    The cmd to expand.
**
**  Returns 0 on success, -1 on alloc failure (in which case the cmd
**  is left partially expanded — the caller (expand_pipeline) bails
**  out and cmd_free_list cleans up).
**
**  Sequence:
**    1. mark_quoteless — record, per argv slot, whether the ORIGINAL
**       text had any quote char. Must run BEFORE expansion, which
**       rewrites the slots. NULL argv yields NULL flags (fine).
**    2. Walk argv slots, expand_argv_slot each (variable substitution
**       + quote stripping). expand_vars marks unquoted-expansion
**       whitespace with SPLIT_MARK as it goes.
**    3. rebuild_argv — split every slot on SPLIT_MARK, so an unquoted
**       $VAR with spaces becomes several arguments and an empty
**       unquoted slot vanishes. See expand_rebuild.c.
**    4. Walk redirs, expand each target.
**
**  Redir targets are expanded but NOT word-split here — expand_redir_
**  target calls unmark_splits so a target keeps its spaces literal.
** ----------------------------------------------------------------------------
*/
static int	expand_cmd(t_shell *shell, t_cmd *cmd)
{
	t_redir	*r;
	int		*flags;
	int		i;

	flags = mark_quoteless(cmd->argv);
	if (cmd->argv && !flags)
		return (-1);
	i = 0;
	while (cmd->argv && cmd->argv[i])
	{
		if (expand_argv_slot(&cmd->argv[i], shell) < 0)
			return (free(flags), -1);
		i++;
	}
	if (cmd->argv && rebuild_argv(cmd, flags) < 0)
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
**  expand_pipeline — public entry. Apply expansion to every cmd in
**                    the pipeline.
**
**    shell  Threaded through to inner helpers.
**    cmds   Head of the t_cmd list.
**
**  Returns 0 on success, -1 on alloc failure (caller cleans up cmds).
**
**  Plain walk: for each cmd, call expand_cmd; bail on first failure.
**  The pipeline is short (typically 1-4 stages), so the loop's
**  asymptotic cost is dominated by the string-rebuilds inside
**  expand_vars, not by this outer walk.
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
