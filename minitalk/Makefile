NAME_SERVER = server
NAME_CLIENT = client

CC      = cc
CFLAGS  = -Wall -Wextra -Werror -g3
INCLUDE = -I. -Ift_printf

PRINTF_DIR = ft_printf
PRINTF_LIB = $(PRINTF_DIR)/libftprintf.a

SRCS_COMMON = util.c
SRCS_SERVER = server.c
SRCS_CLIENT = client.c

OBJS_COMMON = $(SRCS_COMMON:.c=.o)
OBJS_SERVER = $(SRCS_SERVER:.c=.o)
OBJS_CLIENT = $(SRCS_CLIENT:.c=.o)

all: $(PRINTF_LIB) $(NAME_SERVER) $(NAME_CLIENT)

$(PRINTF_LIB):
	$(MAKE) -C $(PRINTF_DIR)

$(NAME_SERVER): $(OBJS_COMMON) $(OBJS_SERVER) $(PRINTF_LIB)
	$(CC) $(CFLAGS) $(OBJS_COMMON) $(OBJS_SERVER) $(PRINTF_LIB) -o $@

$(NAME_CLIENT): $(OBJS_COMMON) $(OBJS_CLIENT) $(PRINTF_LIB)
	$(CC) $(CFLAGS) $(OBJS_COMMON) $(OBJS_CLIENT) $(PRINTF_LIB) -o $@

%.o: %.c minitalk.h
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	rm -f $(OBJS_COMMON) $(OBJS_SERVER) $(OBJS_CLIENT)
	$(MAKE) -C $(PRINTF_DIR) clean

fclean: clean
	rm -f $(NAME_SERVER) $(NAME_CLIENT)
	$(MAKE) -C $(PRINTF_DIR) fclean

re: fclean all

.PHONY: all clean fclean re