NAME		=	push_swap
CFLAGS		=	 -Wall -Wextra -Werror -g3
SRCS		=	ft1.c ft2.c ft3.c ft4.c ft5.c ft6.c ft7.c ft8.c main.c
OBJS		=	$(SRCS:.c=.o)
PRINTF_DIR	=	./ft_printf
PRINTF		=	$(PRINTF_DIR)/libftprintf.a
INCLUDES	=	-I. -I$(PRINTF_DIR) -I$(PRINTF_DIR)/libft
CC			=	cc
ARGS		=	1324 -1458 1118 1653
TESTEUR		= ./checker_linux

all			:	$(NAME)

run			:	$(NAME)
				./$(NAME) $(ARGS)

test		:	$(NAME)
				./$(NAME) $(ARGS) | $(TESTEUR) $(ARGS) 
				./$(NAME) $(ARGS) | wc -l

test-all	:	$(NAME)
				python3 tester.py

check 		:	$(NAME)
				valgrind --leak-check=full --show-leak-kinds=all ./$(NAME) $(ARGS)
				
$(NAME)		:	$(PRINTF) $(OBJS)
				$(CC) $(CFLAGS) $(OBJS) $(PRINTF) -o $(NAME)

$(PRINTF)	:
				make -C $(PRINTF_DIR)

%.o			:	%.c push_swap.h
				$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean		:
				rm -f $(OBJS) push_swap.o
				make -C $(PRINTF_DIR) clean

fclean		:	clean
				rm -f $(NAME)
				make -C $(PRINTF_DIR) fclean

re			:	fclean all

.PHONY		: all clean fclean re run test test-all
