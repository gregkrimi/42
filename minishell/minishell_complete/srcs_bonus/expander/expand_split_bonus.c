/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_split_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/25 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_split_bonus.c — PER-SLOT WORD SPLITTING + WILDCARD GLOB
** ============================================================================
**
**  process_slot is the heart of the bonus argv rebuild. For ONE already-
**  expanded argv slot it:
**
**    1. SPLITS the slot on SPLIT_MARK into words. SPLIT_MARK bytes were
**       placed by expand_dollar wherever an UNQUOTED $VAR's value held
**       whitespace. Consecutive markers collapse (one delimiter), and
**       leading/trailing markers create no empty word — exactly bash's
**       IFS-whitespace splitting.
**    2. For EACH resulting word, calls emit_word, which performs
**       pathname expansion (globbing) if the slot carried a wildcard.
**
**  Order matters: variable expansion already happened (upstream), then
**  splitting, then globbing — the same order bash uses.
**
**  THE EMPTY-FIELD RULE
**  If a slot yields zero words it disappears (e.g. unquoted $EMPTY),
**  UNLESS it was quoted, in which case one empty argument survives
**  (e.g. "" or "$UNSET"). flagbits bit 1 records "was quoteless".
**
**  process_slot is reused by expand_redir_bonus.c to resolve a single
**  redirection target (split + glob, then count the results).
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  unmark_splits — replace every SPLIT_MARK byte in `s` with a space.
**
**    s  String to fix up in place. NULL-safe.
**
**  SPLIT_MARK is an internal artifact. Contexts that must NOT word-split
**  (heredoc body lines) but still ran the value through expand_vars call
**  this to restore the marker to the plain space it stood in for. It is
**  also used to make an "ambiguous redirect" error message printable.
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
**  emit_word — append ONE word to the list, globbing it if `wild`.
**
**    list  Output list.
**    word  An OWNED string (a fresh ft_substr / ft_strdup). emit_word
**          takes responsibility for it on every path.
**    wild  1 if the slot this word came from had an unquoted '*'.
**
**  Returns 0 on success, -1 on alloc failure.
**
**  If wild and glob_cwd finds matches, `word` is discarded and the
**  match strings are transferred instead. Otherwise (no wildcard, or a
**  wildcard with no match — bash leaves an unmatched pattern literal)
**  the word itself is handed to add_str, which owns it on success and
**  frees it on failure.
** ----------------------------------------------------------------------------
*/
static int	emit_word(t_list **list, char *word, int wild)
{
	char	**matches;

	if (wild)
	{
		matches = glob_cwd(word);
		if (matches)
		{
			free(word);
			return (transfer_matches(list, matches));
		}
	}
	return (add_str(list, word));
}

/*
** ----------------------------------------------------------------------------
**  process_slot — split one expanded slot into words and emit each.
**
**    list      Output list to append onto.
**    slot      The expanded slot (READ-only; may hold SPLIT_MARK bytes).
**    flagbits  bit 0 — slot had an unquoted '*' (glob its words).
**              bit 1 — slot was quoteless (drop it if it yields "").
**
**  Returns 0 on success, -1 on alloc failure.
**
**  Walks maximal non-empty runs of non-marker bytes, ft_substr's each
**  and hands it to emit_word. If the slot produced no word and was NOT
**  quoteless, emits one empty string (the quoted-empty-word rule).
**  ft_substr failing OR emit_word failing both short-circuit to -1
**  with no leak (emit_word already owns/frees a word it was given).
** ----------------------------------------------------------------------------
*/
int	process_slot(t_list **list, const char *slot, int flagbits)
{
	char	*piece;
	int		start;
	int		i;
	int		count;

	i = 0;
	count = 0;
	while (1)
	{
		start = i;
		while (slot[i] && slot[i] != SPLIT_MARK)
			i++;
		if (i > start)
		{
			piece = ft_substr(slot, start, i - start);
			if (!piece || emit_word(list, piece, flagbits & 1) < 0)
				return (-1);
			count++;
		}
		if (!slot[i++])
			break ;
	}
	if (count || (flagbits & 2))
		return (0);
	return (add_str(list, ft_strdup("")));
}
