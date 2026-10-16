# 10 — Fonctions essentielles et graphes d’appels

[← Sommaire](../README_EXPLICATION.md)

Ce chapitre sert de support pour suivre le code dans l’éditeur. « Ligne par ligne » regroupe seulement les lignes inséparables d’une même opération.

## 10.1 `main`

```c
int main(int argc, char **argv);
```

Fichier : `srcs/main.c`. Appelé par le système. Paramètres : arguments du processus. Retour théorique 0 ; les erreurs font `exit(1)` et la fermeture `exit(0)`.

- Déclare `game` sur la pile et la met à zéro.
- Contrôle `argc`, puis le suffixe via le helper statique `has_cub_ext`.
- Appelle `parse_scene`; cette fonction termine elle-même le processus sur erreur.
- Contrôle les retours de `init_game` et `load_textures`.
- Enregistre `on_key_press`, `on_destroy`, `render_frame`.
- Entre dans `mlx_loop`.

Exemple : avec `maps/test.cub`, `parse_scene` remplit carte/config/joueur avant que `init_game` ne crée la moindre fenêtre.

## 10.2 `parse_scene`

```c
int parse_scene(t_game *game, char *path);
```

Fichier : `srcs/parse/parse.c`. Appelant : `main`. Retour 0 uniquement sur succès ; sur échec, `error_exit` ne retourne réellement pas.

Variables : `fd`, descripteur du fichier ; `first`, pointeur vers la première ligne de carte.

1. `open` crée le fd ; un résultat `<0` est une erreur.
2. `handle_elements(game,fd,&first)` consomme la configuration. Le `&` autorise le helper à écrire `first`.
3. Sur erreur, la virgule C évalue dans l’ordre `drain_fd`, `close`, `error_exit`.
4. `all_elements_set` et `first` garantissent six éléments et une première ligne de carte.
5. `read_map` prend possession de `first`, lit jusqu’à EOF et construit `grid`.
6. Le fd est fermé avant validation.
7. `validate_map` vérifie caractères/fermeture.
8. `find_player` exige exactement un spawn et initialise la caméra.

Appelle : `open`, `handle_elements`, `drain_fd`, `close`, `all_elements_set`, `read_map`, `validate_map`, `find_player`, `error_exit`.

## 10.3 `parse_rgb` comme fonction de parsing

```c
static int parse_rgb(char *s, int *color);
```

Fichier : `srcs/parse/parse_color.c`. Appelée par `parse_color`. `s` est la partie après F/C ; `color` est une sortie. Retour 0 ou -1.

- `parts = ft_split(s, ',')` alloue un tableau de mots.
- La boucle remplit `rgb[0..2]` avec `byte_value` et s’arrête à trois.
- Toute composante invalide libère `parts` avant -1.
- `i != 3 || parts[3]` refuse moins/plus de trois mots.
- `free_split(parts)` rend la mémoire temporaire.
- Les trois octets sont assemblés et écrits via `*color`.

Exemple : `" 30,30,80\n"` produit `0x1E1E50`. Limite : les mots vides perdus par `ft_split` ne sont pas détectés.

## 10.4 `validate_map` et `check_cell`

```c
int validate_map(t_game *game);
static int check_cell(t_map *map, int i, int j);
```

Fichier : `srcs/parse/parse_validate.c`. Appelant de la première : `parse_scene`. Retour 0 valide, -1 invalide.

`validate_map` initialise `i=0`, puis pour chaque ligne initialise `j=0` et continue jusqu’au NUL. Elle ne parcourt pas jusqu’à `map.width`, ce qui évite de lire au-delà des lignes courtes. Toute erreur de `check_cell` arrête immédiatement.

`check_cell` charge `c=grid[i][j]`, teste l’ensemble autorisé, puis, si `c` est marchable, combine quatre appels `leaky` avec `||`. Le court-circuit C arrête dès le premier voisin fuyant.

Exemple : pour un `0` au dernier indice d’une ligne, `leaky(map,i,j+1)` constate `j >= strlen(row)` et refuse.

## 10.5 `move_player`

```c
void move_player(t_game *game, double mvx, double mvy);
```

Fichier : `srcs/events/events.c`. Appelée par `apply_move`. Ne retourne pas de statut.

- `nx/ny` sont les coordonnées futures.
- Premier `if` teste X avec Y courant et met X à jour si libre.
- Second `if` teste Y avec X éventuellement nouveau et met Y à jour si libre.

Appelle `is_wall`. Exemple : mouvement `(0.05,0.05)` contre un mur à droite mais sol en bas : X reste, Y augmente.

## 10.6 `rotate_player`

```c
void rotate_player(t_player *p, double angle);
```

Fichier : `srcs/events/events.c`. Appelée par les flèches et, en bonus, la souris.

- Sauve `old_dirx`.
- Calcule le nouveau X de direction avec cos/sin.
- Calcule le nouveau Y avec l’ancien X sauvegardé.
- Répète exactement pour le plan après avoir sauvé `old_planex`.

Paramètre positif : rotation vers la droite dans le repère écran Y descendant utilisé ici. Exemple numérique complet au chapitre 5.

## 10.7 `render_frame`

```c
int render_frame(t_game *game);
```

Fichier : `srcs/render/render.c`. Appelée par le loop hook et, obligatoire, le hook clavier. Retourne toujours 0 pour respecter MLX.

`draw_background` efface logiquement l’ancienne frame. La boucle `x < WIN_W` appelle 1280 fois `cast_column`. Une fois seulement, l’image est copiée vers la fenêtre. Le bonus insère `draw_minimap` avant la copie.

## 10.8 `init_ray` et `run_dda`

```c
static void init_ray(t_game *g, t_ray *r, int x);
static void run_dda(t_game *g, t_ray *r);
```

Fichier : `srcs/render/raycast.c`. Appelées uniquement par `cast_column`.

`init_ray` :

- convertit `x` en `camerax` ;
- combine direction et plan ;
- tronque position en case ;
- calcule les deux delta distances ;
- délègue pas et premières side distances à `init_steps`.

`run_dda` :

- crée `hit=0` ;
- compare les deux prochaines frontières ;
- augmente la distance de l’axe choisi ;
- change l’indice correspondant de ±1 ;
- mémorise l’axe dans `side` ;
- appelle `is_wall` et boucle sinon.

La structure `r` est modifiée via pointeur ; aucune allocation.

## 10.9 `cast_column`

```c
void cast_column(t_game *game, int x);
```

Fichier : `srcs/render/raycast.c`. Appelée par `render_frame`. Variable locale unique : `t_ray r`.

1. `init_ray` initialise les champs qui seront utilisés.
2. `run_dda` place `mapx/mapy` sur l’impact et remplit `side`.
3. Soustrait la dernière delta de la side distance correspondante.
4. Borne une distance non positive à `1e-6`.
5. Calcule `lineheight`.
6. Centre la bande verticalement.
7. Borne début et fin à l’écran.
8. Appelle `draw_column`.

Dans le bonus, `run_dda` initialise aussi `dhit`, appelle `record_door`, et `cast_column` superpose éventuellement la porte après le mur.

## 10.10 `draw_column` et `wall_texx`

```c
void draw_column(t_game *game, int x, t_ray *ray);
static int wall_texx(t_game *game, t_ray *ray, t_img *tex);
```

Fichier : `srcs/render/draw.c`. `draw_column` est appelée par `cast_column`.

- `pick_texture` renvoie l’adresse d’un élément de `game->tex` ; rien n’est copié.
- `wall_texx` projette l’impact sur la largeur et effectue les miroirs.
- `pos` représente une coordonnée Y flottante dans la texture.
- La boucle parcourt inclusivement `drawstart..drawend`.
- Chaque `texy` est borné, `pos` avance, la couleur est lue puis écrite.

Le calcul utilise `lineheight` théorique plutôt que `drawend-drawstart`, essentiel lorsque la bande est coupée par l’écran.

## 10.11 `put_pixel`

```c
void put_pixel(t_img *img, int x, int y, int color);
```

Fichier : `srcs/render/render.c`. Appelée par fond, bandes, et bonus minimap/porte.

Le premier `if` refuse quatre types de dépassement. L’expression d’adresse additionne à `char *addr` un nombre d’octets. Le cast final considère ces quatre octets comme un entier non signé et y stocke la couleur. Aucun retour : un pixel hors écran est simplement ignoré.

## 10.12 `free_game`

```c
void free_game(t_game *game);
```

Fichier : `srcs/cleanup/cleanup.c`. Appelée par `error_exit` et `on_destroy`.

1. Refuse un pointeur `game == NULL`.
2. `free_split(map.grid)` libère lignes puis tableau ; met `grid=NULL`.
3. `free_config` libère quatre chemins et les annule.
4. Si `mlx` existe, `free_images` détruit frame et textures créées.
5. Détruit la fenêtre si elle existe.
6. Ferme le display X11.
7. Libère le handle MLX Linux.

L’ordre garde le contexte MLX vivant aussi longtemps que les destructeurs images/fenêtre en ont besoin.

## 10.13 Graphe principal obligatoire

```text
main
├── has_cub_ext
├── parse_scene
│   ├── handle_elements
│   │   ├── get_next_line
│   │   ├── line_is_blank / is_element_line
│   │   └── parse_element
│   │       ├── parse_texture
│   │       └── parse_color → parse_rgb → byte_value
│   ├── all_elements_set
│   ├── read_map → strip_newline → add_row → finalize_map
│   ├── validate_map → check_cell → leaky
│   └── find_player → place_player → set_player_dir
├── init_game → mlx_init → mlx_new_window → init_frame
├── load_textures → load_one × 4
├── mlx_hook
├── mlx_loop_hook
└── mlx_loop
```

## 10.14 Graphe d’une frame

```text
render_frame
├── draw_background
│   └── put_pixel × 1280 × 720
├── pour chaque x : cast_column
│   ├── init_ray
│   │   └── init_steps
│   ├── run_dda
│   │   └── is_wall (jusqu'à impact)
│   └── draw_column
│       ├── pick_texture
│       ├── wall_texx
│       ├── tex_pixel
│       └── put_pixel
└── mlx_put_image_to_window
```

## 10.15 Graphe événements/nettoyage

```text
KeyPress → on_key_press
            ├── ESC → on_destroy → free_game → exit(0)
            ├── flèches → rotate_player
            └── WASD → apply_move → move_player → is_wall

erreur quelconque → error_exit
                     ├── write("Error\n...")
                     ├── free_game
                     └── exit(1)
```

