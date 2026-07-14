/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_fields.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/25 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_fields.c — WORD-SPLITTING SUPPORT  (shared helpers)
** ============================================================================
**
**  After variable expansion, an UNQUOTED $VAR whose value held spaces
**  must become several arguments (bash "word splitting"). expand_dollar
**  marked every such whitespace byte with SPLIT_MARK (0x1F). The actual
**  splitting of argv happens in expand_rebuild.c; this file holds the
**  three small helpers it (and the redir / heredoc code) rely on:
**
**    mark_quoteless  — records, per argv slot, whether the ORIGINAL
**                      text had any quote character. A field is removed
**                      when it expands to "" only if it was quoteless.
**    unmark_splits   — turns SPLIT_MARK bytes back into spaces. Used by
**                      contexts that must NOT split (heredoc bodies,
**                      redirection targets): the marker is an internal
**                      artifact and must never reach a filename or a
**                      heredoc's content.
**    count_pieces    — counts how many arguments one expanded slot will
**                      yield once split, so rebuild_argv can size the
**                      new argv array in a single up-front allocation.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  mark_quoteless — build a parallel flag array: 1 = slot had no quotes.
**
**    argv  Scanned BEFORE expansion rewrites it. NULL → return NULL.
**
**  Returns a fresh ft_calloc'd int[] of (argv length + 1), caller frees.
**  flags[i] == 1 iff argv[i] contained neither ' nor ". NULL on alloc
**  failure. The empty-field rule (in count_pieces / fill_pieces) keeps
**  a quoted empty word ("" or "$UNSET") but drops a quoteless one.
** ----------------------------------------------------------------------------
*/
int	*mark_quoteless(char **argv)
{
	int	*flags;
	int	n;
	int	i;

	if (!argv)
		return (NULL);
	n = 0;
	while (argv[n])
		n++;
	flags = ft_calloc(n + 1, sizeof(int));
	if (!flags)
		return (NULL);
	i = 0;
	while (i < n)
	{
		if (!ft_strchr(argv[i], '\'') && !ft_strchr(argv[i], '"'))
			flags[i] = 1;
		i++;
	}
	return (flags);
}

/*
** ----------------------------------------------------------------------------
**  unmark_splits — replace every SPLIT_MARK byte in `s` with a space.
**
**    s  String to fix up in place. NULL-safe.
**
**  Used where word splitting must NOT happen but the value still went
**  through expand_vars (which always marks): heredoc body lines and
**  redirection targets in the mandatory build. Restores the marker to
**  the plain space it stood in for.
** ----------------------------------------------------------------------------
*/
void	unmark_splits(char *s)
{
	if (!s)
		return ;
	while (*s)
	{
		if (*s == SPLIT_MARK)
			*s = ' ';
		s++;
	}
}

/*
** ----------------------------------------------------------------------------
**  count_pieces — how many argv entries one expanded slot becomes.
**
**    s          The expanded slot (may contain SPLIT_MARK bytes).
**    quoteless  1 if the original slot had no quotes.
**
**  Splitting rule: a run of consecutive SPLIT_MARK bytes is ONE
**  delimiter (no empty field between), and leading/trailing markers
**  produce no empty field — exactly bash's IFS-whitespace behaviour.
**  So we count maximal non-empty runs of non-marker bytes.
**
**  Empty-field rule: if a slot yields ZERO pieces it still counts as 1
**  when it was quoted (a quoted empty word survives, e.g. "" or
**  "$UNSET"); a quoteless empty slot counts as 0 and vanishes.
** ----------------------------------------------------------------------------
*/
int	count_pieces(const char *s, int quoteless)
{
	int	n;
	int	i;
	int	start;

	n = 0;
	i = 0;
	while (1)
	{
		start = i;
		while (s[i] && s[i] != SPLIT_MARK)
			i++;
		if (i > start)
			n++;
		if (!s[i++])
			break ;
	}
	if (n == 0 && !quoteless)
		n = 1;
	return (n);
}
