$(NAME)		=	libftprintf.a
$(CFLAGS) 	=	-Wall -Wextra -Werror
$(SRCS)		=	ft_printf.c utils.c
$(OBJS)		=	$(SRCS:.c=.o)
$(EXEC_SRC)	=	main.c
$(EXEC)		=	main

all		:	$(NAME)

$(NAME)	:	$(OBJS)
		ar rcs $(NAME) $(OBJS)

run		:	re
		$(CC) $(CFLAGS) $(NAME) $(EXEC_SRC) -o $(EXEC) && ./$(EXEC)
		
%.o		:	%.c
		$(CC) $(CFLAGS) $< -c -o $@

clean	:
		rm -f $(OBJS)

fclean	:	clean
		rm -f $(NAME)

re		:	fclean all

gdb		:	CFLAGS += -g3
gdb		:	re
		$(CC) $(CFLAGS) $(EXEC_SRC) $(NAME) -o $(EXEC) && gdb ./$(EXEC)

.PHONY	: all run clean fclean re gdb