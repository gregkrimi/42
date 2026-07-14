/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_quotes_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_quotes.c — STRIP THE OUTER QUOTE CHARACTERS
** ============================================================================
**
**  Second half of the expander's per-string work. After expand_vars has
**  substituted $-references, the string still contains the literal '
**  and " characters that signalled which regions to expand. By the
**  time the executor receives argv, those signal characters must be
**  gone — bash strips them as the final step of word-expansion.
**
**  EXAMPLES (showing input → output of strip_quotes alone)
**     "hello"        → hello
**     'hi $USER'     → hi $USER         (literal — already past expand_vars)
**     ab"cd"ef       → abcdef
**     "hi"' there'   → hi there
**     ""             → (empty string, but still a non-NULL heap buffer)
**     "ab'cd"        → ab'cd            (' inside "..." is literal)
**     'ab"cd'        → ab"cd            (" inside '...' is literal)
**
**  STATE MACHINE (same shape as expand_vars's quote tracking)
**     state 0  unquoted     a literal ' or " here ENTERS a quote region;
**                           any other char is copied to output.
**     state 1  inside '...' a literal ' here EXITS;
**                           a " here is COPIED (not a state changer);
**                           anything else is copied.
**     state 2  inside "..." a literal " here EXITS;
**                           a ' here is COPIED;
**                           anything else is copied.
**
**  IN ALL CASES: the char that triggers a state transition is NOT
**  copied. That's what "stripping" means here. Every other char IS
**  copied unchanged.
**
**  WHY THE OUTPUT BUFFER IS THE SAME SIZE AS THE INPUT
**  Strip can only shrink a string (we drop chars), never grow it. So
**  allocating ft_strlen(input) + 1 bytes is guaranteed to be enough
**  (the +1 holds the terminating NUL). This avoids any growing /
**  reallocating logic — write-as-you-go with a single buffer.
**
**  WHY ft_calloc, NOT malloc
**  ft_calloc zero-fills the buffer. Since strip writes <= len(input)
**  bytes and we don't write a terminating NUL ourselves, the buffer's
**  pre-zeroed bytes serve as the implicit terminator. Cleaner than
**  tracking how many bytes we wrote and writing *p = '\0' at the end.
**
**  WHY p IS A SEPARATE WRITE CURSOR
**  We have two independent cursors:
**     `input` (read cursor)  — advances every iteration.
**     `p`     (write cursor) — advances ONLY when we copy a char.
**  Without `p`, we'd need to track a write index and write
**  output[index] = c; p++ is slightly cleaner in code.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  strip_quotes — produce a new string with the OUTER quote characters
**                 removed. Single use of the 3-state machine.
**
**    input  Source string. Must be non-NULL. The expander already ran
**           expand_vars on this, so $-references are gone — only quote
**           chars and literals remain.
**
**  Returns the new heap-allocated string (caller frees), or NULL on
**  alloc failure.
**
**  Step by step:
**    1. ft_calloc enough bytes for the WORST case (no quotes stripped,
**       output == input). Strip-only-shrinks means this is always
**       sufficient. NUL-fill provides the trailing terminator.
**    2. p starts at output's beginning — our write cursor.
**    3. state starts at 0 (unquoted).
**    4. For each char of input:
**       - state 0 + '   → transition to state 1, DON'T copy.
**       - state 0 + "   → transition to state 2, DON'T copy.
**       - state 1 + '   → transition to state 0, DON'T copy.
**       - state 2 + "   → transition to state 0, DON'T copy.
**       - anything else → COPY the char, *p++ = *input.
**    5. Advance input.
**    6. Return output.
**
**  WHY THE NESTED if/else IS WRITTEN THIS WAY
**  Four explicit transition tests followed by an else branch. We could
**  factor the state checks into a helper, but the code as-is is short
**  enough to read at a glance, and each branch's intent is immediately
**  clear from the condition.
**
**  EDGE CASES
**    - Empty input: loop never runs. Output is a one-byte NUL — a valid
**      empty string. Caller can free it normally.
**    - Unclosed quote: lexer's scan_word already rejected it as a
**      syntax error, so by the time we reach strip_quotes the quotes
**      are guaranteed balanced. If somehow they weren't, state would
**      end non-zero — output would still be valid (just one less char
**      than expected). No crash.
** ----------------------------------------------------------------------------
*/
char	*strip_quotes(const char *input)
{
	char	*output;
	char	*p;
	int		state;

	output = ft_calloc(ft_strlen(input) + 1, sizeof(char));
	if (!output)
		return (NULL);
	p = output;
	state = 0;
	while (*input)
	{
		if (state == 0 && *input == '\'')
			state = 1;
		else if (state == 0 && *input == '"')
			state = 2;
		else if (state == 1 && *input == '\'')
			state = 0;
		else if (state == 2 && *input == '"')
			state = 0;
		else
			*p++ = *input;
		input++;
	}
	return (output);
}
