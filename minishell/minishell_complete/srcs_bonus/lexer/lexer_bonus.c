/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  lexer_bonus.c — TOP-LEVEL TOKENIZER (BONUS)
** ============================================================================
**
**  Same shape as the mandatory lexer. ONE difference: the dispatch loop
**  recognizes three additional operator-starter characters — `&`, `(`,
**  `)` — and hands them to lex_operator. Mandatory only recognized
**  `|`, `<`, `>`.
**
**  The new characters cover:
**     &  →  must be followed by another `&` to form TOK_AND. Lone `&`
**           is a syntax error (we don't support backgrounding).
**     (  →  TOK_LPAREN, opening a parenthesized sub-expression.
**     )  →  TOK_RPAREN, closing it.
**
**  Token-type detection happens in lex_operator → identify_operator
**  (see lexer_operators_bonus.c).
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  lex — scan input, build t_token list.
**
**    input  Raw user line from readline.
**    out    Output head pointer. NULL on empty input or on error.
**
**  Returns 0 on success, 1 on lex error (caller maps to $? = 2).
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
		else if (input[i] == '|' || input[i] == '<' || input[i] == '>'
			|| input[i] == '&' || input[i] == '(' || input[i] == ')')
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
