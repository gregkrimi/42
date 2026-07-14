/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_wildcard_argv_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_wildcard_argv_bonus.c — REBUILD ARGV AFTER WILDCARD EXPANSION
** ============================================================================
**
**  One wildcard slot can expand to ANY number of filenames (0, 1, many).
**  The subject forbids realloc, so we can't grow argv in place. Strategy:
**
**     1. Walk cmd->argv, processing each slot:
**           non-wildcard          → add ONE duplicate of the original
**           wildcard + matches    → add EACH matched filename
**           wildcard + no matches → add ONE duplicate of the original
**                                   (bash's default no-match policy:
**                                    leave the pattern literal)
**        Add destination: an libft t_list, growing one node per string.
**
**     2. After the walk, the t_list holds exactly the new argv content,
**        in order. Allocate a new char **, transfer each node's content
**        pointer, clear the list (nodes only — strings transferred).
**
**     3. Free cmd->argv (the ORIGINAL strings — they were dup'd in step 1,
**        so the originals are no longer needed). Install the new argv.
**
**  WHY DUPLICATE INSTEAD OF TRANSFER FROM cmd->argv
**  If process_slot transferred cmd->argv[i] to the list directly, we'd
**  have aliasing: the same string pointer in both cmd->argv and the list.
**  On a partial-failure path, ft_lstclear-with-free would free strings
**  that cmd->argv also points at, and a later cmd_free_list would
**  double-free.
**
**  Duplicating costs one extra strdup per non-wildcard slot, but makes
**  ownership crystal clear: cmd->argv owns the originals; the list owns
**  the dups. On success the originals are freed and the dups become the
**  new argv. On failure the dups die with the list; the originals
**  survive to be cleaned up by cmd_free_list.
**
**  EARLY EXIT WHEN NO WILDCARDS PRESENT
**  Most invocations of expand_wildcards_in_argv get flags = all zeros
**  (no `*` anywhere in the command). The opening loop short-circuits
**  in that common case, returning immediately and avoiding any allocs.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  add_str — append a string to *list as an ft_lstnew node.
**
**    list  Pointer to head pointer.
**    s     Already-allocated string. add_str TAKES OWNERSHIP — on
**          success it goes into the list; on failure it's freed.
**
**  Returns 0 on success, -1 on alloc fail.
** ----------------------------------------------------------------------------
*/
int	add_str(t_list **list, char *s)
{
	t_list	*node;

	if (!s)
		return (-1);
	node = ft_lstnew(s);
	if (!node)
	{
		free(s);
		return (-1);
	}
	ft_lstadd_back(list, node);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  transfer_matches — move every string in matches[] to the list.
**
**    list     Output list.
**    matches  NULL-terminated char ** from glob_cwd. We TAKE OWNERSHIP
**             of every string AND the outer array.
**
**  Returns 0 on success, -1 on the first alloc failure (in which case
**  any remaining matches AND the outer array are freed before returning).
**
**  add_str owns each transferred string on its success path. On its
**  failure path it frees the string we gave it. We then walk past `i`
**  and free the rest of matches (the ones we haven't yet handed off).
** ----------------------------------------------------------------------------
*/
int	transfer_matches(t_list **list, char **matches)
{
	int	i;
	int	j;

	i = 0;
	while (matches[i])
	{
		if (add_str(list, matches[i]) < 0)
		{
			j = i + 1;
			while (matches[j])
				free(matches[j++]);
			free(matches);
			return (-1);
		}
		i++;
	}
	free(matches);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  list_to_argv — convert the list into a new char ** and install it
**                 on cmd, freeing the old argv.
**
**    cmd   The cmd whose argv we replace.
**    list  Input list, owned by us. List nodes get freed; content
**          pointers are TRANSFERRED to the new argv (we NULL them
**          before ft_lstclear so the del function doesn't double-free).
**
**  Returns 0 on success, -1 on alloc fail (list intact for caller cleanup).
**
**  On alloc fail of new_argv, the list and cmd->argv are both untouched
**  so the caller can free both via ft_lstclear and cmd_free_list later.
** ----------------------------------------------------------------------------
*/
static int	list_to_argv(t_cmd *cmd, t_list *list)
{
	int		count;
	char	**new_argv;
	int		i;
	t_list	*node;

	count = ft_lstsize(list);
	new_argv = ft_calloc(count + 1, sizeof(char *));
	if (!new_argv)
		return (-1);
	i = 0;
	node = list;
	while (node)
	{
		new_argv[i++] = (char *)node->content;
		node->content = NULL;
		node = node->next;
	}
	ft_lstclear(&list, free);
	if (cmd->argv)
		ft_free_split(cmd->argv);
	cmd->argv = new_argv;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  expand_wildcards_in_argv — public entry. Rebuild cmd->argv so each
**                              slot is word-split and glob-expanded.
**
**    cmd    The cmd to rebuild. NULL argv → no-op.
**    flags  Per-slot bitmask from mark_and_expand_argv in
**           expander_bonus.c (bit 0 = had '*', bit 1 = quoteless).
**
**  Returns 0 on success, -1 on alloc fail.
**
**  We always rebuild: any slot may carry SPLIT_MARK bytes (word-split
**  points) which only process_slot can resolve, so a cheap pre-scan
**  would have to inspect every byte anyway. Each slot goes through
**  process_slot (split + glob); the resulting t_list is converted to a
**  fresh char ** and installed on cmd. On failure the partial list is
**  cleared and cmd->argv is left intact for the caller to free.
** ----------------------------------------------------------------------------
*/
int	expand_wildcards_in_argv(t_cmd *cmd, int *flags)
{
	t_list	*list;
	int		i;

	if (!cmd->argv)
		return (0);
	list = NULL;
	i = 0;
	while (cmd->argv[i])
	{
		if (process_slot(&list, cmd->argv[i], flags[i]) < 0)
		{
			ft_lstclear(&list, free);
			return (-1);
		}
		i++;
	}
	return (list_to_argv(cmd, list));
}

/*
** ----------------------------------------------------------------------------
**  has_unquoted_star — does `s` contain a '*' outside any quotes?
**
**    s  The ORIGINAL (pre-expansion) slot or redir target.
**
**  Returns 1 if an unquoted '*' is present, 0 otherwise.
**
**  Runs the same three-state quote machine used throughout the
**  expander (state 0 = unquoted, 1 = single-quoted, 2 = double-
**  quoted). A '*' seen in state 0 is a real wildcard; a quoted '*'
**  is a literal asterisk and must not trigger globbing. Checked on
**  the raw text BEFORE expansion, because bash does not glob the
**  RESULT of a variable expansion.
** ----------------------------------------------------------------------------
*/
int	has_unquoted_star(const char *s)
{
	int	state;

	state = 0;
	while (*s)
	{
		if (state == 0 && *s == '\'')
			state = 1;
		else if (state == 0 && *s == '"')
			state = 2;
		else if (state == 1 && *s == '\'')
			state = 0;
		else if (state == 2 && *s == '"')
			state = 0;
		else if (state == 0 && *s == '*')
			return (1);
		s++;
	}
	return (0);
}
