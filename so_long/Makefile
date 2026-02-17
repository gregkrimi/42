
# -lX11
# lib X11 (Linux seulement)
#C’est la vraie librairie système graphique Linux.
#MLX Linux est juste un wrapper autour de X11.
#Elle gère :
#fenêtres
#clavier
#souris
#écran
#MLX appelle X11 en interne. 



#-lXext
#extensions de X11
#Fonctions supplémentaires pour :
#images
#optimisations graphiques
#trucs bas niveau
#MLX en a besoin.



#-lm
#lib math
#Fonctions mathématiques :


#-lmlx
#la MiniLibX
#C’est LA lib 42.cd ..
NAME		=		so_long
CC			= 		cc
CFLAGS		=		-Wall -Wextra -Werror -g3
SRCS		=		main.c game_runtime.c map_loader.c getnextline/get_next_line.c getnextline/get_next_line_utils.c \
					map_render.c player_controls.c map_validation_shape.c map_debug.c map_validation_entities.c map_pathfinding.c
OBJS		=		$(SRCS:.c=.o)
LIBFT_DIR	=		ft_printf
LIBFT		=		$(LIBFT_DIR)/libftprintf.a
MLX_DIR		=		minilibx-linux
MLX_LIB		=		$(MLX_DIR)/libmlx.a
MLX_INC		=		-I$(MLX_DIR)
MLX_LNK		=		-L$(MLX_DIR) -lmlx -lXext -lX11 -lm

all:			$(NAME)

$(NAME):		$(OBJS) $(LIBFT) $(MLX_LIB)
				$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_LIB) $(MLX_LNK) -o $(NAME)

$(LIBFT):		
				$(MAKE)	-C $(LIBFT_DIR)

$(MLX_LIB):
				$(MAKE) -C $(MLX_DIR)

%.o:			%.c so_long.h
				$(CC) $(CFLAGS) -I$(LIBFT_DIR) $(MLX_INC) -c $< -o $@ 

clean:
				rm -f $(OBJS)
				$(MAKE) -C $(LIBFT_DIR) clean
				$(MAKE) -f Makefile.mk -C $(MLX_DIR) clean

fclean:			clean
				rm -f $(NAME)
				$(MAKE) -C $(LIBFT_DIR) fclean
				$(MAKE) -f Makefile.mk -C $(MLX_DIR) clean
				

re:				fclean all

.PHONY:			all clean fclean re
