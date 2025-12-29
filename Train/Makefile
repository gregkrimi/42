NAME 	=	get_next_line
SRCS	=	get_next_line.c main.c
CFLAGS	=	-Wall -Wextra -Werror 
CC		=	cc
OBJS	=	$(SRCS:.c=.o)



all:		$(NAME)
		

$(NAME):	$(OBJS)
			$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

run:		$(NAME)
			./$(NAME)

%.o:	 	%.c get_next_line.h
			$(CC) $(CFLAGS) -c $< -o $@

clean:
			rm -f $(OBJS)

fclean: 	clean
			rm -f $(NAME)

re:			fclean all

gdb:		CFLAGS += -g3
gdb:		re
			gdb ./$(NAME)

.PHONY: 	all run clean fclean re gdb


