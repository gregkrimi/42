NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

SRCDIR = srcs
OBJDIR = objs

SRCS = main.c parse.c util.c init.c init2.c stop.c time.c meal.c log.c simulation.c monitor.c fork.c meal2.c simulation2.c
# addprefix ajoute "srcs/" devant chaque fichier de SRCS.
# Exemple: "main.c" devient "srcs/main.c".
SRC = $(addprefix $(SRCDIR)/,$(SRCS))
# $(SRCS:.c=.o) remplace l'extension .c par .o.
# Puis addprefix ajoute "objs/" devant chaque .o.
# Exemple: "main.c" -> "main.o" -> "objs/main.o".
OBJS = $(addprefix $(OBJDIR)/,$(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

# Règle générique de compilation:
# pour chaque "objs/xxx.o", make prend "srcs/xxx.c".
# "philo.h" est une dépendance normale: si le header change, on recompile.
# "| $(OBJDIR)" est une dépendance d'ordre: le dossier objs doit exister
# avant de compiler, mais son timestamp ne force pas de recompilation.
$(OBJDIR)/%.o: $(SRCDIR)/%.c philo.h | $(OBJDIR)
	$(CC) $(CFLAGS) -I. -c $< -o $@

# mkdir -p:
# - crée le dossier s'il n'existe pas
# - ne fait pas d'erreur s'il existe déjà
# - crée aussi les dossiers parents si nécessaire
$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
