NAME	=	minishell
CC		=	cc
CFLAGS	=	-Wall -Wextra -Werror -I includes -I src/libft
SRCS	=	src/main.c \
			src/lexer/lexer.c \
			src/utils/utils.c \
			src/parser/parser.c \
			src/parser/parser_core.c \
			src/parser/parser_pipe.c \
			src/parser/parser_redir.c \
			src/executor/executor_builtin.c \
			src/executor/executor_builtin_helpers.c \
			src/executor/executor_empty.c \
			src/executor/executor_heredoc.c \
			src/executor/executor_heredoc_writer.c \
			src/executor/executor_path.c \
			src/executor/executor_pipe_child.c \
			src/executor/executor_pipes.c \
			src/executor/executor_redir_parent.c \
			src/executor/executor_redirections.c \
			src/executor/executor_single.c \
			src/builtins/builtins.c \
			src/builtins/builtins_cd.c \
			src/builtins/builtins_echo.c \
			src/builtins/builtins_env_helpers.c \
			src/builtins/builtins_export.c \
			src/builtins/builtins_export_print.c \
			src/builtins/builtins_unset.c \
			src/expander/expander.c \
			src/expander/expander_arg.c \
			src/expander/expander_cmd.c \
			src/expander/expander_dollar.c \
			src/expander/expander_heredoc.c \
			src/expander/expander_quotes.c \
			src/expander/expander_redirs.c \
			src/expander/expander_vars.c \
			src/signals/signals.c \
			src/free/free.c \
			src/executor/executor_redir_input.c \
			src/executor/executor_status.c

OBJS	=	$(SRCS:.c=.o)
LIBFT	=	src/libft/libft.a

all:		$(NAME)

$(NAME):	$(LIBFT) $(OBJS)
			$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -lreadline -o $(NAME)

$(LIBFT):
			make -C src/libft

%.o:		%.c includes/minishell.h
			$(CC) $(CFLAGS) -c $< -o $@

clean:
			rm -f $(OBJS)
			make -C src/libft clean

fclean:		clean
			rm -f $(NAME)
			make -C src/libft fclean

re:			fclean all

.PHONY:		all	clean fclean re
