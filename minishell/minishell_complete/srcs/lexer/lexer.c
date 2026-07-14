/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  lexer.c — TOP-LEVEL TOKENIZER (PIPELINE STAGE 1 of 4)
** ============================================================================
**
**  Takes a raw user-input line and produces a singly-linked t_token list.
**  This is stage 1 of the pipeline:
**
**     raw line  ─lex→  TOKENS  ─parse→  cmds  ─expand→  cmds  ─exec→  $?
**
**  THE LEXER'S JOB IS SCAN-AND-CLASSIFY ONLY
**  We split the input into atomic chunks the parser can use. We do NOT:
**    - validate token order (parser does that via validate_tokens)
**    - expand variables (expander does that later)
**    - strip quotes (also expander)
**    - interpret escape sequences (we don't support them)
**
**  Reasons for this strict separation:
**    1. Single-responsibility: easier to test and reason about.
**    2. Quote-awareness is needed at TWO points (lex and expand) and
**       each cares about DIFFERENT things. The lexer cares about
**       word boundaries; the expander cares about $ rules. Forcing
**       both into one pass would tangle the logic.
**    3. The 25-line norm rule rewards small focused functions.
**
**  HOW THE MAIN LOOP DISPATCHES
**  For each position i in `input`, we look at input[i] and decide:
**
**     ' ' or '\t'     → just whitespace, advance i.
**     '|', '<', '>'   → start of an operator. Delegate to lex_operator,
**                       which decides single- vs two-char form, appends
**                       the right t_token, and advances *i.
**     anything else   → start of a word. Delegate to lex_word, which
**                       scans quote-aware until the next operator or
**                       whitespace, dup's the substring into a fresh
**                       buffer, and appends a TOK_WORD.
**
**  We use input[i] != '\0' as the loop condition (implicit via just
**  reading input[i] in the boolean). When we hit '\0' we stop. The
**  string is NUL-terminated by readline, so this is always safe.
**
**  ERROR HANDLING
**  Both lex_operator and lex_word return non-zero on failure (alloc
**  fail, unclosed quote, etc.). We propagate up: free the partial
**  token list, return 1. The caller (lex_parse_expand_run in
**  shell_loop.c) maps that to $?=2.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  lex — public entry point. Scan input, build a t_token list.
**
**    input  Raw user input from readline. NUL-terminated. Read-only.
**    out    Output: head of the new t_token list. Set to NULL on
**           empty input or on error. Caller frees with token_free_list.
**
**  Returns:
**    0   Success (out may still be NULL if input was empty/whitespace).
**    1   Lexer error (unclosed quote or alloc fail). Out is NULL;
**        any partial list has been cleaned up.
**
**  Local state:
**    i     Read cursor into input[]. Incremented by inner helpers or
**          by us (for whitespace). Always points at the next unprocessed
**          byte.
**    rc    Return code from inner helpers. Loop exits as soon as rc
**          becomes non-zero.
**
**  Step-by-step:
**    1. *out = NULL — caller expectation is "out is valid even on error".
**    2. i = 0, rc = 0.
**    3. Loop while there's input AND no error yet.
**    4. Dispatch on input[i]:
**         - whitespace: advance i by one.
**         - one of |<>: call lex_operator. It allocates a token,
**           appends to *out, advances *i by 1 or 2 depending on
**           single vs two-char operator.
**         - else: call lex_word. It scans quote-aware until the next
**           operator/space, allocates a TOK_WORD, advances *i.
**    5. On error (rc != 0): free what we built so far, NULL out *out,
**       return 1.
**    6. On success: return 0. *out is a valid (possibly NULL) list.
** ----------------------------------------------------------------------------
*/
int	lex(const char *input, t_token **out)
{
	int	i;
	int	rc;

	*out = NULL;
	i = 0;
	rc = 0;
	while (input[i] && rc == 0)
	{
		if (input[i] == ' ' || input[i] == '\t')
			i++;
		else if (input[i] == '|' || input[i] == '<' || input[i] == '>')
			rc = lex_operator(out, input, &i);
		else
			rc = lex_word(out, input, &i);
	}
	if (rc != 0)
	{
		token_free_list(*out);
		*out = NULL;
		return (1);
	}
	return (0);
}
