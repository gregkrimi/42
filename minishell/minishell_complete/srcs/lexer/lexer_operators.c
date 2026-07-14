/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_operators.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  lexer_operators.c — RECOGNIZE OPERATOR TOKENS
** ============================================================================
**
**  Five shell operators minishell supports:
**
**       |    pipe                   TOK_PIPE          1 char
**       <    input redirect         TOK_REDIR_IN      1 char
**       >    output redirect (trunc) TOK_REDIR_OUT     1 char
**       <<   heredoc                TOK_HEREDOC       2 chars
**       >>   output append          TOK_REDIR_APPEND  2 chars
**
**  CRITICAL: TWO-CHAR OPERATORS MUST BE TESTED BEFORE THEIR ONE-CHAR
**  COUSINS. If we tested '<' first and matched, then "<<file" would
**  lex as: REDIR_IN, REDIR_IN, WORD("file") — three tokens instead
**  of two. Bash semantics need TOK_HEREDOC + WORD("file").
**
**  SAFE TO READ s[1] EVEN AT END OF STRING
**  C strings are NUL-terminated. If s is "|\0", then s[0] = '|' and
**  s[1] = '\0'. The test `s[1] == '|'` is then simply false. No
**  out-of-bounds risk because '\0' is part of the string.
**
**  THE CALLER PASSES &input[*i] AS THE s ARGUMENT
**  So identify_operator gets a pointer to the CURRENT position in the
**  input, not a copy. We don't modify *s; we just peek at s[0] and s[1].
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  identify_operator — decide which operator starts at s, and how many
**                      input bytes it consumes.
**
**    s    Pointer to the current position in the raw input. s[0] is
**         guaranteed by the caller (lex's dispatch) to be one of
**         '|', '<', or '>'.
**    out  Output: the t_tok_type we identified. Caller appends a token
**         of this type to its list.
**
**  Returns the operator's byte length:
**    1  for '|', '<', '>'
**    2  for '<<', '>>'
**
**  The lex loop will then advance *i by exactly that amount.
**
**  Algorithm (in this order):
**    1. '|'        → TOK_PIPE (1).
**       (No '||' in this version — see bonus part for that.)
**    2. '<' + next is also '<' → TOK_HEREDOC (2).
**    3. '<' alone (next isn't '<') → TOK_REDIR_IN (1).
**    4. '>' + next is also '>' → TOK_REDIR_APPEND (2).
**    5. Default (must be '>'): TOK_REDIR_OUT (1).
**
**  Step 5 is the fallthrough: by elimination, s[0] must be '>' because
**  the caller already filtered to {|, <, >} and the cases above
**  covered all '<' variants and the '|' case. No defensive check
**  needed — if someone calls identify_operator with an invalid byte,
**  the contract was broken at the call site, not here.
** ----------------------------------------------------------------------------
*/
static int	identify_operator(const char *s, t_tok_type *out)
{
	if (s[0] == '|')
	{
		*out = TOK_PIPE;
		return (1);
	}
	if (s[0] == '<' && s[1] == '<')
	{
		*out = TOK_HEREDOC;
		return (2);
	}
	if (s[0] == '<')
	{
		*out = TOK_REDIR_IN;
		return (1);
	}
	if (s[0] == '>' && s[1] == '>')
	{
		*out = TOK_REDIR_APPEND;
		return (2);
	}
	*out = TOK_REDIR_OUT;
	return (1);
}

/*
** ----------------------------------------------------------------------------
**  lex_operator — the public entry called by lex() on operator chars.
**
**    out    Pointer to the token list head (lex passes its own out).
**           We append to it via token_append.
**    input  Raw input string (read-only).
**    i      In/out cursor. We advance it by the operator's byte length.
**
**  Returns:
**    0   Success (token appended, cursor advanced).
**    -1  token_append's allocation failed.
**
**  Step by step:
**    1. identify_operator inspects &input[*i] and writes the type
**       and returns the byte length (1 or 2).
**    2. We advance *i by that length so the lex loop continues past
**       the operator on the next iteration.
**    3. token_append allocates a token with value = NULL (operators
**       don't need a value — the type carries all information) and
**       attaches it at the tail.
** ----------------------------------------------------------------------------
*/
int	lex_operator(t_token **out, const char *input, int *i)
{
	t_tok_type	type;
	int			adv;

	adv = identify_operator(&input[*i], &type);
	*i += adv;
	return (token_append(out, type, NULL));
}
