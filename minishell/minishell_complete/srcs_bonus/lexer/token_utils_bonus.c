/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  token_utils.c — t_token list lifecycle
** ============================================================================
**
**  Three functions: allocate, append, free-list. The t_token list is the
**  lexer's output and the parser's input.
**
**  WHY A CUSTOM LINKED LIST AND NOT libft's t_list
**  We already use t_list for the env. We could also use it here — node
**  content would be a t_token *. But:
**    - The t_token type already carries `next` itself, so libft's
**      wrapper would double the indirection.
**    - The lexer's set of operations is narrow (append, free). We don't
**      need libft's full list API.
**    - A custom struct lets us put `type` and `value` as direct fields,
**      not through a void * content pointer. Cleaner for the parser.
**
**  OWNERSHIP RULES
**    1. token_append takes ownership of `value` ON SUCCESS. On failure
**       (alloc fail), it ALSO frees value — the caller is relieved of
**       the cleanup burden either way. This is convenient because the
**       caller (lex_word) just got `value` from ft_substr and would
**       otherwise need its own free-on-fail path.
**    2. token_free_list frees value (NULL-safe) and the node itself
**       for every token in the chain.
**
**  WHY token_new IS A STATIC HELPER
**  It's used only by token_append; nobody else needs to fabricate a
**  free-standing token. Keeping it static avoids cluttering the
**  header with a one-call-site prototype.
**
**  APPEND IS O(N), NOT O(1)
**  We walk to the tail every call. For N tokens the lexer is O(N²).
**  For a typical 5-20 token input line this is fine; the constant
**  cost is in the read syscall to readline, not in our list walk.
**  If profiling ever flags this, we can switch to keeping a tail
**  pointer on the side.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  token_new — allocate and initialise one t_token.
**
**    type   The token's type field.
**    value  The string payload. For TOK_WORD this is a freshly
**           allocated buffer the new token takes ownership of.
**           For operators this is NULL.
**
**  Returns the new token, or NULL on alloc failure.
**
**  We use ft_calloc so the `next` pointer is zero-initialised (NULL) —
**  important because token_append's "list-is-empty" branch and the
**  tail-walk both rely on a NULL `next` to detect end-of-list.
** ----------------------------------------------------------------------------
*/
static t_token	*token_new(t_tok_type type, char *value)
{
	t_token	*t;

	t = ft_calloc(1, sizeof(t_token));
	if (!t)
		return (NULL);
	t->type = type;
	t->value = value;
	return (t);
}

/*
** ----------------------------------------------------------------------------
**  token_append — append a new t_token to the tail of *head.
**
**    head   Pointer to head pointer. Reads *head to find the list, may
**           also write *head (if the list was empty before this call).
**    type   The new token's type.
**    value  The new token's value, OR NULL for operators. Becomes the
**           token's value field on success; freed on failure.
**
**  Returns 0 on success, -1 on alloc failure (and value has been
**  freed for the caller).
**
**  Step by step:
**    1. token_new allocates and initialises the new node.
**    2. On alloc failure: free `value` (the caller passed it in
**       owning state; we own it now even on the failure path) and
**       return -1.
**    3. If *head is NULL (list was empty): make the new node the
**       head and return 0. Don't walk anything.
**    4. Otherwise: walk to the last node (cur->next == NULL), then
**       attach the new node there.
**
**  Note: t->next was zero-set by ft_calloc inside token_new, so we
**  don't need to write t->next = NULL ourselves — the assertion holds
**  whether t is the new head OR the new tail.
** ----------------------------------------------------------------------------
*/
int	token_append(t_token **head, t_tok_type type, char *value)
{
	t_token	*t;
	t_token	*cur;

	t = token_new(type, value);
	if (!t)
	{
		free(value);
		return (-1);
	}
	if (!*head)
	{
		*head = t;
		return (0);
	}
	cur = *head;
	while (cur->next)
		cur = cur->next;
	cur->next = t;
	return (0);
}

/*
** ----------------------------------------------------------------------------
**  token_free_list — free an entire chain of tokens.
**
**    head  Head of the list. May be NULL (no-op).
**
**  Walks the list saving `next` BEFORE freeing the current node —
**  this is the standard "free-while-iterating" pattern; without
**  saving we'd dereference freed memory to find the next node.
**
**  free(NULL) is defined as a no-op, so the value field free is safe
**  for operator tokens (which have value == NULL) without an explicit
**  check.
** ----------------------------------------------------------------------------
*/
void	token_free_list(t_token *head)
{
	t_token	*next;

	while (head)
	{
		next = head->next;
		free(head->value);
		free(head);
		head = next;
	}
}
