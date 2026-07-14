# ************************************************************************** #
#                                                                              #
#                                                        :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                    +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>         +#+  +:+       +#+         #
#                                                +#+#+#+#+#+   +#+            #
#    Created: 2026/05/11 14:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/05/11 14:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# ************************************************************************** #

# =============================================================================
#  minishell Makefile
# =============================================================================
#
# Builds a single executable `minishell` from three layers:
#   1. libft         — pure helper library (sub-Makefile in libft/)
#   2. ft_printf     — printf-clone library (sub-Makefile in ft_printf/)
#   3. minishell     — the shell itself (this Makefile)
#
# Build order is enforced by Make's prerequisite chain: $(NAME) depends on
# $(LIBFT) and $(PRINTF), which are produced by recursive `$(MAKE) -C` calls
# into their own directories. The order matters because ft_printf calls into
# libft (e.g. ft_strlen), so when we link minishell we must list
# $(PRINTF) BEFORE $(LIBFT) on the command line — the linker resolves
# symbols left-to-right, so unresolved references in ft_printf.a have to be
# satisfied by archives that come after it.
#
# Per-file compilation is sped up via `-MMD -MP` dependency generation: each
# .o file gets a sibling .d file listing every header that .c included, so a
# touched header forces only the .c files that actually use it to recompile.
# Without that, every header change rebuilds the whole project.
#
# Norm compliance: invoked via `make norm`. The recipe filters out the noisy
# "Setting locale" line norminette prints first, then greps for any line
# starting with "Error" or ending in ": Error!" — the two forms norminette
# uses for hard failures. A clean run prints "norm clean" in green.
#
# Coloured output: ANSI escapes are written via $(GREEN)/$(CYAN)/$(YELLOW)
# variables and a $(RESET) terminator. The `@` prefix on recipe lines
# silences make's default echoing of the command, leaving only the
# printf-formatted status line visible.
# =============================================================================

# -----------------------------------------------------------------------------
#  Output binary name. Used in the linking rule and the clean target.
# -----------------------------------------------------------------------------
NAME		= minishell

# -----------------------------------------------------------------------------
#  Sub-library locations. Each directory has its own Makefile that produces
#  the .a archive named here. The minishell linking rule depends on both.
# -----------------------------------------------------------------------------
LIBFT_DIR	= libft
PRINTF_DIR	= ft_printf
LIBFT		= $(LIBFT_DIR)/libft.a
PRINTF		= $(PRINTF_DIR)/ft_printf.a

# -----------------------------------------------------------------------------
#  Toolchain configuration.
#    CC       — compiler driver. cc resolves to gcc or clang based on system.
#    CFLAGS   — warnings AS errors. Required by the 42 subject.
#    DEPFLAGS — dependency-file generation. -MMD emits a .d file alongside
#               each .o; -MP adds phony targets for headers so deleting a
#               header doesn't break the build.
#    INCLUDES — -I. for minishell.h at project root, plus the two sub-libs.
# -----------------------------------------------------------------------------
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
DEPFLAGS	= -MMD -MP
INCLUDES	= -I. -I$(LIBFT_DIR) -I$(PRINTF_DIR)

# -----------------------------------------------------------------------------
#  External library: GNU readline, the only allowed external besides libc.
#  Linked LAST so its symbols (readline, rl_*, add_history) resolve correctly
#  against our object files that reference them.
# -----------------------------------------------------------------------------
READLINE_LIB	= -lreadline

# -----------------------------------------------------------------------------
#  Source-tree layout.
#    SRC_DIR    — root of project source files, organized by responsibility.
#    BUILD_DIR  — object files mirror the SRC_DIR layout (e.g.
#                 srcs/core/main.c -> build/srcs/core/main.o), keeping the
#                 source tree clean and making `make clean` a single
#                 `rm -rf build` call.
# -----------------------------------------------------------------------------
SRC_DIR		= srcs
BUILD_DIR	= build

# -----------------------------------------------------------------------------
#  Source list, grouped by subsystem. Order does NOT matter for the linker
#  here (it does for sub-libs above), but grouping makes diffs and reviews
#  easier. Each group corresponds to a directory under srcs/.
# -----------------------------------------------------------------------------
SRCS		= $(SRC_DIR)/core/main.c \
			  $(SRC_DIR)/core/shell_loop.c \
			  $(SRC_DIR)/signals/signals_interactive.c \
			  $(SRC_DIR)/signals/signals_heredoc.c \
			  $(SRC_DIR)/env/env_init.c \
			  $(SRC_DIR)/env/env_get.c \
			  $(SRC_DIR)/env/env_set.c \
			  $(SRC_DIR)/env/env_unset.c \
			  $(SRC_DIR)/env/env_to_array.c \
			  $(SRC_DIR)/error/error_print.c \
			  $(SRC_DIR)/builtins/builtin_pwd.c \
			  $(SRC_DIR)/builtins/builtin_env.c \
			  $(SRC_DIR)/builtins/builtin_echo.c \
			  $(SRC_DIR)/builtins/builtin_cd.c \
			  $(SRC_DIR)/builtins/builtin_export.c \
			  $(SRC_DIR)/builtins/builtin_export_print.c \
			  $(SRC_DIR)/builtins/builtin_unset.c \
			  $(SRC_DIR)/builtins/builtin_exit.c \
			  $(SRC_DIR)/lexer/lexer.c \
			  $(SRC_DIR)/lexer/lexer_operators.c \
			  $(SRC_DIR)/lexer/lexer_word.c \
			  $(SRC_DIR)/lexer/token_utils.c \
			  $(SRC_DIR)/parser/parser.c \
			  $(SRC_DIR)/parser/parser_command.c \
			  $(SRC_DIR)/parser/parser_syntax.c \
			  $(SRC_DIR)/parser/parser_utils.c \
			  $(SRC_DIR)/expander/expander.c \
			  $(SRC_DIR)/expander/expand_var.c \
			  $(SRC_DIR)/expander/expand_dollar.c \
			  $(SRC_DIR)/expander/expand_quotes.c \
			  $(SRC_DIR)/expander/expand_fields.c \
			  $(SRC_DIR)/expander/expand_rebuild.c \
			  $(SRC_DIR)/executor/executor.c \
			  $(SRC_DIR)/executor/executor_dispatch.c \
			  $(SRC_DIR)/executor/executor_path.c \
			  $(SRC_DIR)/executor/executor_external.c \
			  $(SRC_DIR)/executor/executor_heredoc.c \
			  $(SRC_DIR)/executor/executor_heredoc_read.c \
			  $(SRC_DIR)/executor/executor_pipeline.c \
			  $(SRC_DIR)/executor/executor_redir.c

# -----------------------------------------------------------------------------
#  Bonus sources. Same layout as mandatory but under srcs_bonus/ and with
#  the _bonus.c suffix on each filename. Seven additional files relative
#  to mandatory provide the tree parser, wildcard machinery, and tree
#  executor:
#
#     parser/parser_node_bonus.c        t_node lifecycle
#     parser/parser_tree_bonus.c        recursive-descent expression parser
#     parser/parser_syntax_check_bonus.c   bonus-aware validation walk
#     expander/expand_wildcard_bonus.c     pattern match + cwd glob
#     expander/expand_wildcard_argv_bonus.c    argv-rebuild after globbing
#     executor/executor_node_bonus.c    execute_node (AND/OR short-circuit)
# -----------------------------------------------------------------------------
BONUS_SRC_DIR	= srcs_bonus
BONUS_SRCS		= $(BONUS_SRC_DIR)/core/main_bonus.c \
				  $(BONUS_SRC_DIR)/core/shell_loop_bonus.c \
				  $(BONUS_SRC_DIR)/signals/signals_interactive_bonus.c \
				  $(BONUS_SRC_DIR)/signals/signals_heredoc_bonus.c \
				  $(BONUS_SRC_DIR)/env/env_init_bonus.c \
				  $(BONUS_SRC_DIR)/env/env_get_bonus.c \
				  $(BONUS_SRC_DIR)/env/env_set_bonus.c \
				  $(BONUS_SRC_DIR)/env/env_unset_bonus.c \
				  $(BONUS_SRC_DIR)/env/env_to_array_bonus.c \
				  $(BONUS_SRC_DIR)/error/error_print_bonus.c \
				  $(BONUS_SRC_DIR)/builtins/builtin_pwd_bonus.c \
				  $(BONUS_SRC_DIR)/builtins/builtin_env_bonus.c \
				  $(BONUS_SRC_DIR)/builtins/builtin_echo_bonus.c \
				  $(BONUS_SRC_DIR)/builtins/builtin_cd_bonus.c \
				  $(BONUS_SRC_DIR)/builtins/builtin_export_bonus.c \
				  $(BONUS_SRC_DIR)/builtins/builtin_export_print_bonus.c \
				  $(BONUS_SRC_DIR)/builtins/builtin_unset_bonus.c \
				  $(BONUS_SRC_DIR)/builtins/builtin_exit_bonus.c \
				  $(BONUS_SRC_DIR)/lexer/lexer_bonus.c \
				  $(BONUS_SRC_DIR)/lexer/lexer_operators_bonus.c \
				  $(BONUS_SRC_DIR)/lexer/lexer_word_bonus.c \
				  $(BONUS_SRC_DIR)/lexer/token_utils_bonus.c \
				  $(BONUS_SRC_DIR)/parser/parser_bonus.c \
				  $(BONUS_SRC_DIR)/parser/parser_command_bonus.c \
				  $(BONUS_SRC_DIR)/parser/parser_syntax_bonus.c \
				  $(BONUS_SRC_DIR)/parser/parser_syntax_check_bonus.c \
				  $(BONUS_SRC_DIR)/parser/parser_node_bonus.c \
				  $(BONUS_SRC_DIR)/parser/parser_tree_bonus.c \
				  $(BONUS_SRC_DIR)/parser/parser_utils_bonus.c \
				  $(BONUS_SRC_DIR)/expander/expander_bonus.c \
				  $(BONUS_SRC_DIR)/expander/expand_var_bonus.c \
				  $(BONUS_SRC_DIR)/expander/expand_dollar_bonus.c \
				  $(BONUS_SRC_DIR)/expander/expand_quotes_bonus.c \
				  $(BONUS_SRC_DIR)/expander/expand_wildcard_bonus.c \
				  $(BONUS_SRC_DIR)/expander/expand_wildcard_argv_bonus.c \
				  $(BONUS_SRC_DIR)/expander/expand_split_bonus.c \
				  $(BONUS_SRC_DIR)/expander/expand_redir_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_dispatch_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_node_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_path_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_external_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_heredoc_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_heredoc_read_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_pipeline_bonus.c \
				  $(BONUS_SRC_DIR)/executor/executor_redir_bonus.c

# -----------------------------------------------------------------------------
#  Derived lists.
#    OBJS — substitution reference: each %.c becomes $(BUILD_DIR)/%.o,
#           preserving the directory structure under build/. Make's
#           substitution-reference syntax is `$(VAR:pattern=replacement)`.
#    DEPS — corresponding .d files (one per .o), included at the bottom
#           of this Makefile via -include so the dep tracking is in effect.
# -----------------------------------------------------------------------------
OBJS		= $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS		= $(OBJS:.o=.d)
BONUS_OBJS	= $(BONUS_SRCS:%.c=$(BUILD_DIR)/%.o)
BONUS_DEPS	= $(BONUS_OBJS:.o=.d)

# -----------------------------------------------------------------------------
#  ANSI escape codes for coloured status messages. Embedded directly as
#  variables so they're cheap to use (no shell subshell needed). \033 is
#  the octal for ESC (0x1b). The sequences are standard SGR (Select
#  Graphic Rendition) codes:
#     32 = green, 33 = yellow, 36 = cyan, 0 = reset to default.
# -----------------------------------------------------------------------------
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
CYAN		= \033[0;36m
RESET		= \033[0m

# -----------------------------------------------------------------------------
#  Default target. `make` with no arguments runs `make all`, which depends on
#  $(NAME) — the final binary. Listed first in the file so it wins.
# -----------------------------------------------------------------------------
all: $(NAME)

# -----------------------------------------------------------------------------
#  Sub-library build rules. Each delegates to the sub-Makefile via
#  recursive make. --no-print-directory suppresses the "Entering directory
#  ..." noise that recursive make prints by default.
#
#  $(PRINTF) explicitly depends on $(LIBFT) — even though ft_printf's own
#  Makefile doesn't know about libft, this ordering ensures libft is built
#  first in case a future ft_printf file ever wants to #include libft.h.
# -----------------------------------------------------------------------------
$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

$(PRINTF): $(LIBFT)
	@$(MAKE) -C $(PRINTF_DIR) --no-print-directory

# -----------------------------------------------------------------------------
#  Final link step. Order of arguments:
#    $(OBJS)        — our compiled minishell .o files
#    $(PRINTF)      — ft_printf archive (uses libft, so comes BEFORE libft)
#    $(LIBFT)       — libft archive
#    $(READLINE_LIB) — readline, always last (uses everything before it)
#
#  $@ expands to the target name ($(NAME) = minishell here).
# -----------------------------------------------------------------------------
$(NAME): $(LIBFT) $(PRINTF) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(PRINTF) $(LIBFT) $(READLINE_LIB) -o $@
	@printf "$(GREEN)[minishell]$(RESET) $@ ready\n"

# -----------------------------------------------------------------------------
#  bonus — build the SAME minishell binary, but from srcs_bonus/. Includes
#  &&, ||, parenthesis grouping, and wildcard (*) expansion. After this
#  the existing `minishell` is overwritten with the bonus build.
#
#  The recipe is a separate rule, not a separate target binary name —
#  the subject specifies the binary should be `minishell`, so both
#  mandatory and bonus produce that name. Switching between modes
#  recompiles the relevant object set; the link step always uses the
#  current rule's objects.
# -----------------------------------------------------------------------------
bonus: $(LIBFT) $(PRINTF) $(BONUS_OBJS)
	@$(CC) $(CFLAGS) $(BONUS_OBJS) $(PRINTF) $(LIBFT) $(READLINE_LIB) -o $(NAME)
	@printf "$(GREEN)[minishell]$(RESET) $(NAME) (bonus) ready\n"

# -----------------------------------------------------------------------------
#  Per-file compilation rule. The pattern $(BUILD_DIR)/%.o : %.c matches
#  every .o we want to produce against the .c file with the same path
#  (minus the build/ prefix). mkdir -p creates the parent directory in
#  build/ if it doesn't exist — needed because we mirror the srcs/ tree
#  shape under build/, not flatten it.
#
#  $< is the first prerequisite (the .c file); $@ is the target (.o file).
# -----------------------------------------------------------------------------
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@printf "$(CYAN)[minishell]$(RESET) compiling %s\n" "$<"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@

# -----------------------------------------------------------------------------
#  clean — remove intermediate object/dep files. Also delegates clean to
#  both sub-libraries so they don't leave their own .o files behind.
#  Removes the entire build/ tree in one rm — keeps clean fast and
#  guarantees no stray files survive even if we add new subdirs later.
# -----------------------------------------------------------------------------
clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@$(MAKE) -C $(PRINTF_DIR) clean --no-print-directory
	@rm -rf $(BUILD_DIR)
	@printf "$(YELLOW)[minishell]$(RESET) build artifacts removed\n"

# -----------------------------------------------------------------------------
#  fclean — full clean, including the final binary and sub-library archives.
#  Depends on clean to avoid duplicating the intermediate-removal logic.
# -----------------------------------------------------------------------------
fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@$(MAKE) -C $(PRINTF_DIR) fclean --no-print-directory
	@rm -f $(NAME)
	@printf "$(YELLOW)[minishell]$(RESET) $(NAME) removed\n"

# -----------------------------------------------------------------------------
#  re — full rebuild. fclean then all. The 42 subject requires this target.
# -----------------------------------------------------------------------------
re: fclean all

# -----------------------------------------------------------------------------
#  norm — run norminette over the whole source tree. The recipe is wrapped
#  in a shell-level if/else so we can:
#    1. Capture norminette's full output to a variable (so we can both
#       display and grep it without running it twice).
#    2. Filter out the harmless "Setting locale" prefix it always emits.
#    3. Detect failures by grepping for any "Error" line — norminette
#       reports failures with either "Error: ..." or "<file>: Error!".
#    4. Print a coloured pass/fail line.
#
#  The trailing backslashes continue the recipe line into one shell
#  invocation; if they were missing each line would run in its own subshell
#  and the variable assignment would be lost.
# -----------------------------------------------------------------------------
norm:
	@output=$$(norminette $(SRC_DIR) $(BONUS_SRC_DIR) $(wildcard *.h) 2>&1); \
	echo "$$output" | grep -v "^Setting locale" || true; \
	if echo "$$output" | grep -qE "^Error|: Error!"; then \
		printf "$(YELLOW)[minishell]$(RESET) norm errors found\n"; \
		exit 1; \
	else \
		printf "$(GREEN)[minishell]$(RESET) norm clean\n"; \
	fi

# -----------------------------------------------------------------------------
#  Pull in the auto-generated header-dependency files. The leading dash
#  tells make to ignore the include if a .d file doesn't exist yet (it
#  won't, before the first build). Without this line, header changes
#  wouldn't trigger recompilation.
# -----------------------------------------------------------------------------
-include $(DEPS)
-include $(BONUS_DEPS)

# -----------------------------------------------------------------------------
#  .PHONY — declare targets that don't produce a file with that name.
# -----------------------------------------------------------------------------
.PHONY: all clean fclean re norm bonus
