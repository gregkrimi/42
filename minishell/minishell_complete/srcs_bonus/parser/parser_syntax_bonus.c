/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_syntax_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_syntax_bonus.c — ERROR-PRINT MACHINERY + VALIDATION ENTRY POINT
** ============================================================================
**
**  Split into two files for norm's 5-functions-per-file ceiling:
**
**     parser_syntax_bonus.c        ← this file: predicates + entry
**     parser_syntax_check_bonus.c  ← actual validation walk + helpers
**
**  This file exports three small predicates and the printer the walk
**  needs, so both files share the same definitions without duplication.
**
**  THE PREDICATES
**     is_redir_type   any of the 4 redir types (REDIR_IN/OUT/APPEND/HEREDOC)
**     is_logical_op   any of the 3 "operator-between-commands" types
**                     (PIPE, AND, OR). All three demand a value-starter
**                     (WORD/LPAREN/redir) on their right side.
**
**  WHY token_symbol IS STATIC
**  Only print_syntax_error needs it. Keeping it private to this file
**  avoids cluttering the header.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  token_symbol — map a t_tok_type to its printable representation.
**  Used only by print_syntax_error.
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
	if (type == TOK_AND)
		return ("&&");
	if (type == TOK_OR)
		return ("||");
	if (type == TOK_LPAREN)
		return ("(");
	if (type == TOK_RPAREN)
		return (")");
	return ("?");
}

/*
** ----------------------------------------------------------------------------
**  print_syntax_error — emit
**      minishell: syntax error near unexpected token `X'
**  to stderr. Used by validate_tokens / check_walk / check_pair.
**
**    tok  Offending token. NULL means EOF; we render that as "newline"
**         per bash convention.
** ----------------------------------------------------------------------------
*/
void	print_syntax_error(t_token *tok)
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
	ft_putstr_fd("'\n", STDERR_FILENO);
}

/*
** ----------------------------------------------------------------------------
**  is_redir_type — true for any of the four file-or-heredoc redirs.
**  Public so parser_syntax_check_bonus.c (in check_pair) and
**  parser_utils_bonus.c can reuse it.
** ----------------------------------------------------------------------------
*/
int	is_redir_type(t_tok_type t)
{
	return (t == TOK_REDIR_IN || t == TOK_REDIR_OUT
		|| t == TOK_HEREDOC || t == TOK_REDIR_APPEND);
}

/*
** ----------------------------------------------------------------------------
**  is_logical_op — true for PIPE, AND, OR.
**  Public so parser_syntax_check_bonus.c can call from check_pair.
** ----------------------------------------------------------------------------
*/
int	is_logical_op(t_tok_type t)
{
	return (t == TOK_PIPE || t == TOK_AND || t == TOK_OR);
}

/*
** ----------------------------------------------------------------------------
**  validate_tokens — public entry. Two short checks, then delegate the
**                    main walk.
**
**    tokens  Lexer output. May be NULL (empty input → trivially valid).
**
**  Returns 0 on success, 1 on any syntax error (after printing the
**  bash-style diagnostic).
**
**  Step by step:
**    1. Empty token stream is valid; return 0.
**    2. First token may not be one of {PIPE, AND, OR, RPAREN} — those
**       can't start a command. If so, report and bail.
**    3. Delegate the rest (adjacency, paren balance, last-token check)
**       to check_walk in parser_syntax_check_bonus.c.
** ----------------------------------------------------------------------------
*/
int	validate_tokens(t_token *tokens)
{
	if (!tokens)
		return (0);
	if (is_logical_op(tokens->type) || tokens->type == TOK_RPAREN)
	{
		print_syntax_error(tokens);
		return (1);
	}
	return (check_walk(tokens));
}
