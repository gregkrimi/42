/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstnew — OVERVIEW (and an intro to linked lists)
** ===================================================
** Allocates a new `t_list` node, sets its `content` field to
** the passed-in pointer, and sets its `next` field to NULL.
** Returns the new node, or NULL if allocation fails.
**
** WHAT IS A LINKED LIST?
** A linked list is a way to store an ordered sequence of
** elements where each element knows where the NEXT one is.
** It's like a treasure hunt: each clue tells you where to
** find the next clue. The last clue says "the hunt ends here"
** (in C, that's the NULL pointer).
**
** Visually, a list of three numbers (1, 2, 3) looks like:
**
**     +-------+    +-------+    +-------+
**     |  1    |    |  2    |    |  3    |
**     | next ─┼─→  | next ─┼─→  | next ─┼─→ NULL
**     +-------+    +-------+    +-------+
**
** Each box is a `t_list` node, allocated separately on the
** heap with its own `malloc` call. The arrows are the
** `next` pointers.
**
** WHY USE A LINKED LIST INSTEAD OF AN ARRAY?
** Arrays are great for fixed sizes and random access (you
** can jump to element 1000 in one step). But:
**   - Adding to the front is expensive in an array (you
**     have to shift everything right). In a linked list,
**     it's two pointer assignments.
**   - Resizing an array means realloc-ing the whole block.
**     A linked list grows one node at a time, no copy.
** Trade-off: arrays are cache-friendly and have O(1)
** random access; linked lists have O(n) access but cheap
** insert/delete. Pick the right tool for the job.
**
** THE `t_list` STRUCT (defined in libft.h)
**     typedef struct s_list {
**         void          *content;
**         struct s_list *next;
**     } t_list;
**
** Two fields:
**   `content` — a `void *`, which means "pointer to anything".
**       The list doesn't care what the elements are —
**       strings, integers, structs, anything you can take
**       the address of. This makes the list a generic
**       container, like C++'s `std::list<T>`.
**   `next` — a pointer to another `t_list` node, or NULL
**       if this is the last element. The struct refers to
**       itself recursively, which is why the typedef name
**       (`t_list`) and the struct tag (`s_list`) are
**       different — the field `next` has to be declared
**       BEFORE the typedef finishes, so it uses the tag.
**
** WHY THIS FUNCTION'S BODY IS THE SHAPE IT IS
**   1. `malloc(sizeof(t_list))` allocates one node's worth
**      of memory on the heap. The size is whatever the
**      compiler computed for that struct, typically 16
**      bytes on 64-bit (8 for `content`, 8 for `next`).
**   2. NULL check — propagate allocation failure.
**   3. `node->content = content;` stores the caller's
**      pointer. We DO NOT copy the content itself; we just
**      remember where it lives. The list shares ownership
**      conventions with the caller — see ft_lstdelone for
**      the destructor side.
**   4. `node->next = NULL;` says "this is the last node
**      until someone links another one after it." Crucial
**      for `ft_lstadd_front` and `ft_lstadd_back` to work
**      correctly later.
**   5. Return the new node.
**
** RETURN VALUE
** Pointer to the freshly-allocated node, or NULL on
** allocation failure.
*/

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*node;

	node = (t_list *)malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	node->content = content;
	node->next = NULL;
	return (node);
}
