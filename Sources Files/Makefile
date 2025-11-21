NAME = libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
DBGFLAGS:= -g -O0
#-g : ajoute les symboles de debug pour gdb
#-O0 : désactive les optimisations (sinon le code saute des lignes pendant le debug)
SRC = ft_putchar.c isalpha.c isdigit.c isalnum.c isascii.c isprint.c strlen.c memset.c \
		bzero.c memcpy.c memmove.c strlcpy.c strlcat.c toupper.c tolower.c strchr.c strrchr.c \
		strncmp.c memchr.c memcmp.c strnstr.c atoi.c calloc.c strdup.c substr.c substr.c strjoin.c \
		ft_strtrim.c ft_split.c ft_itoa.c ft_strmapi.c ft_striteri.c ft_putchar_fd.c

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