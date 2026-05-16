NAME = libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
DBGFLAGS:= -g3
#-g3 : ajoute les symboles de debug pour gdb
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
# gestion des variables ! 

ifeq ($(DEBUG),1) #debut du if
CFLAGS += $(DBGFLAGS) #ajoute les dbug flags si DEBUG=1
# exemple make DEBUG=1
endif # fin du if

all : $(NAME)
#Par défaut, make exécute la première règle du fichier,
# Ah, pour faire all, il faut faire libft.a
# donc il va faire $(NAME): $(OBJ)

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@
# Compile chaque fichier .c en .o
# $< = fichier source (.c) signifie le premier fichier dépendance ici %.c individuellement
# $@ = fichier de sortie (.o) le nom de la cible (target) ici %.o
# -c = compile sans exécutable
# ici $^ ca serait tous les .c
	
$(NAME) : $(OBJ)
	ar rcs $(NAME) $^
# a gauche la cible $(Name) : a droite les dépendances $(OBJ)
# $(NAME) = fichier final (libft.a)
# $(OBJ)  = tous les fichiers objets (.o)
# $^      = liste de toutes les dépendances (ici, tous les .o)
# "ar rcs" = crée une librairie statique .a  r = replace , c = create , s = symbol

clean:
	rm -f $(OBJ) 
# -f c'est pour force ne plante pas s’il n’y a aucun .o
#ne pose pas de question
#ne s’arrête pas à la première erreur
#Ainsi, même si rien n’est à supprimer, la commande passe tranquillement.

fclean: clean
	rm -f $(NAME) $(EXEC)
# make fclean fera make clean avant de faire make fclean

re: fclean all
#make re fera make fclean puis make all

testy : all
	$(CC) $(MAIN) -L. -lft  -o $(EXEC) && ./$(EXEC)
# sans les flags pour debug avec printf

test : all
	$(CC) $(CFLAGS) $(MAIN) -L. -lft  -o $(EXEC) && ./$(EXEC)
# l'ordre est important main.c doit etre au début

gdb: $(NAME)
	$(CC) $(CFLAGS) -g3 $(MAIN) -L. -lft -o $(EXEC)
	gdb ./$(EXEC)

.PHONY: all  clean fclean re test
#Ces cibles ne sont pas des fichiers,
#alors exécute-les toujours, même si un fichier du même nom existe.
#.phony = forcer make à exécuter la commande, pas à vérifier un fichier