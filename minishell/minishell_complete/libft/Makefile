# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/05 12:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/05/05 12:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ---- output ------------------------------------------------------------------
NAME		= libft.a

# ---- toolchain ---------------------------------------------------------------
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
# -MMD -MP makes the compiler emit .d files next to each .o.
# Those .d files contain the per-source header dependencies, so editing
# libft.h (or any header) only rebuilds the .c files that actually
# include it. No bookkeeping for us.
DEPFLAGS	= -MMD -MP
INCLUDES	= -I.

AR			= ar
ARFLAGS		= rcs

# ---- folders -----------------------------------------------------------------
SRC_DIR		= srcs
BUILD_DIR	= build

# ---- sources, grouped by category --------------------------------------------
SRCS_CHAR	= char/ft_isalnum.c \
			  char/ft_isalpha.c \
			  char/ft_isascii.c \
			  char/ft_isdigit.c \
			  char/ft_isprint.c \
			  char/ft_tolower.c \
			  char/ft_toupper.c

SRCS_STR	= string/ft_strchomp.c \
			  string/ft_strchr.c \
			  string/ft_strdup.c \
			  string/ft_striteri.c \
			  string/ft_strjoin.c \
			  string/ft_strjoin_free.c \
			  string/ft_strlcat.c \
			  string/ft_strlcpy.c \
			  string/ft_strlen.c \
			  string/ft_strmapi.c \
			  string/ft_strncmp.c \
			  string/ft_strnstr.c \
			  string/ft_strrchr.c \
			  string/ft_strtrim.c \
			  string/ft_str_isnumeric.c \
			  string/ft_substr.c \
			  string/ft_split.c \
			  string/ft_free_split.c

SRCS_MEM	= memory/ft_bzero.c \
			  memory/ft_calloc.c \
			  memory/ft_memchr.c \
			  memory/ft_memcmp.c \
			  memory/ft_memcpy.c \
			  memory/ft_memmove.c \
			  memory/ft_memset.c

SRCS_NUM	= number/ft_abs.c \
			  number/ft_atoi.c \
			  number/ft_atol.c \
			  number/ft_itoa.c \
			  number/ft_max.c \
			  number/ft_min.c \
			  number/ft_sort_int_tab.c \
			  number/ft_swap_int.c

SRCS_IO		= io/ft_putchar_fd.c \
			  io/ft_putendl_fd.c \
			  io/ft_putnbr_fd.c \
			  io/ft_putstr_fd.c

SRCS_ENV	= env/ft_getenv.c

# bonus sources: linked-list helpers, only built with `make bonus`
SRCS_LST	= list_bonus/ft_lstadd_back_bonus.c \
			  list_bonus/ft_lstadd_front_bonus.c \
			  list_bonus/ft_lstclear_bonus.c \
			  list_bonus/ft_lstdelone_bonus.c \
			  list_bonus/ft_lstiter_bonus.c \
			  list_bonus/ft_lstlast_bonus.c \
			  list_bonus/ft_lstmap_bonus.c \
			  list_bonus/ft_lstnew_bonus.c \
			  list_bonus/ft_lstsize_bonus.c

SRCS		= $(SRCS_CHAR) $(SRCS_STR) $(SRCS_MEM) $(SRCS_NUM) \
			  $(SRCS_IO) $(SRCS_ENV) $(SRCS_LST)

# ---- objects + deps (parallel to SRCS, under BUILD_DIR) ----------------------
OBJS		= $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS		= $(OBJS:.o=.d)

# ---- pretty output -----------------------------------------------------------
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
CYAN		= \033[0;36m
RESET		= \033[0m

# ---- rules -------------------------------------------------------------------
all: $(NAME)

$(NAME): $(OBJS)
	@$(AR) $(ARFLAGS) $@ $(OBJS)
	@printf "$(GREEN)[libft]$(RESET) $@ ready\n"

# Pattern rule: any .o under build/ is built from the matching .c under srcs/.
# The | (order-only prereq) ensures the directory exists before compiling
# but doesn't trigger a rebuild every time the dir's mtime changes.
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	@printf "$(CYAN)[libft]$(RESET) compiling %s\n" "$<"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

clean:
	@rm -rf $(BUILD_DIR)
	@printf "$(YELLOW)[libft]$(RESET) build artifacts removed\n"

fclean: clean
	@rm -f $(NAME)
	@printf "$(YELLOW)[libft]$(RESET) $(NAME) removed\n"

re: fclean all

# Pull in the per-source header dependency files. The leading `-` tells
# make to ignore the missing-file error on the first build (when no .d
# files exist yet).
-include $(DEPS)

.PHONY: all clean fclean re
