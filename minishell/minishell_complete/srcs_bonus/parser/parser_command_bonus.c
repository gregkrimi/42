/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_command_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser_command_bonus.c — BUILD ONE t_cmd FROM A TOKEN RANGE
** ============================================================================
**
**  Same two-pass design as mandatory:
**    Pass 1 — count_words_in_cmd: count argv-eligible WORDs.
**    Pass 2 — fill_command: walk again, populate argv + attach redirs.
**
**  ONE bonus difference: a command ends at any of these tokens (not
**  just TOK_PIPE):
**     TOK_PIPE       end of this cmd; pipeline continues
**     TOK_AND        end of this cmd AND end of the pipeline (handed
**                    back to parse_expression)
**     TOK_OR         same as TOK_AND, different operator
**     TOK_RPAREN     end of this cmd AND end of the parenthesized
**                    sub-expression (handed back to parse_subshell_stage)
**
**  We use a tiny helper is_cmd_terminator to centralise that check;
**  both count_words_in_cmd and fill_command use it.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  is_cmd_terminator — true if this token type ends a single command.
**
**  Includes TOK_PIPE (pipeline continues with another cmd) and the
**  "outer" terminators TOK_AND / TOK_OR / TOK_RPAREN / TOK_LPAREN. The
**  pipeline parser handles TOK_PIPE specially (consumes it, loops);
**  the others bubble up to the tree parser.
**
**  TOK_LPAREN MUST be here. A '(' can only ever START a subshell stage
**  (handled by parse_stage) — it can never sit INSIDE a simple command.
**  If '(' were not a terminator, count_words_in_cmd / fill_command
**  would walk straight past it and mis-read it as a redirection
**  operator: fill_command's else-branch would then call
**       attach_redir(cmd, TOK_LPAREN, (*cursor)->next->value)
**  and for an input like `echo ((x))` the token after the first '('
**  is another operator token whose ->value is NULL, so attach_redir
**  would ft_strdup(NULL) and crash. Stopping the command at '(' makes
**  the stray paren leftover, which parse() then reports as a clean
**  "unexpected token" syntax error (exit 2) — exactly like bash.
** ----------------------------------------------------------------------------
*/
static int	is_cmd_terminator(t_tok_type t)
{
	return (t == TOK_PIPE || t == TOK_AND || t == TOK_OR
		|| t == TOK_RPAREN || t == TOK_LPAREN);
}

/*
** ----------------------------------------------------------------------------
**  count_words_in_cmd — first pass. Count argv-eligible WORDs in this
**                       command (excluding redir targets).
**
**  Walk stops at the first cmd-terminator. WORDs preceded by a redir
**  token are skipped (they're targets, not argv entries) via the
**  "advance once extra past the redir" trick on the else-if branch.
** ----------------------------------------------------------------------------
*/
static int	count_words_in_cmd(t_token *t)
{
	int	count;

	count = 0;
	while (t && !is_cmd_terminator(t->type))
	{
		if (t->type == TOK_WORD)
			count++;
		else if (t->next)
			t = t->next;
		t = t->next;
	}
	return (count);
}

/*
** ----------------------------------------------------------------------------
**  parse_word_token — copy one WORD into argv[*argv_idx], bump index.
** ----------------------------------------------------------------------------
*/
static int	parse_word_token(t_cmd *cmd, t_token *tok, int *argv_idx)
{
	cmd->argv[*argv_idx] = ft_strdup(tok->value);
	if (!cmd->argv[*argv_idx])
		return (-1);
	(*argv_idx)++;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  fill_command — second pass. Populate argv and attach_redir each
**                 redir+target pair.
**
**  Stops at the first cmd-terminator (TOK_PIPE / AND / OR / RPAREN).
**  Validation has already guaranteed every redir token is followed
**  by a TOK_WORD, so dereferencing (*cursor)->next->value is safe.
** ----------------------------------------------------------------------------
*/
static int	fill_command(t_cmd *cmd, t_token **cursor)
{
	int	i;

	i = 0;
	while (*cursor && !is_cmd_terminator((*cursor)->type))
	{
		if ((*cursor)->type == TOK_WORD)
		{
			if (parse_word_token(cmd, *cursor, &i) < 0)
				return (-1);
		}
		else
		{
			if (attach_redir(cmd, (*cursor)->type,
					(*cursor)->next->value) < 0)
				return (-1);
			*cursor = (*cursor)->next;
		}
		*cursor = (*cursor)->next;
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  parse_one_command — assemble one t_cmd from the next token range
**                      (until the first cmd-terminator).
**
**  Two-pass: count to size argv, then fill.
** ----------------------------------------------------------------------------
*/
int	parse_one_command(t_token **cursor, t_cmd **out)
{
	t_cmd	*cmd;
	int		n;

	n = count_words_in_cmd(*cursor);
	cmd = cmd_new(n);
	if (!cmd)
		return (-1);
	if (fill_command(cmd, cursor) < 0)
	{
		cmd_free_list(cmd);
		return (-1);
	}
	*out = cmd;
	return (0);
}
