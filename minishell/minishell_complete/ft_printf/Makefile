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
NAME		= ft_printf.a

# ---- dependencies ------------------------------------------------------------
# This library uses libft's public header. It does NOT link against
# libft.a directly — projects that link ft_printf.a will also link
# libft.a. We just need libft.h on the include path so the .c files
# compile.
LIBFT_DIR	= ../libft
LIBFT		= $(LIBFT_DIR)/libft.a

# ---- toolchain ---------------------------------------------------------------
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
DEPFLAGS	= -MMD -MP
INCLUDES	= -I. -I$(LIBFT_DIR)

AR			= ar
ARFLAGS		= rcs

# ---- folders -----------------------------------------------------------------
SRC_DIR		= srcs
BUILD_DIR	= build

# ---- sources -----------------------------------------------------------------
# ft_printf.c is the public entry point; the rest live in srcs/.
SRCS		= ft_printf.c \
			  srcs/ft_printf_bonus_char.c \
			  srcs/ft_printf_bonus_dispatch.c \
			  srcs/ft_printf_bonus_hex_ptr.c \
			  srcs/ft_printf_bonus_num.c \
			  srcs/ft_printf_bonus_parse.c \
			  srcs/ft_printf_bonus_signed.c \
			  srcs/ft_printf_bonus_str.c \
			  srcs/ft_printf_bonus_utils.c

OBJS		= $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS		= $(OBJS:.o=.d)

# ---- pretty output -----------------------------------------------------------
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
CYAN		= \033[0;36m
RESET		= \033[0m

# ---- rules -------------------------------------------------------------------
all: $(LIBFT) $(NAME)

# Build libft first if needed. Sub-make never recursively re-checks
# something already up-to-date, so this is fast.
$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

$(NAME): $(OBJS)
	@$(AR) $(ARFLAGS) $@ $(OBJS)
	@printf "$(GREEN)[ft_printf]$(RESET) $@ ready\n"

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	@printf "$(CYAN)[ft_printf]$(RESET) compiling %s\n" "$<"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

clean:
	@rm -rf $(BUILD_DIR)
	@printf "$(YELLOW)[ft_printf]$(RESET) build artifacts removed\n"

fclean: clean
	@rm -f $(NAME)
	@printf "$(YELLOW)[ft_printf]$(RESET) $(NAME) removed\n"

# fclean does NOT recurse into libft. Each library cleans only itself.
# Use `make fclean -C ../libft` separately if you want to nuke libft too.

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
