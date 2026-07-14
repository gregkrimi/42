/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:39:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_lstiter
** ----------
** Walks the list `lst` and applies the function `f` to each
** node's `content`. Read-and-act: doesn't change the list
** structure, just calls `f` on every element's data.
**
** WHAT THE NAME MEANS
** "iter" is short for "iterate". The function is the
** linked-list equivalent of `ft_striteri`: take a list,
** apply a callback to every element. This is the most
** common operation on collections in any language.
**
** PARAMETER `void (*f)(void *)` — A FUNCTION POINTER
** Same callback pattern as `ft_striteri`. `f` is "a
** function that takes a `void *` and returns nothing".
** Examples of callbacks you might pass:
**   `ft_lstiter(list, print_string);`   // print each
**   `ft_lstiter(list, increment_counter);` // count types
**   `ft_lstiter(list, free);`           // free each content
**     ↑ but use `ft_lstclear` for that, not `ft_lstiter` —
**     `ft_lstiter` doesn't free the nodes themselves.
**
** ALGORITHM
** Standard list walk:
**     while (lst != NULL) {
**         f(lst->content);     // apply the callback
**         lst = lst->next;     // advance
**     }
**
** Same shape as `ft_lstsize`. The only difference is what
** we DO at each node: count it vs apply a function to it.
**
** WHY NO NULL CHECK ON `lst`
** Same as `ft_lstsize`: if `lst` is NULL, the `while`
** condition is immediately false and we exit cleanly.
** Calling `ft_lstiter(NULL, f)` is a no-op, which is the
** right behavior.
**
** WHY WE DO NULL-CHECK `f`
** Calling a NULL function pointer is undefined behavior
** (typically a segfault). We bail early to be safe.
**
** RETURN VALUE
** None.
*/

#include "libft.h"

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	if (!f)
		return ;
	while (lst)
	{
		f(lst->content);
		lst = lst->next;
	}
}
