NAME = libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
DBGFLAGS:= -g3

SRC =  ft_isalpha.c ft_isdigit.c ft_isalnum.c ft_isascii.c ft_isprint.c ft_strlen.c ft_memset.c \
		ft_bzero.c ft_memcpy.c ft_memmove.c ft_strlcpy.c ft_strlcat.c ft_toupper.c ft_tolower.c \
		ft_strchr.c ft_strrchr.c ft_strncmp.c ft_memchr.c ft_memcmp.c ft_strnstr.c ft_atoi.c \
		ft_calloc.c ft_strdup.c ft_substr.c ft_strjoin.c ft_strtrim.c ft_split.c ft_itoa.c \
		ft_strmapi.c ft_striteri.c ft_putchar_fd.c ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_putchar.c \
		ft_is_str_digit.c ft_l_atoi.c ft_is_valid_int.c ft_count_words.c ft_check_duplicate_str.c ft_free_tab.c \
		ft_is_valid_long.c

OBJ = $(SRC:.c=.o)
EXEC = main
MAIN = main.c

ifeq ($(DEBUG),1)
CFLAGS += $(DBGFLAGS)

endif

all : $(NAME)

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME) : $(OBJ)
	ar rcs $(NAME) $^

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME) $(EXEC)

re: fclean all

testy : all
	$(CC) $(MAIN) -L. -lft  -o $(EXEC) && ./$(EXEC)

test : all
	$(CC) $(CFLAGS) $(MAIN) -L. -lft  -o $(EXEC) && ./$(EXEC)

gdb: $(NAME)
	$(CC) $(CFLAGS) -g3 $(MAIN) -L. -lft -o $(EXEC)
	gdb ./$(EXEC)

.PHONY: all  clean fclean re test
