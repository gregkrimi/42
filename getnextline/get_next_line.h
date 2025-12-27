/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 11:55:58 by gpelmard          #+#    #+#             */
/*   Updated: 2025/12/26 14:43:29 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

size_t	gnl_ft_strlen(const char *str);
void	*gnl_ft_memcpy(void *dst, const void *src, size_t n);
char	*gnl_ft_strdup(const char *s1);
char	*join_and_free(char *saved, char *buff, int bytes);
int		find_newline(char *str);
void	cut_after_newline(char **saved);
char	*get_next_line(int fd);
char	*free_and_null(char **p);

#endif