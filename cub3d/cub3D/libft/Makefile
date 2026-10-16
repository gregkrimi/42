# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/19 01:44:34 by nlouis-a          #+#    #+#              #
#    Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Objects (.o) and their dependency files (.d) are kept under build/, mirroring
# the source layout, so the libft/ folder itself stays clean — the archive
# libft.a is the only build product left in the root.

NAME        = libft.a

CC          = cc
CFLAGS      = -Wall -Wextra -Werror
DEPFLAGS    = -MMD -MP

AR          = ar
ARFLAGS     = rcs

RM          = rm -f
BUILD_DIR   = build

SRCS        = ft_isalpha.c ft_isdigit.c ft_isalnum.c ft_isascii.c \
              ft_isprint.c ft_strlen.c ft_memset.c ft_bzero.c \
              ft_memcpy.c ft_memmove.c ft_strlcpy.c ft_strlcat.c \
              ft_toupper.c ft_tolower.c ft_strchr.c ft_strrchr.c \
              ft_strncmp.c ft_memchr.c ft_memcmp.c ft_strnstr.c \
              ft_atoi.c ft_calloc.c ft_strdup.c ft_substr.c \
              ft_strjoin.c ft_strtrim.c ft_split.c ft_itoa.c \
              ft_strmapi.c ft_striteri.c ft_putchar_fd.c \
              ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c \
              get_next_line.c get_next_line_utils.c ft_printf.c \
              ft_printf_bonus_parse.c \
              ft_printf_bonus_utils.c ft_printf_bonus_char.c \
              ft_printf_bonus_str.c ft_printf_bonus_num.c \
              ft_printf_bonus_signed.c ft_printf_bonus_hex_ptr.c \
              ft_printf_bonus_dispatch.c

BONUS_SRCS  = ft_lstnew_bonus.c ft_lstadd_front_bonus.c \
              ft_lstsize_bonus.c ft_lstlast_bonus.c \
              ft_lstadd_back_bonus.c ft_lstdelone_bonus.c \
              ft_lstclear_bonus.c ft_lstiter_bonus.c \
              ft_lstmap_bonus.c

OBJS        = $(SRCS:%.c=$(BUILD_DIR)/%.o)
BONUS_OBJS  = $(BONUS_SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS        = $(OBJS:.o=.d) $(BONUS_OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS) Makefile
	@$(AR) $(ARFLAGS) $(NAME) $(OBJS)

bonus: $(OBJS) $(BONUS_OBJS)
	@$(AR) $(ARFLAGS) $(NAME) $(OBJS) $(BONUS_OBJS)

$(BUILD_DIR)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(DEPFLAGS) -I. -c $< -o $@

clean:
	@$(RM) -r $(BUILD_DIR)

fclean: clean
	@$(RM) $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re bonus
