NAME	=	minishell
CC		=	cc
CFLAGS	=	-Wall -Wextra -Werror -I includes -I src/libft
SRCS	=	src/main.c \
			src/lexer/lexer.c \
			src/utils/utils.c \
			src/parser/parser.c \
			src/executor/executor.c \
			src/builtins/builtins.c \
			src/expander/expander.c \
			src/signals/signals.c \
			src/free/free.c \
			src/executor/executor2.c \
			src/executor/executor3.c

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
