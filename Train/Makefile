NAME		=	fvar
CFLAGS		=	-Wall -Wextra -Werror
CC			=	cc
LIBFT		=	libft/libft.a
SRCS		=	TrainVar.c
OBJS		=	$(SRCS:.c=.o)
INCLUDES	=	-I./libft

all:		$(LIBFT) $(NAME)

run:		$(LIBFT) $(NAME)
			./$(NAME)

$(NAME):	$(OBJS)
			$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
			make -C libft

%.o:		%.c
			$(CC) $(CFLAGS) $(INCLUDES) $< -c -o $@

clean:
			rm -f $(OBJS)

fclean:		clean
			rm -f $(NAME)
			make -C libft fclean

re:			fclean all

gdb:		CFLAGS += -g3
gdb:		re
			gdb ./$(NAME)

.PHONY: all run clean fclean re gdb