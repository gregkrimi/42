/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_command.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_command.c — BUILD ONE t_cmd FROM A TOKEN RANGE
** ============================================================================
**
**  parse() in parser.c calls parse_one_command in a loop, once per
**  pipeline segment. This file does the actual segment-to-t_cmd work.
**
**  VALIDATION GUARANTEES (so we don't have to re-check)
**  Because validate_tokens already ran:
**    - The first token of every segment is NOT TOK_PIPE.
**    - Every REDIR/HEREDOC token has a WORD immediately after it.
**    - There's at least one WORD or redir-pair per segment.
**  These let parse_one_command's helpers dereference next->value
**  without defensive NULL checks.
**
**  TWO PASSES PER SEGMENT
**    Pass 1 — count_words_until_pipe:
**      Count just the WORD tokens that are NOT redir targets. This is
**      the size argv needs. Redir-target WORDs are excluded because
**      they go into t_redir nodes, not argv.
**    Pass 2 — fill_command:
**      Walk again, this time populating argv[] (for WORDs not following
**      a redir) and attach_redir-ing the (redir, target) pairs.
**
**  WHY TWO PASSES INSTEAD OF DYNAMIC GROWTH
**  realloc isn't on the subject's allowed function list. Counting
**  first means we can ft_calloc argv to the exact size and never
**  resize. The duplicate walk is cheap — a few dozen tokens at most.
**
**  THE "SKIP REDIR TARGETS" TRICK IN count_words_until_pipe
**  When we see a non-WORD non-PIPE token (it must be a redir, per
**  validation), we advance an EXTRA step: `t = t->next` once to step
**  past the redir, then the loop's normal `t = t->next` steps past
**  the target WORD too. Net effect: the redir's target WORD is NOT
**  counted as an argv word. Read the code carefully — this is the
**  trickiest line in the file.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  count_words_until_pipe — first pass: count argv-eligible WORDs.
**
**    t  Token cursor (NOT a pointer-to-pointer — this function only
**       reads). Caller passes their cursor directly.
**
**  Returns the count of WORDs in this segment that AREN'T redir
**  targets, i.e. the size argv needs (excluding the NULL terminator).
**
**  Walk:
**    Stop when t is NULL or t is PIPE.
**    For each token:
**      - If WORD: count it (++count, then fall through to the normal
**        advance).
**      - Else (must be redir; validation guarantees): advance once
**        EXTRA past the redir target. Then the loop's tail advance
**        steps off the target. Net result: redir + target consumed
**        as a unit, contributing 0 to count.
**    Tail advance (t = t->next) runs every iteration.
**
**  Edge case: a malformed `t = t->next` chain isn't possible because
**  validation ensures redirs are followed by a WORD (a real token).
**  We don't need to check t->next inside the `else if (t->next)` —
**  it's defensive coding, but harmless.
** ----------------------------------------------------------------------------
*/
static int	count_words_until_pipe(t_token *t)
{
	int	count;

	count = 0;
	while (t && t->type != TOK_PIPE)
	{
		if (t->type == TOK_WORD)
			count++;
		else if (t->next)
			t = t->next;
		t = t->next;
	}
	return (count);
}

/*
** ----------------------------------------------------------------------------
**  parse_word_token — append one WORD to argv at index *argv_idx, then
**                     bump the index.
**
**    cmd       The cmd whose argv we're filling.
**    tok       The TOK_WORD token (its value is the string to copy).
**    argv_idx  In/out cursor into cmd->argv[].
**
**  Returns 0 on success, -1 on alloc failure.
**
**  We ft_strdup the token's value into argv. Each argv slot owns its
**  string independently; the original token's value will be freed
**  when the lexer's token list is destroyed by the caller, so we
**  cannot just borrow the pointer.
** ----------------------------------------------------------------------------
*/
static int	parse_word_token(t_cmd *cmd, t_token *tok, int *argv_idx)
{
	cmd->argv[*argv_idx] = ft_strdup(tok->value);
	if (!cmd->argv[*argv_idx])
		return (-1);
	(*argv_idx)++;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  parse_redir_token — create and attach a t_redir for one redir+target
**                      token pair.
**
**    cmd  The cmd to attach the redir onto.
**    tok  The redir token (REDIR_IN / OUT / APPEND / HEREDOC). The
**         next token (tok->next, guaranteed by validation to be a
**         WORD) is the target string.
**
**  Returns 0 on success, -1 on alloc failure. Delegates the actual
**  allocation and chain-append to attach_redir in parser_utils.c.
** ----------------------------------------------------------------------------
*/
static int	parse_redir_token(t_cmd *cmd, t_token *tok)
{
	return (attach_redir(cmd, tok->type, tok->next->value));
}

/*
** ----------------------------------------------------------------------------
**  fill_command — second pass: walk tokens, populate argv + attach redirs.
**
**    cmd     Target cmd (argv pre-allocated to the right size).
**    cursor  In/out cursor. Advances past every token we consume.
**
**  Returns 0 on success, -1 on alloc failure.
**
**  Loop:
**    Stop when cursor reaches NULL or a PIPE.
**    For each token:
**      - WORD: parse_word_token copies it into argv[i] and bumps i.
**        Then the bottom of the loop advances cursor by one.
**      - Otherwise (redir): parse_redir_token attaches the redir
**        (with the NEXT token's value as the target). We then
**        manually advance cursor PAST the target WORD, and the
**        bottom of the loop advances once more — total skip of 2
**        tokens for the redir+target pair.
**
**  Why we don't use parse_word_token's `i` to validate argv bounds:
**  count_words_until_pipe sized argv exactly. We trust the counter.
**  An off-by-one here would be a bug in the counter or in fill_command,
**  not user input. The asymmetry is intentional and matches the
**  "validate then act" philosophy.
** ----------------------------------------------------------------------------
*/
static int	fill_command(t_cmd *cmd, t_token **cursor)
{
	int	i;

	i = 0;
	while (*cursor && (*cursor)->type != TOK_PIPE)
	{
		if ((*cursor)->type == TOK_WORD)
		{
			if (parse_word_token(cmd, *cursor, &i) < 0)
				return (-1);
		}
		else
		{
			if (parse_redir_token(cmd, *cursor) < 0)
				return (-1);
			*cursor = (*cursor)->next;
		}
		*cursor = (*cursor)->next;
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  parse_one_command — assemble one t_cmd from a contiguous token range.
**
**    cursor  In/out cursor into the token list. Caller's cursor is
**            updated past everything we consume (so the next call
**            to parse_one_command picks up where we left off).
**    out     Output: the new t_cmd. Set on success.
**
**  Returns 0 on success, -1 on alloc failure (in which case any
**  partial cmd is freed before returning).
**
**  Step by step:
**    1. count_words_until_pipe sizes argv. Pure read — doesn't move
**       the caller's cursor.
**    2. cmd_new(n) allocates the t_cmd and an argv array of size
**       n+1 (extra for the NULL terminator). Fails NULL if no memory.
**    3. fill_command actually walks and populates. On failure
**       we cmd_free_list the partial cmd (frees its argv strings,
**       any redirs already attached, the t_cmd itself) and return.
**    4. *out = cmd, return 0.
**
**  After this returns, *cursor points at either TOK_PIPE (if there's
**  a next segment) or NULL (end of input). The caller's loop checks
**  for PIPE and skips it before re-calling us.
** ----------------------------------------------------------------------------
*/
int	parse_one_command(t_token **cursor, t_cmd **out)
{
	t_cmd	*cmd;
	int		n;

	n = count_words_until_pipe(*cursor);
	cmd = cmd_new(n);
	if (!cmd)
		return (-1);
	if (fill_command(cmd, cursor) < 0)
	{
		cmd_free_list(cmd);
		return (-1);
	}
	*out = cmd;
	return (0);
}
