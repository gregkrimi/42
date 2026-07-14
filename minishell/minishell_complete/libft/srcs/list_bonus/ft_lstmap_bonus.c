/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstmap — OVERVIEW
** ====================
** Builds a NEW list by applying `f` to every content of `lst`.
** The original list is not modified; the new list is fully
** independent.
**
** Returns the new list, or NULL if any allocation fails (with
** all partial work cleaned up).
**
** WHAT MAP MEANS
** Borrowed from functional programming: "map this transform
** over a collection." If `lst` contains contents `[a, b, c]`,
** the new list contains `[f(a), f(b), f(c)]` — same length,
** transformed elements.
**
** A CONCRETE EXAMPLE
** Say `lst` is a list of strings: `["hello", "world"]`. You
** want a list of their lengths as integers. Pass an `f` that
** returns `(void *)(long)ft_strlen((char *)content)`. After
** `ft_lstmap` you get a new list where each `content` field
** holds an integer disguised as a pointer.
**
** Or: lst contains `t_user *` structs, and you want a list
** of just their names. `f` returns `ft_strdup(((t_user *)c)->name)`.
**
** WHY THERE ARE TWO CALLBACKS — `f` AND `del`
** `f` produces NEW content from existing content. It typically
** allocates (e.g. `ft_strdup`) — that's how the new list is
** independent from the old one.
**
** `del` is the destructor. It's only called on the FAILURE
** path: if anything goes wrong partway through building the
** new list, we have to clean up the partial work — both the
** new nodes we allocated and the new content `f` produced.
** Without `del`, we'd leak the contents of the partial new
** list. With it, we can roll back cleanly.
**
** Why not just use `free`? Because `f` might return content
** that needs custom cleanup (a struct that owns sub-buffers),
** and only the caller knows the right destructor.
**
** STEP-BY-STEP WALKTHROUGH OF THE BODY
**
** 1. NULL CHECKS
**    `if (!f || !lst) return (NULL);`
**    Need a callback to apply, need a list to map over.
**
** 2. INITIALIZE
**    `new_list = NULL;` — we'll grow this from scratch.
**
** 3. LOOP OVER THE OLD LIST
**    For each node in the OLD list:
**
**    a. APPLY THE TRANSFORM
**       `new_content = f(lst->content);`
**       `f` returns whatever it wants. May or may not be a
**       fresh allocation; may even be NULL if `f` decides
**       this element should map to "nothing".
**
**    b. WRAP IT IN A NEW NODE
**       `new_node = ft_lstnew(new_content);`
**       Could fail if we're out of memory.
**
**    c. HANDLE FAILURE — THIS IS THE TRICKY PART
**       If `ft_lstnew` failed:
**         - We've already produced `new_content` from `f`,
**           and `new_content` might be a fresh allocation
**           that nobody else holds. If we just return now,
**           it leaks. So we call `del(new_content)` to
**           clean it up.
**         - We've already built up SOME new nodes in
**           `new_list`. Those are also our problem to
**           free. We call `ft_lstclear(&new_list, del)` to
**           tear down the partial work. (Each node's
**           content gets `del`-ed, then the node itself
**           gets freed, all the way back to the head.)
**         - The `if (del)` guard means: if the caller
**           passed NULL for `del`, they're saying "I have
**           no destructor, leak is acceptable". Then we
**           skip the cleanup and just return NULL.
**
**    d. ATTACH TO THE NEW LIST
**       `ft_lstadd_back(&new_list, new_node);`
**       Adds the freshly-built node at the end of the
**       new list. (Front-add would reverse the order;
**       we want the new list in the same order as the
**       old one.)
**
**    e. ADVANCE
**       `lst = lst->next;` — move to the next OLD node.
**
** 4. RETURN
**    After the loop, `new_list` is the fully-built result.
**    Return it.
**
** A NOTE ON COMPLEXITY
** O(n²) on paper because `ft_lstadd_back` walks to the end
** every iteration. For a list of 1000 items this is one
** million pointer hops. Real-world usually-fine, but for
** large lists you might prefer a different builder pattern
** that keeps a tail pointer.
**
** WHY NOT BUILD WITH `add_front` AND THEN REVERSE?
** That would be O(n) but adds a "list reverse" step the
** subject doesn't define. The straightforward O(n²) version
** stays norm-friendly and clearer.
**
** RETURN VALUE
** Pointer to a new list with `f`-transformed contents, or
** NULL if any allocation failed (in which case all partial
** work has been cleaned up, assuming `del` is non-NULL).
*/

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new_list;
	t_list	*new_node;
	void	*new_content;

	if (!f || !lst)
		return (NULL);
	new_list = NULL;
	while (lst)
	{
		new_content = f(lst->content);
		new_node = ft_lstnew(new_content);
		if (!new_node)
		{
			if (del)
			{
				del(new_content);
				ft_lstclear(&new_list, del);
			}
			return (NULL);
		}
		ft_lstadd_back(&new_list, new_node);
		lst = lst->next;
	}
	return (new_list);
}
