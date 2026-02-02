NAME		=		so_long
CC			= 		cc
CFLAGS		=		-Wall -Wextra -Werror -g3
SRCS		=		main.c map.c getnextline/get_next_line.c getnextline/get_next_line_utils.c
OBJS		=		$(SRCS:.c=.o)
LIBFT_DIR	=		ft_printf
LIBFT		=		$(LIBFT_DIR)/libftprintf.a

all:			$(NAME)

$(NAME):		$(OBJS) $(LIBFT)
				$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):		
				$(MAKE)	-C $(LIBFT_DIR)

%.o:			%.c
				$(CC) $(CFLAGS) -I$(LIBFT_DIR) -c $< -o $@ 

clean:
				rm -f $(OBJS)
				$(MAKE) -C $(LIBFT_DIR) clean

fclean:			clean
				rm -f $(NAME)
				$(MAKE) -C $(LIBFT_DIR) fclean

re:				fclean all

.PHONY:			all clean fclean re