NAME		=	push_swap
CFLAGS		=	 -g3
SRCS		=	ft_push_swap.c ft_push_swap_utils.c
OBJS		=	$(SRCS:.c=.o)
PRINTF_DIR	=	./ft_printf
PRINTF		=	$(PRINTF_DIR)/libftprintf.a
INCLUDES	=	-I. -I$(PRINTF_DIR) -I$(PRINTF_DIR)/libft
CC			=	cc
ARGS		=	"13 3 2 1 5 4 7 8 9"

all			:	$(NAME)

run			:	$(NAME)
				./$(NAME) $(ARGS)

$(NAME)		:	$(PRINTF) $(OBJS)
				$(CC) $(CFLAGS) $(OBJS) $(PRINTF) -o $(NAME)

$(PRINTF)	:
				make -C $(PRINTF_DIR)

%.o			:	%.c push_swap.h
				$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean		:
				rm -f $(OBJS)
				make -C $(PRINTF_DIR) clean

fclean		:	clean
				rm -f $(NAME)
				make -C $(PRINTF_DIR) fclean

re			:	fclean all

.PHONY		: all clean fclean re run