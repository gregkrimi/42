NAME			=	gnl_test
SRCS			=	get_next_line.c \
					get_next_line_utils.c main.c
OBJS			=	$(SRCS:.c=.o)
CFLAGS			= -Wall -Wextra -Werror
CC				=	cc

all:	$(NAME)
		
run:	$(NAME)
		./$(NAME)

$(NAME):	$(OBJS)
			$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o:	%.c
		$(CC) $(CFLAGS) -D BUFFER_SIZE=42 -c $< -o $@

clean:	
		rm -f $(OBJS)

fclean:	clean
		rm -f $(NAME)

re:		fclean all

gdb:	CFLAGS += -g3
gdb:	re
		gdb ./$(NAME)

.PHONY: all clean fclean re gdb