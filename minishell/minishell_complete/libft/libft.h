/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 01:44:19 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** libft.h — THE PUBLIC INTERFACE OF MY PERSONAL LIBC
** ==================================================
**
** WHAT A HEADER FILE IS
** A `.h` file is the "public face" of a C module. When you
** want to USE libft from another file, you write
** `#include "libft.h"`, and the compiler textually pastes
** this file's contents into yours at that point. So this
** file's job is to declare every TYPE and PROTOTYPE that
** callers need to know about, but NOT the function bodies
** themselves — those live in the `.c` files.
**
** Concretely, this header advertises three things to the
** outside world:
**   1. What types we expose (here: `t_list`).
**   2. What functions we expose (the prototypes below).
**   3. What macros / constants we provide (none here, but
**      this is also where they'd go).
**
** WHAT'S NOT IN A HEADER
** Function bodies, static variables, anything that should
** be private to a single translation unit. The libft norm
** restates this strictly: only includes, declarations,
** defines, prototypes, and macros are allowed.
**
** WHY THE INCLUDE GUARD
**     #ifndef LIBFT_H
**     # define LIBFT_H
**     ...
**     #endif
** Headers commonly include each other. Without protection,
** if file A includes both B and C, and C also includes B,
** then B's contents would be pasted twice — which causes
** "redefinition" errors for any typedef or struct.
**
** The include guard prevents this. The first time the
** preprocessor sees this file, the `#ifndef LIBFT_H` is
** true (the macro is not defined yet), so it processes the
** body, including `#define LIBFT_H`. On any subsequent
** inclusion within the same translation unit, the macro IS
** defined, the `#ifndef` is false, and everything between
** the `#ifndef` and `#endif` is skipped. Net effect: the
** body of this file is processed exactly once, no matter
** how many `#include "libft.h"` lines accumulate.
**
** WHY THE GUARD MACRO IS NAMED `LIBFT_H`
** Convention: the filename in uppercase with `.` replaced
** by `_`. So `libft.h` → `LIBFT_H`, `ft_printf_bonus.h` →
** `FT_PRINTF_BONUS_H`. Has to be unique across the project
** so two headers can't collide.
**
** WHY THE INDENTED `#` ON `# define`, `# include`, ETC.
** The 42 norm asks that preprocessor directives nested
** inside `#ifndef`/`#endif` blocks have their `#` indented
** with a leading space, like `# define LIBFT_H`. This is
** purely visual — it makes the nesting structure of the
** preprocessor lines obvious at a glance. The compiler
** treats `#define` and `# define` identically.
*/

#ifndef LIBFT_H
# define LIBFT_H

/*
** SYSTEM INCLUDES
** ---------------
** The five system headers libft itself depends on. Each one
** is justified by actual use somewhere in libft (the norm
** forbids unused includes):
**
**   <stddef.h>  — defines `size_t` and `NULL`. Needed by
**                 nearly every prototype below.
**   <stdlib.h>  — defines `malloc`, `free`. Needed by
**                 `ft_calloc`, `ft_strdup`, `ft_substr`,
**                 `ft_strjoin`, etc.
**   <unistd.h>  — defines `write`. Needed by all four
**                 `ft_put*_fd` functions.
**   <limits.h>  — defines `INT_MAX`, `INT_MIN`. Used by
**                 callers (push_swap) more than libft
**                 itself, but exposing it transitively
**                 saves callers from having to include it.
**   <stdint.h>  — defines `SIZE_MAX`. Needed by
**                 `ft_calloc` for its overflow check.
*/
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include <stdint.h>

/*
** SECTION HEADERS
** ---------------
** The prototypes below are split into 6 sections matching
** the libft project structure:
**
**   Part 1 — Functions that mirror libc primitives.
**            These are the mandatory part of the libft
**            subject: rebuild a small subset of <ctype.h>,
**            <string.h>, and <stdlib.h> from scratch.
**
**   Part 2 — Higher-level string/IO helpers that build on
**            Part 1. Also subject-mandatory.
**
**   Part 3 — My personal extensions (the "upgrade pass" we
**            did): primitives that came up across multiple
**            42 projects and deserved to live in libft.
**
**   Extra  — Functions belonging to sibling libraries that
**            sometimes get re-exposed here for convenience.
**            (`get_next_line`, `ft_printf` in their own
**            project setups normally live in their own
**            headers — these are forward declarations only.)
**
**   Bonus  — Linked-list functions. Built only when libft's
**            Makefile is invoked with `make bonus`. The
**            t_list struct is defined here too because
**            structs cannot live in `.c` files per the
**            norm.
**
** WHY ALIGN THE PROTOTYPES IN COLUMNS
** Look at any line below: the return type is followed by
** ONE TAB, then the function name. Within each section,
** the function names all start at the same column. The
** norm requires this alignment because it makes the file
** readable as a table — return types in one column, names
** in another. It's strict but the result is genuinely
** clearer than free-form formatting.
*/

/* Part 1 - libc functions */
int		ft_isalpha(int c);
int		ft_isdigit(int c);
int		ft_isalnum(int c);
int		ft_isascii(int c);
int		ft_isprint(int c);
size_t	ft_strlen(const char *s);
void	*ft_memset(void *b, int c, size_t len);
void	ft_bzero(void *s, size_t n);
void	*ft_memcpy(void *dst, const void *src, size_t n);
void	*ft_memmove(void *dst, const void *src, size_t len);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
size_t	ft_strlcat(char *dst, const char *src, size_t dstsize);
int		ft_toupper(int c);
int		ft_tolower(int c);
char	*ft_strchr(const char *s, int c);
char	*ft_strrchr(const char *s, int c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
void	*ft_memchr(const void *s, int c, size_t n);
int		ft_memcmp(const void *s1, const void *s2, size_t n);
char	*ft_strnstr(const char *haystack, const char *needle, size_t len);
int		ft_atoi(const char *nptr);
void	*ft_calloc(size_t nmemb, size_t size);
char	*ft_strdup(const char *s);

/* Part 2 - additional functions */
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strtrim(char const *s1, char const *set);
char	**ft_split(char const *s, char c);
char	*ft_itoa(int n);
char	*ft_strmapi(char const *s, char (*f)(unsigned int, char));
void	ft_striteri(char *s, void (*f)(unsigned int, char *));
void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *s, int fd);
void	ft_putendl_fd(char *s, int fd);
void	ft_putnbr_fd(int n, int fd);

/* Part 3 - personal additions */
int		ft_abs(int n);
long	ft_atol(const char *s);
void	ft_free_split(char **arr);
long	ft_get_time_ms(void);
char	*ft_getenv(char **envp, const char *key);
int		ft_max(int a, int b);
int		ft_min(int a, int b);
void	ft_sort_int_tab(int *tab, int size);
int		ft_str_isnumeric(const char *s);
void	ft_strchomp(char *s);
char	*ft_strjoin_free(char *s1, char const *s2);
void	ft_swap_int(int *a, int *b);

/* Extra - get_next_line */
char	*get_next_line(int fd);

/* Extra - ft_printf */
int		ft_printf(const char *format, ...);

/*
** Bonus - linked list
** -------------------
** The t_list struct holds one element of a singly-linked
** list. Its `content` field is a `void *` so the list is
** generic — any kind of pointer fits. Its `next` field
** points to the next node, or NULL if this is the tail.
**
** WHY THE STRUCT TAG (`s_list`) IS DIFFERENT FROM THE
** TYPEDEF NAME (`t_list`)
** The `next` field has to mention its own type — "I'm a
** pointer to another node." Inside the typedef declaration
** the typedef name doesn't yet exist (it's being created
** RIGHT NOW), so we can't write `t_list *next;`. Instead
** we use the struct tag, which IS already defined at that
** point: `struct s_list *next;`. By the time the closing
** `} t_list;` runs, both names refer to the same type.
**
** WHY THE FIELDS ARE ALIGNED THE WAY THEY ARE
** `void *` is shorter than `struct s_list *`, so the field
** name `content` lines up with `next` only if we add an
** extra tab on the shorter side. This is the same column-
** alignment rule the norm applies to function prototypes.
*/
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;

t_list	*ft_lstnew(void *content);
void	ft_lstadd_front(t_list **lst, t_list *new_node);
int		ft_lstsize(t_list *lst);
t_list	*ft_lstlast(t_list *lst);
void	ft_lstadd_back(t_list **lst, t_list *new_node);
void	ft_lstdelone(t_list *lst, void (*del)(void *));
void	ft_lstclear(t_list **lst, void (*del)(void *));
void	ft_lstiter(t_list *lst, void (*f)(void *));
t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));

#endif
