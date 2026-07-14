/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_syntax.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_syntax.c — VALIDATE TOKEN SEQUENCE BEFORE PARSING
** ============================================================================
**
**  parser.c and parser_command.c assume well-formed input. They would
**  segfault on missing redir targets, double pipes, or other malformed
**  sequences. validate_tokens runs FIRST and catches every illegal
**  arrangement with a bash-style error message:
**
**     minishell: syntax error near unexpected token `X`
**
**  ERRORS DETECTED
**    1. PIPE at the start of input            e.g. `| ls`
**    2. PIPE at the end of input              e.g. `ls |`
**    3. Two consecutive PIPEs                 e.g. `ls | | wc`
**    4. Redirection with no target            e.g. `ls >`
**    5. Redirection followed by an operator   e.g. `ls > |`
**
**  Returns 0 if the stream is syntactically OK, 1 on error (after
**  printing the message). The caller (parse) maps the 1 to $?=2.
**
**  THE "NULL TOK MEANS EOF" TRICK
**  print_syntax_error accepts a NULL `tok` and uses "newline" as the
**  diagnostic value. That matches bash's behaviour:
**
**      bash$ ls |
**      bash: syntax error near unexpected token `newline'
**
**  Internally we pass `tokens->next` (which may be NULL at end-of-list)
**  and print_syntax_error handles the NULL case.
**
**  COMMA-IN-RETURN PATTERN
**  Look at lines like `return (print_syntax_error(...), 1);`. This is
**  the C comma operator: evaluate the first expression for its side
**  effect, then return the value of the second. norm tolerates this
**  inside a `return ()` expression; it's a compact way to "print THEN
**  return 1" without a temporary variable.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  token_symbol — map a token type to its printable string.
**
**  Used by print_syntax_error to render operator tokens. WORD tokens
**  use their own `value` field instead.
**
**  The "?" fallback shouldn't be reachable in practice — if it ever is,
**  someone added a new t_tok_type without updating this switch.
** ----------------------------------------------------------------------------
*/
static char	*token_symbol(t_tok_type type)
{
	if (type == TOK_PIPE)
		return ("|");
	if (type == TOK_REDIR_IN)
		return ("<");
	if (type == TOK_REDIR_OUT)
		return (">");
	if (type == TOK_HEREDOC)
		return ("<<");
	if (type == TOK_REDIR_APPEND)
		return (">>");
	return ("?");
}

/*
** ----------------------------------------------------------------------------
**  print_syntax_error — emit the bash-style diagnostic to stderr.
**
**    tok  Token to blame. NULL means EOF (we print `newline` as bash
**         does in that case).
**
**  Three cases for the "value" string:
**    NULL token            → "newline" (bash's EOF placeholder).
**    WORD token            → its value verbatim (the offending word).
**    operator token        → its symbolic form via token_symbol().
**
**  We DON'T use ft_printf here for two reasons: ft_putstr_fd is the
**  smallest tool that does exactly what we need, and we want to
**  minimize the chance of a printf format-specifier mishap with
**  user-controlled `value` content (e.g. if value contained "%s").
** ----------------------------------------------------------------------------
*/
static void	print_syntax_error(t_token *tok)
{
	char	*value;

	if (!tok)
		value = "newline";
	else if (tok->type == TOK_WORD)
		value = tok->value;
	else
		value = token_symbol(tok->type);
	ft_putstr_fd("minishell: syntax error near unexpected token `",
		STDERR_FILENO);
	ft_putstr_fd(value, STDERR_FILENO);
	ft_putstr_fd("`\n", STDERR_FILENO);
}

/*
** ----------------------------------------------------------------------------
**  is_redir_type — true if the token type is any of the four redirs.
** ----------------------------------------------------------------------------
*/
static int	is_redir_type(t_tok_type t)
{
	return (t == TOK_REDIR_IN || t == TOK_REDIR_OUT
		|| t == TOK_HEREDOC || t == TOK_REDIR_APPEND);
}

/*
** ----------------------------------------------------------------------------
**  validate_tokens — the public entry. Walk the list, check every rule.
**
**    tokens  Head of lexer's output list. NULL = empty input = OK.
**
**  Returns 0 on success, 1 on syntax error (after printing the message).
**
**  Step by step:
**    1. Empty input → trivially valid, return 0.
**    2. First-token check: if it's PIPE, error. (Other token types
**       are valid starting positions — WORD obviously; redir is too,
**       e.g. `< in cat` is a valid pipeline.)
**    3. Walk every token, checking pair-wise constraints:
**         (a) redir token MUST be followed by a WORD (the target).
**             If next is NULL or non-WORD: error.
**             After confirming the pair is OK, manually advance one
**             extra step past the target so we don't re-check the
**             target as a standalone WORD.
**         (b) PIPE NOT followed by another PIPE and NOT followed by NULL.
**             If either: error. (The first check catches the at-end
**             case; the second catches `| |` collisions.)
**       The bottom of the loop advances tokens normally.
** ----------------------------------------------------------------------------
*/
int	validate_tokens(t_token *tokens)
{
	if (!tokens)
		return (0);
	if (tokens->type == TOK_PIPE)
	{
		print_syntax_error(tokens);
		return (1);
	}
	while (tokens)
	{
		if (is_redir_type(tokens->type))
		{
			if (!tokens->next || tokens->next->type != TOK_WORD)
				return (print_syntax_error(tokens->next), 1);
			tokens = tokens->next;
		}
		else if (tokens->type == TOK_PIPE
			&& (!tokens->next || tokens->next->type == TOK_PIPE))
			return (print_syntax_error(tokens->next), 1);
		tokens = tokens->next;
	}
	return (0);
}
