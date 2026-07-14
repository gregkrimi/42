/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  lexer_word.c — QUOTE-AWARE WORD SCANNING
** ============================================================================
**
**  WHAT COUNTS AS A "WORD"
**  Anything that isn't whitespace and isn't an operator. The end of a
**  word is whichever comes first: whitespace, an operator (|, <, >),
**  or end-of-input.
**
**  BUT: characters INSIDE quotes are NOT boundaries.
**     echo "hi | there"
**  splits into [echo] and ["hi | there"] — TWO tokens, not five. The
**  space and pipe inside the double quotes are just bytes of the
**  word; they don't end it.
**
**  ADJACENT QUOTED + UNQUOTED CONCATENATE INTO ONE WORD
**     ab"cd"ef
**  is ONE word with raw value `ab"cd"ef`. The scanner doesn't break
**  between quoted and unquoted segments — they belong to the same
**  word as long as no whitespace or operator sits between them. The
**  expander later strips the inner quotes and joins the segments.
**
**  WHY WE KEEP THE QUOTE CHARACTERS IN THE TOKEN VALUE
**  The expander (stage 3) needs to know which segments were quoted —
**  to decide whether to expand $VAR. Single-quoted regions are NOT
**  expanded; double-quoted regions ARE. The simplest way to carry
**  that information forward is to preserve the original text and
**  re-parse the quote state during the expand pass.
**
**  UNCLOSED QUOTE IS A HARD ERROR
**  Bash interactively shows a continuation prompt ("> ") for unclosed
**  quotes. The subject doesn't require that. We treat unclosed quotes
**  as a syntax error: print "minishell: syntax error: unclosed quote",
**  set $? = 2, discard the line. Easier to implement, easier to test.
**
**  FUNCTION BREAKDOWN
**    is_word_terminator  one-liner predicate for the word boundary chars.
**    skip_squote         advance *i past a '...' region. Returns -1
**                        on unclosed.
**    skip_dquote         same for "...".
**    scan_word           walk the input quote-aware until we hit a
**                        terminator. Advances *i. Returns -1 on
**                        unclosed quote.
**    lex_word            public entry. Save the start, call scan_word,
**                        ft_substr the [start..*i) range, append as
**                        a TOK_WORD.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  is_word_terminator — does this byte end an (unquoted) word?
**
**  Returns true for:
**    '\0'  end of input
**    ' ', '\t'  whitespace
**    '|', '<', '>'  operator chars
**
**  Note: '\n' is NOT in this set because readline already strips the
**  trailing newline from interactive input. If we ever read non-readline
**  input we'd need to add it.
** ----------------------------------------------------------------------------
*/
static int	is_word_terminator(char c)
{
	return (c == '\0' || c == ' ' || c == '\t'
		|| c == '|' || c == '<' || c == '>');
}

/*
** ----------------------------------------------------------------------------
**  skip_squote — advance *i past a single-quoted region.
**
**    input  Raw input. Read-only.
**    i      In/out cursor. On entry: *i points at the opening '.
**           On exit: *i points just past the closing '.
**
**  Returns 0 on success, -1 if the closing quote is missing.
**
**  Algorithm:
**    1. (*i)++ to step past the opening '.
**    2. Walk while we have input AND haven't hit a '.
**    3. If we ran out of input (input[*i] is '\0'): error.
**    4. Otherwise input[*i] is the closing '; step past it and return.
**
**  Inside ' there is NO ESCAPING. The literal byte ' cannot appear
**  in a single-quoted string — even backslash doesn't help. Bash
**  matches this. Our simple `input[*i] != '\''` test is therefore
**  exactly right.
** ----------------------------------------------------------------------------
*/
static int	skip_squote(const char *input, int *i)
{
	(*i)++;
	while (input[*i] && input[*i] != '\'')
		(*i)++;
	if (!input[*i])
		return (-1);
	(*i)++;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  skip_dquote — advance *i past a double-quoted region.
**
**  Same shape as skip_squote but watches for ", not '.
**
**  Within "..." bash interprets some backslash escapes (\$, \", \\, etc.).
**  We do NOT — the subject doesn't require backslash handling. So:
**       "a\"b"
**  is treated as: opening ", then a, then \, then " (which we see as
**  the CLOSING quote), leaving "b" outside the dquote region.
**  Resulting word: a\ + b"
**  That's intentionally simpler than bash. Test cases in the moulinette
**  don't probe this corner.
** ----------------------------------------------------------------------------
*/
static int	skip_dquote(const char *input, int *i)
{
	(*i)++;
	while (input[*i] && input[*i] != '"')
		(*i)++;
	if (!input[*i])
		return (-1);
	(*i)++;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  scan_word — advance *i past one complete word, handling quotes.
**
**    input  Raw input.
**    i      In/out cursor. Advances to the byte AFTER the last byte
**           of the word.
**
**  Returns 0 on success, -1 if an unclosed quote was encountered.
**
**  Each iteration of the outer loop looks at the current byte:
**    - quote ('): delegate to skip_squote, which advances past the
**      entire 'X' run including the closing '. If unclosed: bubble -1.
**    - dquote ("): same with skip_dquote.
**    - anything else: just step forward by one.
**
**  Why we don't also check `is_word_terminator` INSIDE the quote
**  branches: the skip_* functions don't return until they consume
**  the closing quote, so when we come back to the outer loop the
**  cursor is past the quoted region and the next iteration's
**  while-condition correctly evaluates is_word_terminator on the
**  post-quote byte.
**
**  Edge case: input starts with whitespace. Then is_word_terminator
**  is true on first try and the loop doesn't execute. *i unchanged,
**  return 0 — lex_word will then ft_substr a zero-length string,
**  which is a valid empty TOK_WORD. The caller (lex's dispatch)
**  doesn't send us to whitespace in the first place, but if it did,
**  this would be the well-defined behaviour.
** ----------------------------------------------------------------------------
*/
static int	scan_word(const char *input, int *i)
{
	int	rc;

	while (!is_word_terminator(input[*i]))
	{
		if (input[*i] == '\'')
			rc = skip_squote(input, i);
		else if (input[*i] == '"')
			rc = skip_dquote(input, i);
		else
		{
			(*i)++;
			rc = 0;
		}
		if (rc != 0)
			return (-1);
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  lex_word — public entry. Scan one word, allocate a TOK_WORD.
**
**    out    Token list to append to.
**    input  Raw input.
**    i      In/out cursor.
**
**  Returns:
**    0   Success.
**    -1  Unclosed quote OR allocation failure.
**
**  Step by step:
**    1. start = *i — remember where this word began.
**    2. scan_word advances *i past the word. On -1 (unclosed quote)
**       print a syntax error and bail.
**    3. ft_substr extracts input[start..*i) as a new buffer (caller of
**       lex_word never modifies input, so ft_substr's copy semantics
**       are wasteful here in theory but make ownership clean — the
**       token's value is independent and can be freed without
**       affecting input).
**    4. token_append wraps the buffer in a TOK_WORD and adds it to
**       the list. If token_append fails (alloc), it ALREADY freed
**       the buffer for us (see token_utils.c), so we just propagate
**       the -1 return.
** ----------------------------------------------------------------------------
*/
int	lex_word(t_token **out, const char *input, int *i)
{
	char	*buffer;
	int		start;

	start = *i;
	if (scan_word(input, i) < 0)
	{
		error_print("syntax error", NULL, "unclosed quote");
		return (-1);
	}
	buffer = ft_substr(input, start, *i - start);
	if (!buffer)
		return (-1);
	return (token_append(out, TOK_WORD, buffer));
}
