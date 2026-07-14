/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/19 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  lexer_word_bonus.c — QUOTE-AWARE WORD SCANNING (BONUS)
** ============================================================================
**
**  Same shape as mandatory. ONE difference: is_word_terminator now
**  treats '&', '(', and ')' as boundaries too. Without that, the
**  string `foo&&bar` would lex as ONE word "foo&&bar" instead of
**  WORD("foo") + TOK_AND + WORD("bar").
**
**  Quote awareness rules are unchanged: inside '...' or "...",
**  ANY character is just data — including & ( ) — and isn't a
**  boundary.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  is_word_terminator — does this byte end an (unquoted) word?
**
**  Bonus-expanded set: NUL, whitespace, all 6 operator-starter chars.
** ----------------------------------------------------------------------------
*/
static int	is_word_terminator(char c)
{
	return (c == '\0' || c == ' ' || c == '\t'
		|| c == '|' || c == '<' || c == '>'
		|| c == '&' || c == '(' || c == ')');
}

/*
** ----------------------------------------------------------------------------
**  skip_squote — advance *i past a single-quoted region. Same as
**                mandatory; no $-expansion inside, no escapes.
** ----------------------------------------------------------------------------
*/
static int	skip_squote(const char *input, int *i)
{
	(*i)++;
	while (input[*i] && input[*i] != '\'')
		(*i)++;
	if (!input[*i])
		return (-1);
	(*i)++;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  skip_dquote — advance *i past a double-quoted region. Same as
**                mandatory; no backslash escapes supported.
** ----------------------------------------------------------------------------
*/
static int	skip_dquote(const char *input, int *i)
{
	(*i)++;
	while (input[*i] && input[*i] != '"')
		(*i)++;
	if (!input[*i])
		return (-1);
	(*i)++;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  scan_word — advance *i past one complete word, handling quotes.
** ----------------------------------------------------------------------------
*/
static int	scan_word(const char *input, int *i)
{
	int	rc;

	while (!is_word_terminator(input[*i]))
	{
		if (input[*i] == '\'')
			rc = skip_squote(input, i);
		else if (input[*i] == '"')
			rc = skip_dquote(input, i);
		else
		{
			(*i)++;
			rc = 0;
		}
		if (rc != 0)
			return (-1);
	}
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  lex_word — public entry. Scan one word, allocate a TOK_WORD.
** ----------------------------------------------------------------------------
*/
int	lex_word(t_token **out, const char *input, int *i)
{
	char	*buffer;
	int		start;

	start = *i;
	if (scan_word(input, i) < 0)
	{
		error_print("syntax error", NULL, "unclosed quote");
		return (-1);
	}
	buffer = ft_substr(input, start, *i - start);
	if (!buffer)
		return (-1);
	return (token_append(out, TOK_WORD, buffer));
}
