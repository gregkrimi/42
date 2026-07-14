/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_tree_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_tree_bonus.c — RECURSIVE-DESCENT TREE BUILDER
** ============================================================================
**
**  Grammar (mirroring bash's precedence — `|` binds tighter than the
**  logical operators, and a parenthesised group is a PIPELINE STAGE):
**
**     expression := pipeline (op pipeline)*  op ∈ {&&, ||}, EQUAL precedence
**                                            left-associative
**     pipeline   := stage ('|' stage)*       (parse_pipeline, in parser_bonus)
**     stage      := command | '(' expression ')' [redirs]
**
**  WHY THIS LAYERING (vs. putting `( )` above `|`)
**  Pipes must be able to connect a subshell to a command — `(a && b) | c`,
**  `c | (a && b)`. That only works if the pipeline level sits BELOW the
**  paren level: a `( ... )` group becomes ONE STAGE of a pipeline, stored
**  as a t_cmd whose `subshell` field holds the inner tree. parse_pipeline
**  (parser_bonus.c) builds the stage list; parse_subshell_stage (here)
**  builds a single subshell stage.
**
**  EQUAL PRECEDENCE FOR && AND || IS THE BASH BEHAVIOUR
**  In bash: `a && b || c` parses as `(a && b) || c`, NOT `a && (b || c)`.
**  Both operators have the same precedence and are folded left-to-right.
**  Our parse_expression implements this with a single while-loop that
**  folds the next (op, pipeline) pair into the existing tree.
**
**  LEFT-ASSOCIATIVITY VIA THE FOLD PATTERN
**     left = pipeline_leaf()
**     while next is && or ||:
**         right = pipeline_leaf()
**         left = make_binop(op, left, right)
**  After the loop, `left` is the fully-folded tree. For "a && b && c":
**     iter 1:  left = PL(a)
**              right = PL(b);  left = AND(PL(a), PL(b))
**     iter 2:  right = PL(c);  left = AND( AND(PL(a),PL(b)), PL(c) )
**  Reading the tree left-to-right gives the correct execution order.
**
**  ERROR HANDLING + OWNERSHIP
**  Every function returns 0 on success, -1 on error. On error the
**  function FREES its own partial state and sets *out = NULL where
**  applicable. The caller frees what it owned before calling.
**
**  ABOUT fold_op
**  Norm forbids declaring variables mid-function and limits each
**  function to 25 lines. parse_expression needs to call parse_pipeline_leaf,
**  build a binop, and replace `left` each iteration — too many lines
**  inline. Extracting one fold step into fold_op keeps both functions
**  norm-compliant.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  parse_pipeline_leaf — parse one pipeline and wrap it as a NODE_PIPELINE.
**
**    cursor  In/out token cursor.
**    out     Output: the new leaf node holding the pipeline's t_cmd list.
**
**  Returns 0 on success, -1 on syntax or alloc failure.
**
**  The pipeline itself (stage | stage | ...) is built by parse_pipeline in
**  parser_bonus.c; here we only wrap its t_cmd list in a tree leaf. An
**  empty pipeline (NULL list) can't happen after validation, but we guard
**  it defensively. On node alloc failure we free the orphaned list.
** ----------------------------------------------------------------------------
*/
static int	parse_pipeline_leaf(t_token **cursor, t_node **out)
{
	t_cmd	*pl;

	if (parse_pipeline(cursor, &pl) < 0 || !pl)
		return (-1);
	*out = node_new_pipeline(pl);
	if (!*out)
		return (cmd_free_list(pl), -1);
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  fold_op — consume one (op, pipeline) pair and fold it into *left.
**
**    cursor  In/out. Caller checked (*cursor)->type is TOK_AND or TOK_OR.
**    left    In/out. On success: replaced by AND/OR(left, right_pipeline).
**            On failure: untouched — caller still owns the original.
**
**  Returns 0 on success, -1 on parse or alloc failure.
**
**  Choose the operator, consume the op token, parse the RIGHT pipeline as
**  a leaf, then combine. On a binop alloc failure we free `right` (we own
**  it now); `*left` is left intact for the caller to clean up.
** ----------------------------------------------------------------------------
*/
static int	fold_op(t_token **cursor, t_node **left)
{
	t_node		*right;
	t_node		*combined;
	t_node_type	op;

	if ((*cursor)->type == TOK_AND)
		op = NODE_AND;
	else
		op = NODE_OR;
	*cursor = (*cursor)->next;
	if (parse_pipeline_leaf(cursor, &right) < 0)
		return (-1);
	combined = node_new_binop(op, *left, right);
	if (!combined)
		return (node_free(right), -1);
	*left = combined;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  parse_expression — public. Build a (possibly fold-chained) tree.
**
**    cursor  In/out.
**    out     Output: the root of the parsed (sub)tree.
**
**  Returns 0 on success, -1 on parse or alloc failure (on failure we free
**  any partial tree and leave *out untouched).
**
**  This is the grammar's `expression` rule: a left-most pipeline leaf,
**  then a left-associative fold of every following `&&` / `||` pipeline.
**  Called from parse() at top level and from parse_subshell_stage for the
**  inside of `( ... )`.
** ----------------------------------------------------------------------------
*/
int	parse_expression(t_token **cursor, t_node **out)
{
	t_node	*left;

	if (parse_pipeline_leaf(cursor, &left) < 0)
		return (-1);
	while (*cursor && ((*cursor)->type == TOK_AND
			|| (*cursor)->type == TOK_OR))
	{
		if (fold_op(cursor, &left) < 0)
		{
			node_free(left);
			return (-1);
		}
	}
	*out = left;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  attach_subshell_redirs — consume redirections that follow a `)`.
**
**    cmd     The subshell stage to attach onto.
**    cursor  In/out. Points just past the `)` on entry.
**
**  Returns 0 on success, -1 on alloc failure.
**
**  bash lets a group carry its own redirections: `(echo hi) > out`,
**  `(sort) < in | uniq`. After the closing paren we greedily attach every
**  redir+target pair to the stage's redir list (applied to the forked
**  subshell at run time). validate_tokens guarantees each redir token is
**  followed by a WORD, so (*cursor)->next->value is always safe to read.
** ----------------------------------------------------------------------------
*/
static int	attach_subshell_redirs(t_cmd *cmd, t_token **cursor)
{
	while (*cursor && is_redir_type((*cursor)->type))
	{
		if (attach_redir(cmd, (*cursor)->type, (*cursor)->next->value) < 0)
			return (-1);
		*cursor = (*cursor)->next->next;
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  parse_subshell_stage — build ONE pipeline stage from `( expression )`.
**
**    cursor  In/out. Points AT the '(' on entry.
**    out     Output: a t_cmd whose `subshell` field holds the inner tree
**            (argv stays empty); any trailing redirs are attached to it.
**
**  Returns 0 on success, -1 on syntax/alloc error.
**
**  Consume `(`, recursively parse the inner expression, require a closing
**  `)`, wrap the inner tree inside a fresh t_cmd as its `subshell`, then
**  attach any redirections that follow. The executor forks this stage and
**  runs execute_node on the subtree, so cd/export/exit inside stay
**  contained. On any failure we free what we own (inner tree or the cmd).
** ----------------------------------------------------------------------------
*/
int	parse_subshell_stage(t_token **cursor, t_cmd **out)
{
	t_node	*inner;
	t_cmd	*cmd;

	*cursor = (*cursor)->next;
	if (parse_expression(cursor, &inner) < 0)
		return (-1);
	if (!*cursor || (*cursor)->type != TOK_RPAREN)
		return (node_free(inner), -1);
	*cursor = (*cursor)->next;
	cmd = cmd_new(0);
	if (!cmd)
		return (node_free(inner), -1);
	cmd->subshell = inner;
	if (attach_subshell_redirs(cmd, cursor) < 0)
		return (cmd_free_list(cmd), -1);
	*out = cmd;
	return (0);
}
