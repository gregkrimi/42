NAME		= libftprintf.a
CFLAGS		= -Wall -Wextra -Werror
CC			= cc
SRCS		= ft_printf.c utils.c
OBJS		= $(SRCS:.c=.o)
LIBFT		= libft/libft.a
INCLUDES	= -I. -I./libft
EXEC_NAME	= main
EXEC		= main.c

all:		$(NAME)

run:		$(EXEC_NAME)
			./$(EXEC_NAME)

$(EXEC_NAME):	$(EXEC) $(NAME)
				$(CC) $(CFLAGS) $(EXEC) $(INCLUDES) $(NAME) -o $(EXEC_NAME)

$(NAME):	$(LIBFT) $(OBJS)
			cp $(LIBFT) $(NAME)
			ar rcs $(NAME) $(OBJS)

%.o:		%.c ft_printf.h
			$(CC) $(CFLAGS) $(INCLUDES) -c  $< -o $@

$(LIBFT):	
			make -C libft

clean:		
		rm -f $(OBJS)
		make -C libft clean

fclean: clean
		rm -f $(NAME) $(EXEC_NAME)
		make -C libft fclean

re:	fclean all

gdb:	CFLAGS += -g3
gdb:	$(EXEC_NAME)
		gdb ./$(EXEC_NAME)

.PHONY: all run clean fclean re gdb





