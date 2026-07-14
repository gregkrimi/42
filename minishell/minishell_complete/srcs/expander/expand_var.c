/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_var.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  expand_var.c — VARIABLE EXPANSION WITH QUOTE-AWARE STATE MACHINE
** ============================================================================
**
**  expand_vars walks an input string and produces a new string where
**  every $VAR reference has been replaced by its env value (or by $?'s
**  numeric value), EXCEPT inside single-quoted regions.
**
**  THE QUOTE STATE MACHINE
**  We track three states as we walk:
**     state 0  unquoted   → $ expands; quotes are state-changers.
**     state 1  in '...'   → $ is a literal '$'; everything literal
**                            until the closing '.
**     state 2  in "..."   → $ expands; closing " ends the state.
**
**  Transitions are produced by update_state() in this file. The big
**  branch in expand_vars uses the state to decide whether to expand
**  $ or treat it as a literal character.
**
**  WHAT QUALIFIES AS A "DOLLAR EXPANSION START"
**  After $, the next character must be one of:
**     - a letter [A-Za-z]
**     - an underscore _
**     - a question mark ?       (for $?)
**  Anything else (digit, $$, $ at end, $ before quote, etc.) we treat
**  as a LITERAL $ — copied verbatim. Bash actually has $0..$9 for
**  positional args but minishell doesn't have positional args.
**
**  THE BUILD-STRING-BY-APPEND STRATEGY
**  We build `output` incrementally via ft_strjoin_free:
**     output = ft_strjoin_free(output, addition);
**  ft_strjoin_free's contract: returns a new string = old + addition,
**  AND frees old. So each call replaces output with a longer string
**  and we don't need to track the old pointer. The cost is O(N²) for
**  N characters of output (because each join reallocs and copies);
**  for shell-line-sized inputs this is fine.
**
**  WE START WITH ft_strdup("") NOT NULL
**  ft_strjoin_free doesn't handle NULL gracefully. We seed `output`
**  with an empty heap string so every join has a valid first argument.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  is_dollar_start — true if c is a valid first char after a literal `$`
**                    to begin a variable reference.
**
**  Bash spec: variable names match [A-Za-z_][A-Za-z_0-9]*. The FIRST
**  character is restricted to letters and underscore. Digits are valid
**  in continuations but not as starters.
**
**  We also include '?' here because $? is the special "last exit
**  status" reference. Although ? isn't a valid identifier start in
**  the general sense, treating it the same way at this point lets
**  the main loop trigger expand_dollar uniformly.
** ----------------------------------------------------------------------------
*/
static int	is_dollar_start(char c)
{
	return (c == '_' || c == '?'
		|| (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

/*
** ----------------------------------------------------------------------------
**  update_state — transition the quote state based on the next char.
**
**    state  Current state (0, 1, or 2).
**    c      Next char of input.
**
**  Returns the new state.
**
**  Truth table:
**     state 0, c == '   →  state 1     (entering single quotes)
**     state 0, c == "   →  state 2     (entering double quotes)
**     state 1, c == '   →  state 0     (leaving single quotes)
**     state 2, c == "   →  state 0     (leaving double quotes)
**     anything else     →  state unchanged
**
**  Crucially:
**     state 1, c == "   →  STILL state 1  (double quote inside single
**                                          is literal)
**     state 2, c == '   →  STILL state 2  (single quote inside double
**                                          is literal)
** ----------------------------------------------------------------------------
*/
static int	update_state(int state, char c)
{
	if (state == 0 && c == '\'')
		return (1);
	if (state == 0 && c == '"')
		return (2);
	if (state == 1 && c == '\'')
		return (0);
	if (state == 2 && c == '"')
		return (0);
	return (state);
}

/*
** ----------------------------------------------------------------------------
**  append_char — append one character to `output` using ft_strjoin_free.
**
**  We can't use direct buffer writes here because we don't track
**  `output`'s allocated size — ft_strjoin_free reallocates on each
**  call. So we wrap the char in a tiny null-terminated buffer on the
**  stack and join it.
**
**  Cost: O(N) per append where N is current output length. Total
**  expand_vars is O(N²). Bearable for shell-line-sized inputs.
** ----------------------------------------------------------------------------
*/
static char	*append_char(char *output, char c)
{
	char	tmp[2];

	tmp[0] = c;
	tmp[1] = '\0';
	return (ft_strjoin_free(output, tmp));
}

/*
** ----------------------------------------------------------------------------
**  step_literal — one "copy current char to output, update state, advance"
**                 step. Used when the current char is NOT triggering a
**                 $-expansion.
**
**    output  Current accumulator. We append to it and return the new
**            pointer (or NULL on alloc fail).
**    input   Source string.
**    i       In/out cursor; gets +1 on success.
**    state   In/out quote state; updated based on the char.
**
**  Returns the (possibly reallocated) output pointer, or NULL on
**  alloc failure.
**
**  Note: the char being appended INCLUDES quote characters. The
**  quotes are stripped later by strip_quotes — at this stage we
**  preserve them so the state machine continues to work correctly
**  across nested calls.
** ----------------------------------------------------------------------------
*/
static char	*step_literal(char *output, const char *input,
		int *i, int *state)
{
	output = append_char(output, input[*i]);
	if (!output)
		return (NULL);
	*state = update_state(*state, input[*i]);
	(*i)++;
	return (output);
}

/*
** ----------------------------------------------------------------------------
**  expand_vars — public entry. Walk input, produce expanded copy.
**
**    input  Original string (post-parse, with quotes intact).
**    shell  For env_get and last_status access.
**
**  Returns the new string, or NULL on alloc failure.
**
**  Loop logic (per char position i):
**    Check whether the current char triggers $-expansion:
**       (1) it's literally '$', AND
**       (2) we're NOT in single quotes (state != 1), AND
**       (3) the next char would start a variable name (is_dollar_start).
**    If all three:
**       Call expand_dollar (in expand_dollar.c), which RETURNS the
**       substituted value as a fresh owned string and advances *i past
**       the variable name. We then ft_strjoin_free it onto output and
**       free the temporary. We pass `state == 0` as the `mark` flag so
**       expand_dollar marks whitespace for word splitting only when the
**       expansion is unquoted.
**    Otherwise:
**       step_literal copies the current char and advances.
**
**  On any alloc failure (output, val, or a join) we free what we hold
**  and return NULL; the loop guard `output &&` makes a failed join
**  fall straight through to `return (output)` with output == NULL.
**
**  After the loop, output is a heap string ready to be returned to
**  the caller. The CALLER (expand_argv_slot in expander.c) follows
**  up with strip_quotes to remove the now-redundant quote characters.
**
**  Important detail in the trigger condition:
**     state != 1
**  This is the "single quotes suppress $-expansion" rule. We allow
**  $-expansion inside double quotes (state 2) and outside quotes
**  (state 0). Only state 1 (single-quote region) suppresses it.
** ----------------------------------------------------------------------------
*/
char	*expand_vars(const char *input, t_shell *shell)
{
	char	*output;
	char	*val;
	int		state;
	int		i;

	output = ft_strdup("");
	state = 0;
	i = 0;
	while (output && input[i])
	{
		if (input[i] == '$' && state != 1 && is_dollar_start(input[i + 1]))
		{
			val = expand_dollar(input, &i, shell, state == 0);
			if (!val)
				return (free(output), NULL);
			output = ft_strjoin_free(output, val);
			free(val);
		}
		else
			output = step_literal(output, input, &i, &state);
	}
	return (output);
}
