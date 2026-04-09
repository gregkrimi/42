NAME	=	minishell
CC		=	cc
CFLAGS	=	-Wall -Wextra -I includes -I src/libft
SRCS	=	src/main.c \
			src/lexer/lexer.c \
			src/utils/utils.c
OBJS	=	$(SRCS:.c=.o)
LIBFT	=	src/libft/libft.a

all:		$(NAME)

$(NAME):	$(LIBFT) $(OBJS)
			$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -lreadline -o $(NAME)

$(LIBFT):
			make -C src/libft	

%.o:		%.c
			$(CC) $(CFLAGS) -c $< -o $@

clean:
			rm -f $(OBJS)
			make -C src/libft clean

fclean:		clean
			rm -f $(NAME)
			make -C src/libft fclean

re:			fclean all

.PHONY:		all	clean fclean re