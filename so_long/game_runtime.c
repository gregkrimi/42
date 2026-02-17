#include "so_long.h"

/*
** check_path
** ----------
** Vérifie que tous les objectifs de la map sont atteignables depuis le joueur.
**
** Méthode :
** - Copie la map (copy_map) pour ne pas modifier g->map
** - Lance un flood fill depuis la position du joueur
** - Vérifie ensuite que tous les 'C' et le 'E' ont été visités ('V')
** - Libère la copie avant de retourner le résultat
**
** Retour :
** - 1 si erreur (malloc/copie) OU si au moins une cible est inaccessible
** - 0 si tout est atteignable
*/
int	check_path(t_game *g)
{
	char	**cpy;
	int		ret;

	cpy = copy_map(g);
	if (!cpy)
	{
		ft_printf("Error\nMemory allocation failed\n");
		return (1);
	}
	flood(cpy, g->width, g->height, g->player_x, g->player_y);
	ret = check_targets_reachable(g, cpy);
	if (ret != 0)
		ft_printf("Error\nNo valid path to all collectibles and exit\n");
	free_copy(cpy, g->height);
	return (ret);
}

/*
** print_map_copy
** -------------
** Affiche une map (char **) ligne par ligne.
** Sert surtout pour debug, par exemple pour voir la map après flood fill.
**
** map = tableau de lignes
** h   = nombre de lignes à afficher
*/
void	print_map_copy(char **map, int h)
{
	int	i;

	i = 0;
	while (i < h)
	{
		ft_printf("%s\n", map[i]);
		i++;
	}
	ft_printf("\n\n");
}

/*
** close_game
** ----------
** Ferme proprement le jeu et libère toutes les ressources MLX + la map.
**
** - Détruit les images si elles existent
** - Détruit la fenêtre
** - Sur Linux : détruit le display MLX (mlx_destroy_display)
** - Free le pointeur mlx
** - Libère la map (free_map)
** - Termine le programme avec exit(0)
**
** Note : exit() stoppe TOUT le programme (pas juste la fonction).
*/
int	close_game(t_game *g)
{
	if (g->img_wall)
		mlx_destroy_image(g->mlx, g->img_wall);
	if (g->img_floor)
		mlx_destroy_image(g->mlx, g->img_floor);
	if (g->img_player)
		mlx_destroy_image(g->mlx, g->img_player);
	if (g->img_collect)
		mlx_destroy_image(g->mlx, g->img_collect);
	if (g->img_exit)
		mlx_destroy_image(g->mlx, g->img_exit);
	if (g->win != NULL)
		mlx_destroy_window(g->mlx, g->win);
#ifdef __linux__
	if (g->mlx != NULL)
		mlx_destroy_display(g->mlx);
#endif
	if (g->mlx != NULL)
		free(g->mlx);
	free_map(g);
	exit(0);
}

/*
** start_mlx
** ---------
** Initialise MLX et démarre la boucle principale du jeu.
**
** Étapes :
** - Initialise la connexion MLX (mlx_init)
** - Crée la fenêtre (mlx_new_window) selon width/height en tuiles
** - Charge les images XPM (load_img)
** - Dessine une première fois la map (render_map)
** - Ajoute les hooks :
**   * event 17 : fermeture de fenêtre (croix rouge) -> close_game
**   * event 2  : touche pressée -> handle_key
** - Lance la boucle infinie MLX (mlx_loop)
**
** Retour :
** - 1 si une init échoue
** - 0 sinon (en pratique, mlx_loop ne retourne pas tant que le jeu tourne)
*/
int	start_mlx(t_game *g)
{
	g->mlx = mlx_init();
	if (g->mlx == NULL)
		return (1);
	g->win = mlx_new_window(g->mlx, g->width * TILE, g->height * TILE, "so_long");
	if (g->win == NULL)
		return (1);
	load_img(g);
	render_map(g);
	mlx_hook(g->win, 17, 0, close_game, g);
	mlx_hook(g->win, 2, 1L << 0, handle_key, g);
	mlx_loop(g->mlx);
	return (0);
}

/*
** load_img
** --------
** Charge toutes les images XPM nécessaires au jeu (mur, sol, joueur, etc.)
** et les stocke dans la struct t_game.
**
** - Utilise mlx_xpm_file_to_image
** - Récupère aussi la taille de l'image dans img_w / img_h
** - Si une image manque (NULL) : affiche une erreur et quitte via close_game
*/
void	load_img(t_game *g)
{
	g->img_w = 0;
	g->img_h = 0;

	g->img_wall = mlx_xpm_file_to_image(g->mlx, "assets/wall.xpm", &g->img_w, &g->img_h);
	g->img_floor = mlx_xpm_file_to_image(g->mlx, "assets/floor.xpm", &g->img_w, &g->img_h);
	g->img_player = mlx_xpm_file_to_image(g->mlx, "assets/player.xpm", &g->img_w, &g->img_h);
	g->img_collect = mlx_xpm_file_to_image(g->mlx, "assets/collect.xpm", &g->img_w, &g->img_h);
	g->img_exit = mlx_xpm_file_to_image(g->mlx, "assets/exit.xpm", &g->img_w, &g->img_h);

	if (!g->img_wall || !g->img_floor || !g->img_player || !g->img_collect || !g->img_exit)
	{
		ft_printf("Error\nXPM load failed\n");
		close_game(g);
	}
}
