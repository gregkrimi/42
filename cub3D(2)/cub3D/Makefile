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
#  -> build/srcs/render/draw.o), so the project's own objects go with one
#  `rm -rf build` (`make clean` also runs libft's clean). Header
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
CFLAGS		= -Wall -Wextra -Werror -std=gnu17
DEPFLAGS	= -MMD -MP

# ----- libraries -------------------------------------------------------------
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a
MLX_DIR		= minilibx
MLX			= $(MLX_DIR)/libmlx.a
MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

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
			  srcs/init/xpm_read.c \
			  srcs/init/xpm_check.c \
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
			  srcs_bonus/init/xpm_read_bonus.c \
			  srcs_bonus/init/xpm_check_bonus.c \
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

#  libft is asked on EVERY build whether it is current, because a rule with no
#  prerequisites is never re-run once libft.a exists: an edited libft source
#  used to leave cub3D linked against the stale archive. `make -q` answers
#  silently; only a stale archive runs the real sub-make. When nothing changed
#  libft.a keeps its mtime, so neither binary relinks -- a second `make` prints
#  nothing, which is the no-relink result.
$(LIBFT): FORCE
	@$(MAKE) -C $(LIBFT_DIR) -q --no-print-directory 2>/dev/null \
		|| $(MAKE) -C $(LIBFT_DIR) --no-print-directory

FORCE:

#  Only the LIBRARY is built. MiniLibX's own `configure` also builds its test
#  program, which links -lbsd, and runs under `set -e`: on a machine without
#  libbsd-dev the first `make` failed after libmlx.a was already built, with
#  the reason hidden by a >/dev/null 2>&1. Makefile.mk builds just libmlx.a;
#  INC= fills the X11 include path configure would have found (/usr/include on
#  Linux). The output is captured, not discarded: silent on success (MiniLibX's
#  own sources emit a -Wunused-result warning that is not ours to fix and would
#  read as if cub3D built with warnings), printed in full if the build fails.
#  MiniLibX's legacy function declarations require C17: pass the standard via
#  IFLAGS because its Makefile does not inherit this project's CFLAGS.
$(MLX):
	@out=$$($(MAKE) -C $(MLX_DIR) -f Makefile.mk INC=/usr/include \
		IFLAGS=-std=gnu17 --no-print-directory 2>&1) \
		|| { printf '%s\n' "$$out"; exit 1; }

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@printf "$(CYAN)[cub3D]$(RESET) compiling %s\n" "$<"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@rm -rf $(BUILD_DIR)
	@printf "$(YELLOW)[cub3D]$(RESET) build artifacts removed\n"

#  fclean also runs MiniLibX's own clean: its objects and libmlx.a are built by
#  this Makefile, so they are build output too. They are git-ignored, which is
#  why they used to survive unnoticed — `git status` looked clean while
#  minilibx/obj/ was still there. The next `make` rebuilds the library.
fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@$(MAKE) -C $(MLX_DIR) -f Makefile.mk clean --no-print-directory \
		>/dev/null 2>&1 || true
	@rm -f $(NAME) $(NAME_BONUS)
	@printf "$(YELLOW)[cub3D]$(RESET) $(NAME) + $(NAME_BONUS) removed\n"

re: fclean all

norm:
	@output=$$(norminette srcs srcs_bonus includes libft 2>&1); \
	status=$$?; \
	echo "$$output" | grep -v "^Setting locale" || true; \
	if [ $$status -ne 0 ] || echo "$$output" | grep -qE "^Error|: Error!"; then \
		printf "$(YELLOW)[cub3D]$(RESET) norm errors found\n"; \
		exit 1; \
	else \
		printf "$(GREEN)[cub3D]$(RESET) norm clean\n"; \
	fi

-include $(DEPS)
-include $(DEPS_BONUS)

.PHONY: all bonus clean fclean re norm FORCE
