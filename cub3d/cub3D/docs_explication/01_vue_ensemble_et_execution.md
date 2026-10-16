# 1 — Vue d’ensemble, dépôt, `main` et exécution

[← Sommaire](../README_EXPLICATION.md)

## 1.1 Le but réel du projet

`cub3D` lit une scène texte `.cub`, construit une carte 2D, puis affiche cette carte comme si le joueur se trouvait à l’intérieur. Pour chacune des 1280 colonnes de la fenêtre, il lance un rayon, trouve le premier mur et dessine une bande verticale texturée. Une bande haute paraît proche ; une bande basse paraît éloignée.

Ce n’est pas un moteur 3D général : il n’y a ni triangles, ni maillage, ni axe Z dans le monde. Les murs occupent des cases d’une grille 2D et ont implicitement tous la même hauteur. L’image finale donne pourtant une impression de profondeur. Cette méthode était adaptée aux machines de l’époque de *Wolfenstein 3D* parce qu’elle remplaçait une géométrie 3D coûteuse par des calculs 2D simples, un rayon par colonne.

```text
maps/test.cub
      |
      v
parse_scene
  |-- éléments NO/SO/WE/EA/F/C
  |-- read_map
  |-- validate_map
  `-- find_player
      |
      v
init_game --> mlx_init --> fenêtre --> image frame
      |
      v
load_textures (4 XPM)
      |
      v
hooks + mlx_loop
      |
      `--> render_frame à chaque tour
             |-- fond plafond/sol
             |-- 1280 × cast_column
             `-- mlx_put_image_to_window
```

## 1.2 Arborescence commentée

```text
cub3D/
├── Makefile                 deux exécutables : cub3D et cub3D_bonus
├── includes/
│   ├── cub3d.h              constantes, 6 structures, API obligatoire
│   └── cub3d_bonus.h        mêmes bases + portes, minimap, souris
├── srcs/                    programme obligatoire
│   ├── main.c               point d'entrée et branchement des hooks
│   ├── init/                connexion MLX, frame et textures XPM
│   ├── parse/               éléments, couleurs, carte, joueur, validation
│   ├── render/              fond, rayons DDA, textures et pixels
│   ├── events/              clavier, mouvement, rotation, fermeture
│   └── cleanup/             erreurs et libération centralisée
├── srcs_bonus/              exécutable distinct, pas lié à l'obligatoire
│   ├── events/              ajoute portes et rotation souris
│   └── render/              ajoute portes transparentes et minimap
├── maps/                    scènes valides obligatoire/bonus
│   └── bad/                 cinq scénarios volontairement invalides
├── textures/                quatre murs + décors + deux états de porte
├── libft/                   fonctions C, get_next_line, ft_printf
├── minilibx/                bibliothèque graphique Linux/X11 incluse
└── deep_dive/               documentation anglaise préexistante
```

Le `Makefile` ne mélange pas les deux versions. `SRCS` produit `cub3D`; `SRCS_BONUS` produit `cub3D_bonus`. Les objets seraient rangés sous `build/`, avec des fichiers `.d` générés par `-MMD -MP`. Les deux exécutables lient `libft.a`, `libmlx.a`, X11, Xext et `libm` pour `sin`, `cos`, `fabs` et `floor`.

## 1.3 `main` obligatoire, dans l’ordre exact

Prototype :

```c
int main(int argc, char **argv);
```

`argc` est le nombre de chaînes de la ligne de commande. `argv` est un **double pointeur** : il pointe vers un tableau de pointeurs, chaque pointeur désignant une chaîne. Pour `./cub3D maps/test.cub`, `argc == 2`, `argv[0]` vaut `./cub3D` et `argv[1]` vaut `maps/test.cub`.

1. `t_game game;` réserve la structure principale sur la pile de `main`.
2. `ft_bzero(&game, sizeof(t_game));` met tous ses octets à zéro. Les pointeurs deviennent `NULL`, les compteurs et drapeaux deviennent 0. Cela rend `free_game` utilisable même après un échec partiel.
3. `argc != 2` déclenche `error_exit(..., "usage: ...")`.
4. `has_cub_ext(argv[1])` impose au moins un caractère avant le suffixe `.cub`. La comparaison est sensible à la casse.
5. `parse_scene(&game, argv[1])` ouvre et analyse le fichier. Attention : sur erreur cette fonction appelle `error_exit`, qui fait `exit(1)` ; `main` ne reçoit donc jamais un code d’échec de parsing.
6. `init_game(&game)` initialise MLX, la fenêtre et le framebuffer. Un retour non nul conduit à une erreur.
7. `load_textures(&game)` charge quatre fichiers XPM.
8. Deux `mlx_hook` associent pression clavier et fermeture de fenêtre à des callbacks.
9. `mlx_loop_hook(..., render_frame, ...)` demande un rendu à chaque tour de boucle.
10. `mlx_loop(game.mlx)` entre dans la boucle X11. En pratique, la sortie normale se fait par `on_destroy`, qui nettoie puis appelle `exit(0)`.

Le `return (0)` final est défensif : il ne devrait pas être atteint avec cette MiniLibX.

```text
main
├── ft_bzero
├── has_cub_ext
├── parse_scene
├── init_game
├── load_textures
├── mlx_hook(key)
├── mlx_hook(destroy)
├── mlx_loop_hook(render_frame)
└── mlx_loop
```

## 1.4 Chronologie de `./cub3D maps/test.cub`

```text
main
→ has_cub_ext
→ parse_scene
  → open
  → handle_elements
    → get_next_line
    → is_element_line
    → parse_element
      → parse_texture ou parse_color
  → all_elements_set
  → read_map
  → validate_map
  → find_player
→ init_game
→ load_textures
→ installation des hooks
→ mlx_loop
  → render_frame
    → draw_background
    → cast_column × 1280
    → mlx_put_image_to_window
```

Dans `maps/test.cub`, le joueur `N` est à la ligne de carte `y = 2`, colonne `x = 4`. `find_player` produit donc `(posx, posy) = (4.5, 2.5)`, direction `(0, -1)` et plan `(0.66, 0)`, puis remplace `N` par `0` dans la grille.

## 1.5 Les grandes données qui circulent

Toutes les fonctions reçoivent directement ou indirectement `t_game *`. Le pointeur évite de recopier la structure et autorise les fonctions à modifier l’état partagé.

```text
t_game
├── cfg       chemins + couleurs issus du fichier
├── map       tableau de lignes issu du fichier
├── player    position et caméra issues du N/S/E/W
├── mlx/win   ressources créées par MiniLibX
├── frame     image 1280 × 720 réutilisée à chaque frame
└── tex[4]    images XPM échantillonnées lors du dessin
```

> **À retenir** — Le programme transforme progressivement un fichier texte en `t_game`, puis ne travaille plus qu’avec cette structure pendant la boucle graphique.

## 1.6 Obligatoire et bonus

Le bonus répète volontairement l’architecture dans `srcs_bonus/`. Il ajoute deux chemins/textures (`DO`, `OD`), les cases porte `D`/`d`, deux membres souris dans `t_game`, trois champs de porte dans `t_ray`, un hook souris et une minimap. Ce n’est pas une couche liée au-dessus de l’obligatoire : ce sont deux ensembles de sources compilés séparément.

