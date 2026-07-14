/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_rebuild.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/25 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_rebuild.c — REBUILD argv AFTER WORD SPLITTING
** ============================================================================
**
**  THE JOB
**  After every argv slot has been expanded (variables substituted,
**  quotes stripped), some slots may contain SPLIT_MARK bytes — split
**  points left by expand_dollar where an unquoted $VAR's value held
**  whitespace. rebuild_argv produces a NEW argv where each such slot
**  has been broken into its separate words:
**
**       X="a b c"        argv before:  [echo] [$X]
**       echo $X          argv after :  [echo] [a] [b] [c]
**
**  An unquoted slot that expands to nothing disappears entirely; a
**  quoted empty word ("" / "$UNSET") survives as one empty argument.
**
**  WHY TWO PASSES (count, then fill)
**  We do not use a linked list here. Instead:
**    pass 1 — count_total sums count_pieces over every slot, giving the
**             exact size of the final argv.
**    pass 2 — fill_pieces writes the split substrings into the array.
**  One ft_calloc, no realloc (the 42 subject forbids realloc), no list
**  bookkeeping. The array is NULL-terminated by ft_calloc's zero-fill.
**
**  OWNERSHIP / FAILURE
**  The new array holds fresh ft_substr / ft_strdup strings. On success
**  we ft_free_split the OLD argv and install the new one. On any alloc
**  failure mid-fill we ft_free_split the partial new array (its unused
**  tail is still NULL from calloc, so the walk stops cleanly) and leave
**  cmd->argv untouched, so the caller's cmd_free_list frees it normally
**  — no leak, no double free.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  place — store `str` at out[at]; advance the write index.
**
**    out  Destination array.
**    at   Current write index.
**    str  String to store (typically a just-made ft_substr / ft_strdup).
**
**  Returns at + 1 on success, or -1 if str is NULL (alloc failed in the
**  caller). Centralising the NULL check keeps fill_pieces short.
** ----------------------------------------------------------------------------
*/
static int	place(char **out, int at, char *str)
{
	if (!str)
		return (-1);
	out[at] = str;
	return (at + 1);
}

/*
** ----------------------------------------------------------------------------
**  count_total — sum of count_pieces over every slot of argv.
**
**    argv   The expanded (pre-rebuild) argv.
**    flags  Quoteless flags from mark_quoteless.
**
**  Returns the exact number of entries the rebuilt argv will hold.
** ----------------------------------------------------------------------------
*/
static int	count_total(char **argv, int *flags)
{
	int	total;
	int	i;

	total = 0;
	i = 0;
	while (argv[i])
	{
		total += count_pieces(argv[i], flags[i]);
		i++;
	}
	return (total);
}

/*
** ----------------------------------------------------------------------------
**  fill_pieces — write the split words of one slot into `out`.
**
**    out        Destination array.
**    at         Current write index.
**    s          The expanded slot (may contain SPLIT_MARK bytes).
**    quoteless  1 if the original slot had no quotes.
**
**  Returns the next free index, or -1 on alloc failure.
**
**  Walks maximal non-empty runs of non-marker bytes, ft_substr's each
**  into out via place(). If the slot produced no run AND it was quoted,
**  emits one empty string (the quoted-empty-word rule). A quoteless
**  empty slot emits nothing — the word vanishes.
** ----------------------------------------------------------------------------
*/
static int	fill_pieces(char **out, int at, const char *s, int quoteless)
{
	int	i;
	int	start;
	int	any;

	any = 0;
	i = 0;
	while (1)
	{
		start = i;
		while (s[i] && s[i] != SPLIT_MARK)
			i++;
		if (i > start)
		{
			at = place(out, at, ft_substr(s, start, i - start));
			if (at < 0)
				return (-1);
			any = 1;
		}
		if (!s[i++])
			break ;
	}
	if (!any && !quoteless)
		return (place(out, at, ft_strdup("")));
	return (at);
}

/*
** ----------------------------------------------------------------------------
**  rebuild_argv — replace cmd->argv with its word-split form.
**
**    cmd    The command whose argv to rebuild. NULL argv → no-op.
**    flags  Quoteless flags from mark_quoteless (one per old slot).
**
**  Returns 0 on success (or no-op), -1 on alloc failure.
**
**  Pass 1 sizes the array; pass 2 fills it. On success the old argv is
**  released and the new one installed. On failure the partial new
**  array is freed and cmd->argv is left intact for the caller to clean.
** ----------------------------------------------------------------------------
*/
int	rebuild_argv(t_cmd *cmd, int *flags)
{
	char	**out;
	int		i;
	int		at;

	if (!cmd->argv)
		return (0);
	out = ft_calloc(count_total(cmd->argv, flags) + 1, sizeof(char *));
	if (!out)
		return (-1);
	i = 0;
	at = 0;
	while (cmd->argv[i])
	{
		at = fill_pieces(out, at, cmd->argv[i], flags[i]);
		if (at < 0)
			return (ft_free_split(out), -1);
		i++;
	}
	ft_free_split(cmd->argv);
	cmd->argv = out;
	return (0);
}
