/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_bonus.c — TOKENS → t_node TREE
** ============================================================================
**
**  Top-level entry: parse() validates, then hands off to parse_expression
**  (in parser_tree_bonus.c) which builds the AST by recursive descent.
**
**  Returns:
**     0   success; *out is the root t_node (NULL only on empty input).
**     1   syntax error (already printed); *out is NULL. Caller maps to
**         $? = 2.
**    -1   allocation failure; *out is NULL.
**
**  The mandatory parser produced a flat t_cmd list. The bonus parser
**  wraps that pipeline as a LEAF of a tree whose inner nodes are
**  logical operators (AND/OR). The pipeline-level routine
**  (parse_pipeline below) is exactly the mandatory "consume tokens
**  until a separator" logic — only the set of separators expanded to
**  include `&&`, `||`, and `)`.
**
**  WHY validate_tokens RUNS FIRST
**  The parser proper assumes well-formed input. validate_tokens_bonus
**  catches every malformed sequence (orphan operators, unbalanced
**  parens, missing redir targets, etc.) before parsing begins.
**
**  LEFTOVER TOKENS = SYNTAX ERROR
**  After parse_expression returns successfully, there should be NO
**  tokens left. Anything remaining (typically an unmatched `)` that
**  validation missed, or a leftover token after a malformed input)
**  triggers a generic "unexpected token" error.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  parse — public entry. tokens → t_node tree.
**
**    tokens  Lexer output. Read-only logically; this function walks but
**            does NOT free it (caller does, via token_free_list).
**    out     Result tree. NULL on error or empty input.
**
**  Step by step:
**    1. *out = NULL — clean slate.
**    2. validate_tokens pre-pass. Non-zero return = error already
**       printed; just return 1.
**    3. Empty input → return 0 (caller treats as no-op).
**    4. parse_expression builds the tree. Non-zero = error; free any
**       partial tree before returning.
**    5. Leftover tokens after a successful parse = unexpected token.
**       Free the tree, report, return 1.
** ----------------------------------------------------------------------------
*/
int	parse(t_token *tokens, t_node **out)
{
	*out = NULL;
	if (validate_tokens(tokens) != 0)
		return (1);
	if (!tokens)
		return (0);
	if (parse_expression(&tokens, out) != 0)
	{
		node_free(*out);
		*out = NULL;
		return (1);
	}
	if (tokens != NULL)
	{
		error_print("syntax error", NULL, "unexpected token");
		node_free(*out);
		*out = NULL;
		return (1);
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  parse_stage — build ONE pipeline stage (a command OR a subshell group).
**
**    cursor  In/out token cursor.
**    out     Output: the new stage as a t_cmd. A plain command fills argv;
**            a `( ... )` group leaves argv empty and sets `subshell`.
**
**  Returns 0 on success, -1 on syntax/alloc failure.
**
**  This is the bash-faithful piece that lets a subshell sit inside a
**  pipeline: when the stage starts with `(`, we delegate to
**  parse_subshell_stage (parser_tree_bonus.c), which parses the inner
**  expression and any trailing redirs. Otherwise it's an ordinary
**  command, parsed by parse_one_command exactly as in the mandatory part.
** ----------------------------------------------------------------------------
*/
static int	parse_stage(t_token **cursor, t_cmd **out)
{
	if (*cursor && (*cursor)->type == TOK_LPAREN)
		return (parse_subshell_stage(cursor, out));
	return (parse_one_command(cursor, out));
}

/*
** ----------------------------------------------------------------------------
**  parse_pipeline — build one t_cmd list (pipe-joined stages).
**
**    cursor  In/out token cursor. Advances past every consumed token.
**    out     Output head of the new pipeline. NULL only on empty
**            pipeline (e.g. immediately after `(` with no contents — a
**            syntax error from a higher level, but parse_pipeline
**            itself just returns the empty list).
**
**  Returns 0 on success, -1 on allocation failure.
**
**  TERMINATORS — when does the pipeline end?
**    - End-of-tokens (NULL).
**    - TOK_AND / TOK_OR — handed back to parse_expression.
**    - TOK_RPAREN — handed back to parse_subshell_stage (closing a group).
**    A TOK_PIPE between stages is consumed and another iteration runs.
**    Anything else (TOK_WORD, TOK_REDIR_*, TOK_LPAREN) starts the next
**    stage and is consumed by parse_stage.
**
**  This is the pipeline level of the grammar — called by
**  parse_pipeline_leaf (parser_tree_bonus.c) for every leaf of the tree.
** ----------------------------------------------------------------------------
*/
int	parse_pipeline(t_token **cursor, t_cmd **out)
{
	t_cmd	*list;
	t_cmd	*cmd;

	*out = NULL;
	list = NULL;
	while (*cursor && (*cursor)->type != TOK_AND
		&& (*cursor)->type != TOK_OR
		&& (*cursor)->type != TOK_RPAREN)
	{
		cmd = NULL;
		if (parse_stage(cursor, &cmd) < 0)
		{
			cmd_free_list(list);
			return (-1);
		}
		cmd_append(&list, cmd);
		if (*cursor && (*cursor)->type == TOK_PIPE)
			*cursor = (*cursor)->next;
		else
			break ;
	}
	*out = list;
	return (0);
}
