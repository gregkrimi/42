/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_print_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ============================================================================
**  builtin_export_print.c — sorted "declare -x" listing for `export` with
**                           no arguments
** ============================================================================
**
**  bash prints `export` (no args) output sorted alphabetically by key,
**  in this exact format:
**
**       declare -x HOME="/home/user"
**       declare -x PATH="/usr/bin:/bin"
**       declare -x SHELL                       ← no value (exported but unset)
**       declare -x USER="ubuntu"
**
**  The unset form has no `=` and no quotes. The set form has both.
**
**  WHY BUBBLE SORT
**  The env list is small (typically <100 entries) and we're a learning
**  project. Bubble sort is:
**     - O(N²) worst case, but N is tiny so the constant overhead of
**       a real sort would dominate anyway.
**     - Trivial to write within norm's 25-line function limit and
**       2-tab indentation cap.
**     - Stable — items with equal keys keep their original order,
**       though in practice the env never has duplicate keys.
**
**  WHY WE BUILD AN ARRAY OF POINTERS BEFORE SORTING
**  Sorting a singly-linked list in place needs either parent-pointer
**  tricks or rebuilding next pointers — both fiddly. Copying pointers
**  into a flat t_env_entry ** array makes the sort straightforward,
**  and we only pay one extra allocation (the array — entries are
**  shared with the original list, not copied).
**
**  THE ARRAY DOES NOT OWN THE ENTRIES
**  When we free(arr) at the end we free ONLY the outer pointer array,
**  not the entries inside. The entries are still owned by the shell's
**  env list and will be freed later by env_free.
**
**  COMPARING KEYS WITH ft_strncmp + COMBINED LENGTH
**  We need plain alphabetical comparison. The trick
**     ft_strncmp(a, b, ft_strlen(a) + ft_strlen(b) + 1)
**  compares enough bytes to be certain we've covered both strings
**  including their null terminators. Equivalent to ft_strcmp, but
**  stays inside libft's allowed function set.
** ============================================================================
*/

#include "minishell_bonus.h"

/*
** ----------------------------------------------------------------------------
**  cmp_keys — strcmp-style comparator for two C strings.
**
**    a, b  Strings to compare. Both must be non-NULL.
**
**  Returns < 0, 0, > 0 like ft_strcmp would. We use ft_strncmp with
**  a generously oversized length so it definitely walks both strings
**  in full and the null terminators get compared too.
** ----------------------------------------------------------------------------
*/
static int	cmp_keys(const char *a, const char *b)
{
	return (ft_strncmp(a, b, ft_strlen(a) + ft_strlen(b) + 1));
}

/*
** ----------------------------------------------------------------------------
**  bubble_sort — in-place ascending sort of a t_env_entry pointer array
**                by entry->key.
**
**    arr  Array of pointers. Entries are NOT moved in memory — only
**         the pointers shuffle.
**    n    Array length.
**
**  Standard bubble sort: nested loops, swap adjacent out-of-order pairs.
**  After the i-th outer pass the largest i+1 elements are in place at
**  the end, so the inner loop ends at n - 1 - i.
**
**  The swap uses a temporary tmp pointer — three assignments.
** ----------------------------------------------------------------------------
*/
static void	bubble_sort(t_env_entry **arr, int n)
{
	int			i;
	int			j;
	t_env_entry	*tmp;

	i = 0;
	while (i < n - 1)
	{
		j = 0;
		while (j < n - 1 - i)
		{
			if (cmp_keys(arr[j]->key, arr[j + 1]->key) > 0)
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

/*
** ----------------------------------------------------------------------------
**  print_quoted_value — emit ="VALUE" with bash-style escaping.
**
**    v  The value (non-NULL; "" is fine).
**
**  Output starts with =", then every byte of v in order, with a
**  preceding '\' inserted before any of: " \ $ `. Then closes with ".
**
**  Why those four characters specifically: inside the double-quoted
**  syntax bash uses for `declare -x VAR="..."`, those are the ONLY
**  characters that still have special meaning if the line were re-
**  evaluated by the shell. Escaping them is what makes the listing
**  re-sourceable — paste a `declare -x ...` line back into bash and
**  it will recreate the original value exactly. Without escapes, a
**  value like  a"b  would close the quoted region mid-way and yield
**  garbage.
**
**  We deliberately do NOT escape ! or ; or whitespace or other
**  characters that are NOT special inside "...": bash leaves them
**  alone too.
** ----------------------------------------------------------------------------
*/
static void	print_quoted_value(const char *v)
{
	ft_printf("=\"");
	while (*v)
	{
		if (*v == '"' || *v == '\\' || *v == '$' || *v == '`')
			ft_printf("\\");
		ft_printf("%c", *v);
		v++;
	}
	ft_printf("\"");
}

/*
** ----------------------------------------------------------------------------
**  print_one_export — render one entry in `declare -x` form.
**
**    entry  The env entry. entry->key non-NULL; entry->value may be NULL.
**
**  Output:
**     "declare -x KEY"            if value is NULL
**     "declare -x KEY=\"VALUE\""  if value is non-NULL (even empty "")
**
**  The double quotes around VALUE are literal characters in bash's
**  output. The VALUE itself is run through print_quoted_value so
**  bash-significant characters (" \ $ `) come out escaped — this is
**  what makes the listing re-sourceable, exactly like real bash.
** ----------------------------------------------------------------------------
*/
static void	print_one_export(t_env_entry *entry)
{
	ft_printf("declare -x %s", entry->key);
	if (entry->value)
		print_quoted_value(entry->value);
	ft_printf("\n");
}

/*
** ----------------------------------------------------------------------------
**  export_print_all — produce the sorted listing.
**
**    env  Head of the env list.
**
**  Returns 0 on success, 1 if the temp array allocation failed.
**
**  Flow:
**    1. Count entries with ft_lstsize.
**    2. If 0 entries, nothing to print — return 0.
**    3. Allocate the pointer array.
**    4. Walk the list, copy each entry pointer into arr[i].
**    5. bubble_sort the array by key.
**    6. Walk arr and print each via print_one_export.
**    7. free the outer array (entries themselves are NOT freed — still
**       owned by the env list).
** ----------------------------------------------------------------------------
*/
int	export_print_all(t_list *env)
{
	t_env_entry	**arr;
	int			n;
	int			i;

	n = ft_lstsize(env);
	if (n == 0)
		return (0);
	arr = ft_calloc(n, sizeof(t_env_entry *));
	if (!arr)
		return (1);
	i = 0;
	while (env)
	{
		arr[i++] = (t_env_entry *)env->content;
		env = env->next;
	}
	bubble_sort(arr, n);
	i = 0;
	while (i < n)
		print_one_export(arr[i++]);
	free(arr);
	return (0);
}
