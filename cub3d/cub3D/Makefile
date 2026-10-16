# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::     #
#    Makefile                                           :+:      :+:    :+:     #
#                                                     +:+ +:+         +:+       #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+          #
#                                                 +#+#+#+#+#+   +#+             #
#    Created: 2026/06/13 00:00:00 by nlouis-a          #+#    #+#               #
#    Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr         #
#                                                                              #
# **************************************************************************** #

# =============================================================================
#  cub3D Makefile
# =============================================================================
#
#  Two binaries from the same libft + minilibx:
#    cub3D        — mandatory raycaster        (srcs/,        `make`)
#    cub3D_bonus  — minimap/doors/mouse-look   (srcs_bonus/,  `make bonus`)
#
#  Object files mirror the source tree under build/ (e.g. srcs/render/draw.c
#  -> build/srcs/render/draw.o), so `make clean` is one `rm -rf build`. Header
#  dependencies are tracked automatically with -MMD -MP: each .o gets a sibling
#  .d listing the headers it included, so touching cub3d.h recompiles only the
#  files that use it.
#
#  Terminal output is kept clean: every recipe line is `@`-silenced and prints
#  its own coloured "[cub3D] ..." status line instead of echoing the full
#  compiler command. Recursive sub-makes use --no-print-directory.
# =============================================================================

NAME		= cub3D
NAME_BONUS	= cub3D_bonus

# ----- toolchain -------------------------------------------------------------
CC			= cc
CFLAGS = -std=c17 -Wall -Wextra -Werror -g3
DEPFLAGS	= -MMD -MP

# ----- libraries -------------------------------------------------------------
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a
MLX_DIR		= minilibx
MLX			= $(MLX_DIR)/libmlx.a
MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
LIBFT_DEPS	= $(wildcard $(LIBFT_DIR)/*.c $(LIBFT_DIR)/*.h) \
			  $(LIBFT_DIR)/Makefile
MLX_DEPS	= $(wildcard $(MLX_DIR)/*.c $(MLX_DIR)/*.h) \
			  $(MLX_DIR)/Makefile $(MLX_DIR)/Makefile.mk $(MLX_DIR)/configure

INCLUDES	= -Iincludes -I$(LIBFT_DIR) -I$(MLX_DIR)

# ----- build tree ------------------------------------------------------------
BUILD_DIR	= build

# ----- mandatory sources -----------------------------------------------------
SRCS		= srcs/main.c \
			  srcs/init/init.c \
			  srcs/render/render.c \
			  srcs/render/raycast.c \
			  srcs/render/draw.c \
			  srcs/init/textures.c \
			  srcs/parse/parse.c \
			  srcs/parse/parse_elements.c \
			  srcs/parse/parse_color.c \
			  srcs/parse/parse_map.c \
			  srcs/parse/parse_validate.c \
			  srcs/parse/parse_player.c \
			  srcs/parse/parse_utils.c \
			  srcs/events/events.c \
			  srcs/cleanup/cleanup.c \
			  srcs/cleanup/error.c

# ----- bonus sources ---------------------------------------------------------
SRCS_BONUS	= srcs_bonus/main_bonus.c \
			  srcs_bonus/init/init_bonus.c \
			  srcs_bonus/init/textures_bonus.c \
			  srcs_bonus/render/render_bonus.c \
			  srcs_bonus/render/raycast_bonus.c \
			  srcs_bonus/render/draw_bonus.c \
			  srcs_bonus/render/door_bonus.c \
			  srcs_bonus/render/minimap_bonus.c \
			  srcs_bonus/parse/parse_bonus.c \
			  srcs_bonus/parse/parse_elements_bonus.c \
			  srcs_bonus/parse/parse_color_bonus.c \
			  srcs_bonus/parse/parse_map_bonus.c \
			  srcs_bonus/parse/parse_validate_bonus.c \
			  srcs_bonus/parse/parse_player_bonus.c \
			  srcs_bonus/parse/parse_utils_bonus.c \
			  srcs_bonus/events/events_bonus.c \
			  srcs_bonus/events/mouse_bonus.c \
			  srcs_bonus/events/doors_bonus.c \
			  srcs_bonus/cleanup/cleanup_bonus.c \
			  srcs_bonus/cleanup/error_bonus.c

# ----- derived lists ---------------------------------------------------------
OBJS		= $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS		= $(OBJS:.o=.d)
OBJS_BONUS	= $(SRCS_BONUS:%.c=$(BUILD_DIR)/%.o)
DEPS_BONUS	= $(OBJS_BONUS:.o=.d)

# ----- coloured status output ------------------------------------------------
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
CYAN		= \033[0;36m
RESET		= \033[0m

# ----- rules -----------------------------------------------------------------
all: $(NAME)

bonus: $(NAME_BONUS)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)
	@printf "$(GREEN)[cub3D]$(RESET) $(NAME) ready\n"

$(NAME_BONUS): $(LIBFT) $(MLX) $(OBJS_BONUS)
	@$(CC) $(CFLAGS) $(OBJS_BONUS) $(LIBFT) $(MLX_FLAGS) -o $(NAME_BONUS)
	@printf "$(GREEN)[cub3D]$(RESET) $(NAME_BONUS) (bonus) ready\n"

$(LIBFT): $(LIBFT_DEPS)
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

$(MLX): $(MLX_DEPS)
	@$(MAKE) -C $(MLX_DIR) library --no-print-directory

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@printf "$(CYAN)[cub3D]$(RESET) compiling %s\n" "$<"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@$(MAKE) -C $(MLX_DIR) clean --no-print-directory
	@rm -rf $(BUILD_DIR)
	@printf "$(YELLOW)[cub3D]$(RESET) build artifacts removed\n"

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@rm -f $(NAME) $(NAME_BONUS)
	@printf "$(YELLOW)[cub3D]$(RESET) $(NAME) + $(NAME_BONUS) removed\n"

re:
	@$(MAKE) fclean --no-print-directory
	@$(MAKE) all --no-print-directory

norm:
	@norminette srcs srcs_bonus includes libft
	@printf "$(GREEN)[cub3D]$(RESET) norm clean\n"

test: all bonus
	@python3 tests/regression.py

-include $(DEPS)
-include $(DEPS_BONUS)

.PHONY: all bonus clean fclean re norm test
