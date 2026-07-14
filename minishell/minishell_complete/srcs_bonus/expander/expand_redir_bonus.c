/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_redir_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/25 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_redir_bonus.c — REDIRECTION TARGET EXPANSION (bonus)
** ============================================================================
**
**  A redirection target is the filename in `> file`, `< file`, `>> file`
**  (and the DELIMITER in `<< EOF`). In the bonus build it undergoes the
**  same expansions as a command word — variables, then word splitting,
**  then wildcard globbing — with one crucial difference:
**
**      A redirection needs EXACTLY ONE filename.
**
**  So after expansion we count the resulting words:
**     1 word   → use it as the target.
**     0 / many → "ambiguous redirect": bash refuses to guess. We do not
**                error out here (expansion must not fail the parse);
**                instead we set r->ambiguous, and the executor reports
**                "ambiguous redirect" and fails the command with exit 1
**                when it tries to apply the redirection.
**
**  Examples (cwd holds a.c, b.c, README.md):
**     > out.txt        → 1 word  → redirect to out.txt
**     < README*        → 1 match → redirect from README.md
**     > *.c            → 2 words → ambiguous redirect
**     > $VAR  (a b)    → 2 words → ambiguous redirect
**     < nomatch*       → 1 word  → literal "nomatch*" (open then fails)
**
**  HEREDOC DELIMITERS are NOT expanded or split — `<< EOF` always uses
**  the literal word EOF. We only strip quotes from it and record (in
**  r->quoted) whether it was quoted, which tells the heredoc collector
**  whether to expand the body lines.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  resolve_redir_target — split + glob the (already var-expanded) target
**                         and reduce it to a single filename.
**
**    r     The redir whose ->target was just expanded by expand_argv_slot
**          (so it may carry SPLIT_MARK bytes and/or a literal '*').
**    wild  1 if the ORIGINAL target text had an unquoted '*'.
**
**  Returns 0 on success (including the ambiguous case — that is not an
**  expansion failure), -1 on alloc failure.
**
**  We feed the target through process_slot — the very same splitter the
**  argv rebuild uses — with flag bit 1 set (quoteless) so an all-empty
**  target produces zero words rather than one "". Then:
**     exactly 1 word → free the old target, install the single result.
**     anything else  → set r->ambiguous; the executor handles it.
** ----------------------------------------------------------------------------
*/
static int	resolve_redir_target(t_redir *r, int wild)
{
	t_list	*list;
	char	*first;
	int		n;

	list = NULL;
	if (process_slot(&list, r->target, (wild & 1) | 2) < 0)
		return (ft_lstclear(&list, free), -1);
	n = ft_lstsize(list);
	if (n != 1)
	{
		r->ambiguous = 1;
		return (ft_lstclear(&list, free), 0);
	}
	first = ft_strdup((char *)list->content);
	ft_lstclear(&list, free);
	if (!first)
		return (-1);
	free(r->target);
	r->target = first;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  expand_redir_target — expand one redirection's target.
**
**    r      The redir node. May set r->quoted (heredoc) or r->ambiguous.
**    shell  For variable expansion.
**
**  Returns 0 on success, -1 on alloc failure.
**
**  File redirs: remember whether the raw target held an unquoted '*'
**  (must be checked BEFORE expansion rewrites the string), expand the
**  target like an argv slot, then resolve_redir_target reduces it to a
**  single filename (or flags it ambiguous).
**
**  Heredoc: the target is the DELIMITER — not expanded, not split. We
**  set r->quoted if it contained any quote, then strip the quotes.
** ----------------------------------------------------------------------------
*/
int	expand_redir_target(t_redir *r, t_shell *shell)
{
	char	*stripped;
	int		wild;

	if (r->type != TOK_HEREDOC)
	{
		wild = has_unquoted_star(r->target);
		if (expand_argv_slot(&r->target, shell) < 0)
			return (-1);
		return (resolve_redir_target(r, wild));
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
