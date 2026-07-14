/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_syntax_check_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_syntax_check_bonus.c — VALIDATION WALK
** ============================================================================
**
**  Called from validate_tokens after the first-token check. Walks every
**  token doing:
**
**    1. Adjacency rule:   each pair (current, current->next) is legal.
**    2. Paren depth:      ++ on LPAREN, -- on RPAREN; never negative.
**    3. Last-token rule:  the final token can't be a "needs-follower"
**                         type (LPAREN, redir, or any logical op).
**    4. Paren balance:    depth must be exactly 0 at end-of-stream.
**
**  The pair check, end check, and walk itself are split into three
**  functions so each stays under 25 lines. check_pair is a wide
**  set of "X followed by Y" cases — see its body for the exact rules.
**
**  ALL THREE FUNCTIONS share the public predicates from
**  parser_syntax_bonus.c (is_logical_op, is_redir_type) and the
**  print_syntax_error helper. They are declared in minishell_bonus.h.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  check_pair — verify the adjacency rule for (a, b).
**
**    a  Current token.
**    b  Its successor (guaranteed non-NULL by the caller).
**
**  Returns 0 if the pair is legal, 1 otherwise (after printing the
**  error against b — bash blames the right-hand side of the bad pair).
**
**  Three rules:
**
**    1. A logical op (PIPE/AND/OR) must be followed by a value
**       starter — WORD, LPAREN, or a redir. Catches `|| ||`, `&& )`,
**       `| |`, etc.
**
**    2. A redir must be followed by a WORD (the target). Catches
**       `> |`, `< (`, `>>` with no filename, etc.
**
**    3. LPAREN must not be immediately followed by RPAREN (empty
**       parens) or by a logical op (no `( &&` etc.). Catches `()`,
**       `( |`, `( ||`.
** ----------------------------------------------------------------------------
*/
static int	check_pair(t_token *a, t_token *b)
{
	if (is_logical_op(a->type) && b->type != TOK_WORD
		&& b->type != TOK_LPAREN && !is_redir_type(b->type))
	{
		print_syntax_error(b);
		return (1);
	}
	if (is_redir_type(a->type) && b->type != TOK_WORD)
	{
		print_syntax_error(b);
		return (1);
	}
	if (a->type == TOK_LPAREN
		&& (b->type == TOK_RPAREN || is_logical_op(b->type)))
	{
		print_syntax_error(b);
		return (1);
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  check_end — post-walk: verify paren depth is 0 and the last token
**              isn't a "needs-follower" type.
**
**    last   The final token (caller tracks it inside the walk).
**    depth  Final paren depth (must be 0).
**
**  Returns 0 OK, 1 on error (after printing). Bash reports trailing-op
**  errors with "newline" as the offending token — print_syntax_error(NULL)
**  produces that.
** ----------------------------------------------------------------------------
*/
static int	check_end(t_token *last, int depth)
{
	if (depth != 0)
	{
		print_syntax_error(NULL);
		return (1);
	}
	if (is_logical_op(last->type) || last->type == TOK_LPAREN
		|| is_redir_type(last->type))
	{
		print_syntax_error(NULL);
		return (1);
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  check_walk — public entry called by validate_tokens.
**
**    t  Head of token list (guaranteed non-NULL).
**
**  Returns 0 if the whole stream validates, 1 on any error.
**
**  Loop body per token:
**    1. If there's a successor, run check_pair on (current, next).
**    2. Update paren depth (+1 on LPAREN, -1 on RPAREN).
**    3. If depth went negative (i.e. saw `)` without prior `(`),
**       report and bail.
**    4. Remember `last` and advance.
**
**  After the loop: call check_end to verify depth balance and the
**  trailing-token constraint.
** ----------------------------------------------------------------------------
*/
int	check_walk(t_token *t)
{
	t_token	*last;
	int		depth;

	last = t;
	depth = 0;
	while (t)
	{
		if (t->next && check_pair(t, t->next) != 0)
			return (1);
		if (t->type == TOK_LPAREN)
			depth++;
		else if (t->type == TOK_RPAREN)
			depth--;
		if (depth < 0)
		{
			print_syntax_error(t);
			return (1);
		}
		last = t;
		t = t->next;
	}
	return (check_end(last, depth));
}
