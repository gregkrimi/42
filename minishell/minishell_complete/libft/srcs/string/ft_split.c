/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:42:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** ft_split — OVERVIEW
** ===================
** Splits a string `s` on every occurrence of the byte `c` and
** returns an array of freshly-allocated word strings. The
** array is terminated by a NULL pointer so callers can walk
** it without needing a length.
**
** Examples:
**   `ft_split("foo bar baz", ' ')`
**     → { "foo", "bar", "baz", NULL }
**   `ft_split("/usr/local/bin/", '/')`
**     → { "usr", "local", "bin", NULL }
**   `ft_split(",,a,,,b,,", ',')`
**     → { "a", "b", NULL }   // empty fields are dropped
**   `ft_split("", ' ')`
**     → { NULL }              // 0 words
**
** Caller must free with `ft_free_split` (frees both layers).
**
** WHY THIS IS THE MOST INVOLVED LIBFT FUNCTION
** It's the only one that needs to:
**   - count something dynamically (number of words),
**   - allocate a 2D structure (array of strings),
**   - handle partial-failure cleanup if any inner alloc
**     fails midway.
** That's why it's split across 5 helper functions. The norm's
** 25-lines-per-function rule wouldn't allow a single-blob
** implementation, even if we wanted one.
**
** ARCHITECTURE — FIVE PIECES THAT FIT TOGETHER
**   1. count_words : counts how many words are in `s` so
**                    we know how big the outer array needs
**                    to be.
**   2. free_all    : cleanup helper used if any allocation
**                    fails partway through filling the array.
**   3. alloc_tab   : allocates the outer pointer array.
**   4. fill_tab    : walks `s` again and allocates each word
**                    string, dropping them into the array.
**   5. ft_split    : the public entry point that wires the
**                    four helpers together.
**
** THE TWO-PASS DESIGN
** We deliberately walk `s` TWICE: once to count words, then
** again to extract them. Why? Because we don't know the array
** size up front, and over-allocating then shrinking would be
** wasteful and norm-violating. Two passes is O(2n) which is
** still O(n); the constant factor doesn't matter.
*/

#include "libft.h"

/*
** count_words
** -----------
** First pass: count how many maximal runs of "non-c" bytes
** exist in `s`. Multiple consecutive `c` bytes count as ONE
** boundary, not multiple boundaries — so "foo,,,bar" has 2
** words, not 4.
**
** STATE MACHINE LOGIC
** We track whether we're CURRENTLY INSIDE a word with the
** `in_word` flag. The flag transitions are:
**   - "we just stepped into a word" (was outside, now seeing
**     a non-c byte): increment `count`, set `in_word = 1`.
**   - "we just stepped out of a word" (seeing `c`): set
**     `in_word = 0`. Don't decrement count — we already
**     counted this word when we entered it.
**   - "still inside a word" (seeing non-c, in_word already
**     1): do nothing, just keep walking.
**   - "still outside" (seeing `c`, in_word already 0): do
**     nothing.
**
** The `&& !in_word` guard on the increment is what prevents
** double-counting: we only increment ON THE TRANSITION from
** "outside" to "inside", not on every byte of the word.
*/
static size_t	count_words(char const *s, char c)
{
	size_t	count;
	int		in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

/*
** free_all
** --------
** Cleanup helper: frees the first `i` strings in `tab`,
** then frees `tab` itself. Used when fill_tab is partway
** through allocating words and one of the `ft_substr` calls
** fails — we need to roll back the prior successful
** allocations or we'd leak them.
**
** WHY THE LOOP RUNS WITH `i--` BEFORE FREE
** We're given `i` = "how many slots are valid". Slots
** 0..i-1 are real allocations; slots i.. are uninitialized
** (because `ft_calloc` was used in alloc_tab, they're NULL,
** which is safe to free but pointless). The clean way to
** walk down from i is `while (i > 0) { i--; free(...); }`.
*/
static void	free_all(char **tab, size_t i)
{
	while (i > 0)
	{
		i--;
		free(tab[i]);
	}
	free(tab);
}

/*
** alloc_tab
** ---------
** Allocates the outer `char **` array. Sized to hold one
** pointer per word, plus one extra slot for the trailing
** NULL sentinel.
**
** WHY `ft_calloc` AND NOT `malloc`
** `ft_calloc` zeroes its memory. That means every slot in
** the new array starts as NULL. Two benefits:
**   1. The trailing NULL sentinel is "free" — we don't
**      have to remember to write it.
**   2. If `fill_tab` fails midway, `free_all` can safely
**      walk the array and free anything non-NULL without
**      worrying about uninitialized garbage pointers.
*/
static char	**alloc_tab(char const *s, char c)
{
	size_t	words;
	char	**tab;

	words = count_words(s, c);
	tab = (char **)ft_calloc(words + 1, sizeof(char *));
	return (tab);
}

/*
** fill_tab
** --------
** Second pass: walk `s` and allocate one heap string per
** word, storing each result in `tab[word]`.
**
** ALGORITHM
** A different state-machine pattern from count_words. Here
** we use a "remember the start, walk to the end" approach:
**   - When we see a non-c byte, capture its index as
**     `start`, then walk forward until we hit either `c`
**     or the end of `s`. After the inner walk, `i` points
**     at the first character AFTER the word.
**   - The word is `s[start..i-1]`, so its length is
**     `i - start`. We use `ft_substr(s, start, i - start)`
**     to allocate that slice.
**   - Increment `word`, then continue the outer loop.
**   - When we see a `c` byte (outside any word), just
**     advance `i`.
**
** PARTIAL-FAILURE CLEANUP
** If `ft_substr` returns NULL (out of memory), we already
** have `word` allocations sitting in `tab[0..word-1]`.
** Calling `free_all(tab, word)` releases those AND the
** outer array, then we return 0 to signal failure to the
** caller.
**
** WHY WE DON'T NEED TO COUNT WORDS AGAIN HERE
** `count_words` already determined the size, and the outer
** array was sized accordingly. We can rely on the same byte
** patterns producing the same word count on the second pass.
*/
static int	fill_tab(char **tab, char const *s, char c)
{
	size_t	i;
	size_t	start;
	size_t	word;

	i = 0;
	word = 0;
	while (s[i])
	{
		if (s[i] != c)
		{
			start = i;
			while (s[i] && s[i] != c)
				i++;
			tab[word] = ft_substr(s, start, i - start);
			if (!tab[word])
			{
				free_all(tab, word);
				return (0);
			}
			word++;
		}
		else
			i++;
	}
	return (1);
}

/*
** ft_split
** --------
** Public entry point. Wires the helpers together:
**   1. NULL guard on input.
**   2. Allocate the outer array via `alloc_tab` (which
**      also runs `count_words` internally).
**   3. Fill it via `fill_tab`. If filling fails, fill_tab
**      has already cleaned up — we just return NULL.
**   4. Otherwise return the populated array.
**
** Returns a NULL-terminated `char **`, or NULL on failure.
** Free with `ft_free_split`.
*/
char	**ft_split(char const *s, char c)
{
	char	**tab;

	if (!s)
		return (NULL);
	tab = alloc_tab(s, c);
	if (!tab)
		return (NULL);
	if (!fill_tab(tab, s, c))
		return (NULL);
	return (tab);
}
