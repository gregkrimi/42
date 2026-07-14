/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_utils.c — t_cmd / t_redir LIFECYCLE
** ============================================================================
**
**  Five functions:
**    cmd_new           Allocate a t_cmd with a pre-sized argv.
**    cmd_append        Tail-append a cmd to a pipeline list.
**    redir_free_list   Walk a t_redir chain, freeing each (and closing
**                      any open heredoc fds). Static — used only here.
**    cmd_free_list     Free a whole pipeline (argv strings, redirs, cmds).
**    attach_redir      Allocate one t_redir and append to cmd->redirs.
**
**  THE r->fd FIELD AND WHY IT'S -1 BY DEFAULT
**  For heredoc redirs, executor_heredoc.c collects the body into a
**  pipe and stores the read end's fd in r->fd. After apply_redirs
**  dup2's that fd onto STDIN and closes it, it sets r->fd back to -1.
**
**  redir_free_list's "if (r->fd >= 0) close(r->fd)" defends against
**  one specific scenario: a heredoc fd was opened but the pipeline
**  failed BEFORE apply_redirs consumed it (e.g. a sibling pipeline
**  stage failed to fork). The fd is still open and would leak. The
**  guard catches that.
**
**  WHY redir_free_list IS STATIC
**  Nothing outside this file needs to free a standalone t_redir list.
**  All redirs live inside a t_cmd; freeing a cmd implicitly frees its
**  redirs. Keeping the function static avoids polluting the header.
**
**  ATTACH_REDIR APPENDS, NOT PREPENDS
**  Order of redirs in source matters. `> a > b` should make b the
**  effective stdout (last-wins, matches bash). attach_redir's
**  tail-append preserves source order, so apply_redirs can just
**  iterate front-to-back and dup2 in order — the LAST dup2 wins.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  cmd_new — allocate a t_cmd, pre-sizing argv to argv_size + 1.
**
**    argv_size  Number of "real" argv entries we'll put (excluding the
**               NULL terminator). count_words_until_pipe computed this.
**
**  Returns the new cmd, or NULL on alloc failure (in which case any
**  partial state — say, the t_cmd but not yet the argv — is freed).
**
**  Why +1: argv must end with a NULL so execve / builtin loops know
**  where it ends. ft_calloc zero-fills the array, so the trailing
**  slot is already NULL — we don't have to write argv[argv_size] = NULL
**  manually.
**
**  The t_cmd struct itself is zero-filled too: argv pointer, redirs
**  pointer, next pointer all start at NULL. Combined, this means a
**  fresh cmd is a valid "empty cmd" until fill_command populates it.
** ----------------------------------------------------------------------------
*/
t_cmd	*cmd_new(int argv_size)
{
	t_cmd	*cmd;

	cmd = ft_calloc(1, sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->argv = ft_calloc(argv_size + 1, sizeof(char *));
	if (!cmd->argv)
	{
		free(cmd);
		return (NULL);
	}
	return (cmd);
}

/*
** ----------------------------------------------------------------------------
**  cmd_append — append cmd to the tail of *head.
**
**    head  Pointer to head pointer. May start NULL (empty list).
**    new   The cmd to append. ft_calloc'd new->next is already NULL,
**          so we don't have to write it.
**
**  Mirrors token_append in shape: empty-list case sets the head;
**  non-empty walks to the tail.
**
**  O(N) per call → O(N²) for a pipeline of N stages. Pipelines in
**  practice have 2-4 stages so the cost is negligible.
** ----------------------------------------------------------------------------
*/
void	cmd_append(t_cmd **head, t_cmd *new)
{
	t_cmd	*cur;

	if (!*head)
	{
		*head = new;
		return ;
	}
	cur = *head;
	while (cur->next)
		cur = cur->next;
	cur->next = new;
}

/*
** ----------------------------------------------------------------------------
**  redir_free_list — free a chain of t_redirs.
**
**    r  Head of the chain. May be NULL.
**
**  Per node:
**    1. Save next (so we don't lose it after freeing r).
**    2. Close r->fd if it's a valid fd (heredoc fd that was opened
**       but never consumed by apply_redirs).
**    3. Free the target string.
**    4. Free the node itself.
**    5. Move to next.
** ----------------------------------------------------------------------------
*/
static void	redir_free_list(t_redir *r)
{
	t_redir	*next;

	while (r)
	{
		next = r->next;
		if (r->fd >= 0)
			close(r->fd);
		free(r->target);
		free(r);
		r = next;
	}
}

/*
** ----------------------------------------------------------------------------
**  cmd_free_list — free a whole pipeline (every cmd, every argv string,
**                  every redir).
**
**    head  Head of the cmd list. May be NULL.
**
**  Per cmd:
**    1. Save next.
**    2. ft_free_split frees every argv string and the argv array.
**    3. redir_free_list cleans the redir chain (incl. heredoc fds).
**    4. node_free recurses into the subshell subtree, if this stage is a
**       parenthesised group ( ... ); NULL-safe for plain commands.
**    5. Free the cmd struct.
**    6. Move to next.
**
**  node_free and cmd_free_list are mutually recursive (a subshell holds a
**  tree whose leaves hold pipelines), but the recursion is bounded by the
**  finite, acyclic parse tree — it always terminates.
** ----------------------------------------------------------------------------
*/
void	cmd_free_list(t_cmd *head)
{
	t_cmd	*next;

	while (head)
	{
		next = head->next;
		ft_free_split(head->argv);
		redir_free_list(head->redirs);
		node_free(head->subshell);
		free(head);
		head = next;
	}
}

/*
** ----------------------------------------------------------------------------
**  attach_redir — allocate a t_redir and append it to cmd->redirs.
**
**    cmd     The cmd to attach onto.
**    type    REDIR_IN / REDIR_OUT / REDIR_APPEND / HEREDOC. Reuses
**            the lexer's t_tok_type — we don't translate enums.
**    target  Filename (for file redirs) or delimiter (for heredoc).
**            We ft_strdup it; caller still owns the original.
**
**  Returns 0 on success, -1 on alloc failure (in which case nothing
**  has been attached and any partial state is freed).
**
**  r->fd is set to -1 to mark "no fd associated yet". For heredocs
**  this gets overwritten later by preprocess_heredocs.
**
**  Append-to-tail logic mirrors cmd_append: empty list → become the
**  head; non-empty → walk to tail. The order MATTERS for redir
**  semantics (last-wins for output redirs).
** ----------------------------------------------------------------------------
*/
int	attach_redir(t_cmd *cmd, t_tok_type type, const char *target)
{
	t_redir	*r;
	t_redir	*cur;

	r = ft_calloc(1, sizeof(t_redir));
	if (!r)
		return (-1);
	r->type = type;
	r->fd = -1;
	r->target = ft_strdup(target);
	if (!r->target)
	{
		free(r);
		return (-1);
	}
	if (!cmd->redirs)
	{
		cmd->redirs = r;
		return (0);
	}
	cur = cmd->redirs;
	while (cur->next)
		cur = cur->next;
	cur->next = r;
	return (0);
}
