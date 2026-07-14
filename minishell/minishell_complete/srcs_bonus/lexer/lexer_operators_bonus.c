/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_operators_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  lexer_operators_bonus.c — RECOGNIZE 9 OPERATOR TOKENS
** ============================================================================
**
**  Mandatory recognized 5 operators: | < > << >>
**  Bonus adds 4 more:                && || ( )
**
**  Total 9 operators, in three "shapes":
**     single-char:  |  <  >  (  )
**     two-char:     <<  >>  &&  ||
**     INVALID:      a lone `&` (no `&&` follow-up) — syntax error.
**
**  TWO-CHAR DETECTION BEFORE ONE-CHAR
**  Critical: test `||` before `|`, `&&` before any `&` interpretation,
**  etc. Otherwise `||` would mis-lex as two TOK_PIPE tokens.
**
**  WHY identify_operator IS BUILT FROM TWO SMALLER HELPERS
**  Norm limits us to 25 lines per function and 5 functions per file.
**  Putting all 9 cases into one function pushes past 25 lines once
**  braces and norm formatting are accounted for. Splitting into
**  match_two_char + match_one_char keeps each under the limit.
**
**  set_op IS A TINY ASSIGN+RETURN HELPER
**  Lets each "match X" line stay a single statement:
**       if (match) return (set_op(out, TYPE, len));
**  rather than three lines per branch (assign, return, blank). Reads
**  like a lookup table.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  set_op — write *out and return the operator's byte length.
**
**  Used by the match helpers below as a one-line "this is the operator,
**  here's its length" shortcut.
** ----------------------------------------------------------------------------
*/
static int	set_op(t_tok_type *out, t_tok_type val, int len)
{
	*out = val;
	return (len);
}

/*
** ----------------------------------------------------------------------------
**  match_two_char — test for the four two-character operators.
**
**    s    Pointer to the current position. We peek at s[0] and s[1].
**    out  Output: token type, written only on match.
**
**  Returns 2 on match (operator's byte length), 0 on no match.
**
**  Reading s[1] when s[0] is non-null is safe because C strings are
**  NUL-terminated. If s is "|\0", then s[1] is '\0', and the tests
**  involving s[1] correctly return false.
** ----------------------------------------------------------------------------
*/
static int	match_two_char(const char *s, t_tok_type *out)
{
	if (s[0] == '|' && s[1] == '|')
		return (set_op(out, TOK_OR, 2));
	if (s[0] == '&' && s[1] == '&')
		return (set_op(out, TOK_AND, 2));
	if (s[0] == '<' && s[1] == '<')
		return (set_op(out, TOK_HEREDOC, 2));
	if (s[0] == '>' && s[1] == '>')
		return (set_op(out, TOK_REDIR_APPEND, 2));
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  match_one_char — test for the five one-character operators.
**
**    c    The first byte at the cursor (caller passes s[0]).
**    out  Output: token type, written only on match.
**
**  Returns 1 on match, -1 if c is not a recognized one-char operator.
**  -1 is the signal for "lone `&` with no second `&` after it" — the
**  one-char fall-through that's actually an error. The lex_operator
**  caller turns -1 into a syntax-error report.
** ----------------------------------------------------------------------------
*/
static int	match_one_char(char c, t_tok_type *out)
{
	if (c == '|')
		return (set_op(out, TOK_PIPE, 1));
	if (c == '<')
		return (set_op(out, TOK_REDIR_IN, 1));
	if (c == '>')
		return (set_op(out, TOK_REDIR_OUT, 1));
	if (c == '(')
		return (set_op(out, TOK_LPAREN, 1));
	if (c == ')')
		return (set_op(out, TOK_RPAREN, 1));
	return (-1);
}

/*
** ----------------------------------------------------------------------------
**  identify_operator — pick the operator starting at s. Returns its
**                      byte length, or -1 on error (lone `&`).
**
**  Two-char operators tested first; on no two-char match fall through
**  to one-char. The order matters: `||` MUST be detected before `|`,
**  else `||` lexes as two pipes.
** ----------------------------------------------------------------------------
*/
static int	identify_operator(const char *s, t_tok_type *out)
{
	int	len;

	len = match_two_char(s, out);
	if (len > 0)
		return (len);
	return (match_one_char(s[0], out));
}

/*
** ----------------------------------------------------------------------------
**  lex_operator — public entry. Consume one operator from the input,
**                 append a token, advance the cursor.
**
**    out    Token list head (we append).
**    input  Raw input.
**    i      In/out cursor, advanced by 1 or 2 on success.
**
**  Returns 0 on success, -1 on alloc fail OR a lone-`&` syntax error.
** ----------------------------------------------------------------------------
*/
int	lex_operator(t_token **out, const char *input, int *i)
{
	t_tok_type	type;
	int			adv;

	adv = identify_operator(&input[*i], &type);
	if (adv < 0)
	{
		error_print("syntax error", NULL, "unexpected token near `&'");
		return (-1);
	}
	*i += adv;
	return (token_append(out, type, NULL));
}
