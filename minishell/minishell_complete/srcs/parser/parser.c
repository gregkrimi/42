/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  parser.c — TOP-LEVEL PARSER (PIPELINE STAGE 2 of 4)
** ============================================================================
**
**  Takes the lexer's flat t_token list and produces a t_cmd list where
**  each node represents one pipeline segment (one process to fork).
**
**  EXAMPLE
**     Input line:  cat file.txt | grep -i error > out
**
**     Lexer output (t_token list):
**       WORD("cat") WORD("file.txt") PIPE
**       WORD("grep") WORD("-i") WORD("error") REDIR_OUT WORD("out")
**
**     Parser output (t_cmd list):
**       cmd1: argv=["cat","file.txt",NULL]   redirs=NULL
**         ↓
**       cmd2: argv=["grep","-i","error",NULL] redirs=[OUT "out"]
**
**  GRAMMAR (informally)
**     line     := segment (PIPE segment)*
**     segment  := (WORD | redir)+
**     redir    := (REDIR_IN | REDIR_OUT | REDIR_APPEND | HEREDOC) WORD
**
**  TWO-PASS PER SEGMENT
**  parser_command.c does two passes over each segment:
**    1. count_words_until_pipe — how many WORD tokens (excluding redir
**       targets) — this sizes argv exactly. Since the subject forbids
**       realloc, we can't grow argv dynamically.
**    2. fill_command — walk again, populating argv[] and creating
**       t_redir nodes.
**
**  VALIDATION HAPPENS FIRST
**  parser_syntax.c's validate_tokens runs as a pre-pass. The parser
**  proper would segfault on malformed input (e.g. REDIR with no target);
**  validation catches every such case and prints the bash-style error.
**  So parser_command.c can dereference tok->next->value without
**  defensive NULL checks — validation guarantees it's there.
**
**  ERROR RETURN VALUES
**    0   Success; *out is the new t_cmd list (NULL only if input was
**        an empty token stream).
**    1   Syntax error caught by validate_tokens; error message already
**        printed; *out is NULL. Caller maps to $? = 2.
**   -1   Allocation failure somewhere inside parse_one_command. We've
**        freed any partial list before returning; *out is NULL.
** ============================================================================
*/

#include "minishell.h"

/*
** ----------------------------------------------------------------------------
**  parse — public entry. tokens → t_cmd list.
**
**    tokens  Output of lex(). Read-only logically; we walk a `tokens`
**            pointer but don't free or modify the underlying nodes.
**            (The CALLER frees the token list after parse returns.)
**    out     Result. NULL on error.
**
**  Returns: 0, 1, or -1 — see file header for meaning.
**
**  Local state:
**    list  Head of the t_cmd list we're building.
**    cmd   Most-recent t_cmd parsed by parse_one_command.
**
**  Flow:
**    1. *out = NULL — clean slate for caller's pointer.
**    2. validate_tokens — pre-pass. If it returns non-zero, error
**       already printed; just return 1.
**    3. list = NULL — empty list to start.
**    4. While there are tokens to consume:
**       a. parse_one_command builds ONE segment by consuming WORDs
**          and redirs up to the next PIPE (or end). It also advances
**          our `tokens` pointer past everything it consumed.
**       b. On alloc failure inside parse_one_command, free the
**          partial list and return -1.
**       c. cmd_append puts the new cmd at the tail of our list.
**       d. If we landed on a PIPE: skip past it so the next iteration
**          starts at the first token of the next segment.
**          Otherwise: the loop's while-condition will exit naturally.
**    5. Hand list to the caller.
** ----------------------------------------------------------------------------
*/
int	parse(t_token *tokens, t_cmd **out)
{
	t_cmd	*list;
	t_cmd	*cmd;

	*out = NULL;
	if (validate_tokens(tokens) != 0)
		return (1);
	list = NULL;
	while (tokens)
	{
		cmd = NULL;
		if (parse_one_command(&tokens, &cmd) < 0)
		{
			cmd_free_list(list);
			return (-1);
		}
		cmd_append(&list, cmd);
		if (tokens && tokens->type == TOK_PIPE)
			tokens = tokens->next;
	}
	*out = list;
	return (0);
}
