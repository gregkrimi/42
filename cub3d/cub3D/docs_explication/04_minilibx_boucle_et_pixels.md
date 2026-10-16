# 4 — MiniLibX, boucle, événements et pixels

[← Sommaire](../README_EXPLICATION.md)

## 4.1 Ce que fournit MiniLibX

MiniLibX est une petite couche au-dessus de X11. Les `void *` qu’elle renvoie sont des handles opaques : le projet ne connaît pas leur structure interne, il les repasse simplement aux fonctions MLX.

Ordre réel dans `init_game` :

1. `mlx_init()` ouvre la connexion graphique et renvoie `game->mlx`, ou `NULL`.
2. `mlx_new_window(mlx, 1280, 720, "cub3D")` crée la fenêtre et renvoie `game->win`, ou `NULL`.
3. `mlx_new_image(mlx, 1280, 720)` crée l’image hors écran `frame.ptr`.
4. `mlx_get_data_addr(frame.ptr, &bpp, &line_len, &endian)` donne l’adresse brute et remplit les métadonnées.
5. `load_textures` appelle `mlx_xpm_file_to_image` quatre fois, puis `mlx_get_data_addr` pour chacune.

Un échec retourne `-1`; `main` passe alors par `error_exit` et `free_game`. `init_frame` ne vérifie cependant pas explicitement que `mlx_get_data_addr` a renvoyé une adresse non nulle, contrairement à `load_one`.

## 4.2 Pourquoi dessiner dans une image

Appeler une fonction d’affichage pour chaque pixel serait très coûteux et pourrait scintiller. Le code remplit une image mémoire complète, puis fait un seul :

```c
mlx_put_image_to_window(game->mlx, game->win,
    game->frame.ptr, 0, 0);
```

La même image est réutilisée. `draw_background` écrase d’abord tous ses pixels ; les murs sont écrits par-dessus. Il n’est donc pas nécessaire de créer/détruire une image à chaque frame.

## 4.3 Adresse d’un pixel

La formule de `put_pixel` est :

```text
adresse = addr + y × line_len + x × (bpp / 8)
```

Supposons `bpp = 32`, donc 4 octets par pixel, `line_len = 1280 × 4 = 5120`, et le pixel `(10,3)` :

```text
3 lignes complètes  = 3 × 5120 = 15360 octets
10 pixels           = 10 × 4   =    40 octets
offset total                       15400 octets
```

`line_len` est utilisé au lieu de `w * octets` car MLX peut ajouter du remplissage à la fin d’une ligne. `put_pixel` vérifie `0 <= x < w` et `0 <= y < h`, puis caste l’adresse en `unsigned int *` et écrit `color`.

`tex_pixel` fait le calcul inverse en lecture et renvoie noir si `(x,y)` sort de la texture.

> **Risque portable** — Le code écrit/lit toujours un `unsigned int` (4 octets) et ignore `endian`. C’est cohérent avec la MiniLibX Linux habituelle en 32 bpp, mais pas générique pour une image d’un autre format.

## 4.4 Hooks et callbacks

Un callback est une fonction que l’on donne à une bibliothèque pour qu’elle l’appelle plus tard.

```c
mlx_hook(win, EVT_KEY_PRESS, MASK_KEY_PRESS, on_key_press, &game);
mlx_hook(win, EVT_DESTROY, MASK_STRUCTURE, on_destroy, &game);
mlx_loop_hook(mlx, render_frame, &game);
mlx_loop(mlx);
```

- événement 2 : pression clavier ; MLX ajoute le code de touche au paramètre utilisateur, donc callback `(int key, t_game *)` ;
- événement 17 : destruction de fenêtre, callback `(t_game *)` ;
- loop hook : appelé lorsque la boucle est libre, callback `(t_game *)`.

Il n’existe **aucun hook de relâchement** dans l’obligatoire et aucun tableau `keys`. Un mouvement est appliqué à chaque événement KeyPress, y compris ceux répétés automatiquement par X11 quand une touche reste enfoncée. La vitesse est donc « par événement », même si les commentaires parlent parfois de frame.

## 4.5 Cycle réel d’une frame

```text
mlx_loop
   |
   +--> si touche : on_key_press
   |       |-- modifier position/direction
   |       `-- render_frame (obligatoire seulement)
   |
   `--> à chaque tour : render_frame
           |-- draw_background
           |-- pour x = 0..1279 : cast_column
           `-- afficher frame
```

L’obligatoire rend donc continuellement via `mlx_loop_hook` **et** rend immédiatement après toute touche, même une touche inconnue. Ce second rendu est redondant. Le bonus est plus cohérent : son `on_key_press` ne rend pas, le loop hook s’en charge.

Une frame ne « remplace » pas l’objet image : elle réécrit son buffer puis le copie dans la fenêtre.

## 4.6 Clavier

| Constante | Code X11 | Action |
|---|---:|---|
| `KEY_ESC` | 65307 | `on_destroy`, sortie propre |
| `KEY_W` | 119 | avant |
| `KEY_S` | 115 | arrière |
| `KEY_A` | 97 | pas latéral gauche |
| `KEY_D` | 100 | pas latéral droit |
| `KEY_LEFT` | 65361 | rotation `-0.045` rad |
| `KEY_RIGHT` | 65363 | rotation `+0.045` rad |

Les codes sont ceux de X11/Linux. Ils ne sont pas portables tels quels vers la MiniLibX macOS.

La croix et Échap convergent vers `on_destroy`: `free_game(game)`, puis `exit(0)`. Le `return (0)` situé après `exit` est inatteignable mais satisfait la signature.

## 4.7 Sol et plafond

`draw_background` parcourt les 720 lignes. Si `y < 360`, elle choisit `ceil_color`; sinon `floor_color`. Elle parcourt ensuite les 1280 colonnes et appelle `put_pixel`. Ce n’est pas un floor casting texturé : l’horizon est exactement au milieu, et chaque moitié est une couleur unie.

```text
y = 0
┌──────────────── plafond : ceil_color ────────────────┐
│                                                      │
├──────────────── horizon y = 360 ─────────────────────┤
│                  sol : floor_color                   │
└──────────────────────────────────────────────────────┘
y = 719
```

Les colonnes murales sont ensuite dessinées par-dessus une partie de ces couleurs.

## 4.8 Destruction MLX

`free_game` respecte les familles de ressources :

- chaînes/tableaux C → `free` ;
- images MLX → `mlx_destroy_image` ;
- fenêtre → `mlx_destroy_window` ;
- connexion X11 → `mlx_destroy_display` ;
- structure Linux allouée par `mlx_init` → `free(game->mlx)`.

Chaque pointeur image est vérifié avant destruction. Grâce au zéro initial, un échec après la deuxième texture peut réutiliser exactement le même nettoyage qu’une sortie normale.

