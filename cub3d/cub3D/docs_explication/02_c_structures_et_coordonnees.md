# 2 — C, structures et systèmes de coordonnées

[← Sommaire](../README_EXPLICATION.md)

## 2.1 Pointeurs, doubles pointeurs et tableaux dans ce code

Un pointeur contient une adresse mémoire. `t_game *game` désigne la structure créée dans `main`; `game->map` signifie « accéder au membre `map` de la structure pointée ». `&game` dans `main` fabrique son adresse.

Un double pointeur contient l’adresse d’un pointeur. Deux cas concrets :

- `char **argv` est un tableau de chaînes ; `argv[1]` est une chaîne.
- `char **grid` est un tableau de lignes ; `grid[y]` est la ligne, `grid[y][x]` le caractère.
- `char ***` n’apparaît pas dans les structures, mais `char **map_first` dans `handle_elements` permet de modifier chez l’appelant le pointeur `first`.

```text
grid
  |
  +--> [0] --> "1111\0"
  +--> [1] --> "10N1\0"
  +--> [2] --> "1111\0"
  `--> [3] --> NULL
```

Chaque ligne peut avoir une longueur différente. Il ne faut donc jamais supposer que `map.width` est une longueur valide pour toutes les lignes ; le code utilise `ft_strlen(grid[y])` avant un accès sensible.

## 2.2 `t_img`

```c
typedef struct s_img
{
    void *ptr;
    char *addr;
    int  bpp;
    int  line_len;
    int  endian;
    int  w;
    int  h;
} t_img;
```

| Membre | Sens | Initialisation | Utilisation/évolution |
|---|---|---|---|
| `ptr` | objet image opaque MLX | `mlx_new_image` ou `mlx_xpm_file_to_image` | reste stable, détruit par `mlx_destroy_image` |
| `addr` | premier octet du buffer de pixels | `mlx_get_data_addr` | lu/écrit dans `put_pixel` et `tex_pixel` |
| `bpp` | bits par pixel | MLX | sert à calculer `bpp / 8` octets par pixel |
| `line_len` | octets réellement occupés par une ligne | MLX | tient compte d’un éventuel padding |
| `endian` | ordre des octets | MLX | stocké mais non utilisé par ce projet |
| `w`, `h` | dimensions | constantes pour `frame`, chargeur XPM pour textures | vérification des limites et mise à l’échelle |

`frame` est modifiée à chaque rendu. Les textures, elles, sont en lecture seule après chargement.

## 2.3 `t_player`

```c
typedef struct s_player
{
    double posx;
    double posy;
    double dirx;
    double diry;
    double planex;
    double planey;
} t_player;
```

- `posx`, `posy` : position continue dans la carte. `2.5` signifie le milieu de la case d’indice 2.
- `dirx`, `diry` : vecteur unitaire regardé. Pour `N`, `(0,-1)` car Y descend à l’écran/dans les lignes.
- `planex`, `planey` : plan caméra perpendiculaire. Sa longueur `0.66` fixe un champ horizontal d’environ `2 × atan(0.66) = 66.85°`.

Ils sont initialisés dans `place_player`/`set_player_dir`, changent par `move_player` et `rotate_player`, puis sont lus pour chaque rayon.

Pourquoi des `double` ? Un `int` limiterait le joueur aux centres ou bords des cases. Les mouvements de `0.07`, rotations de `0.045` radian et intersections de rayons ont besoin de fractions.

## 2.4 `t_map`

```c
typedef struct s_map
{
    char **grid;
    int  width;
    int  height;
} t_map;
```

`grid` devient propriétaire de chaque ligne allouée par `strip_newline`. `height` augmente dans `add_row`. `width` est calculée dans `finalize_map` comme la longueur maximale ; elle décrit l’enveloppe, pas chaque ligne. La grille est libérée par `free_split`.

## 2.5 `t_config`

```c
typedef struct s_config
{
    char *tex_path[4];
    int  floor_color;
    int  ceil_color;
    int  tex_set[4];
    int  floor_set;
    int  ceil_set;
} t_config;
```

Les chemins sont rangés dans l’ordre `NO=0`, `SO=1`, `WE=2`, `EA=3`. Les drapeaux `*_set` distinguent une couleur noire valide (`0`) d’une couleur jamais renseignée et détectent les doublons. Les couleurs sont des entiers `0x00RRGGBB`. Tous commencent à zéro grâce au `ft_bzero` de `main`, puis ne changent plus après parsing.

Le bonus agrandit les deux tableaux à `TEX_COUNT == 6` : porte fermée et ouverte.

## 2.6 `t_ray`

```c
typedef struct s_ray
{
    double camerax, raydirx, raydiry;
    int mapx, mapy;
    double sidedistx, sidedisty;
    double deltadistx, deltadisty;
    double perpwalldist;
    int stepx, stepy, side;
    int lineheight, drawstart, drawend;
} t_ray;
```

Cette structure est une feuille de brouillon locale à **une colonne**. `cast_column` la place sur sa pile ; `init_ray` initialise direction et DDA ; `run_dda` fait évoluer `mapx/mapy`, `sidedist*` et `side`; puis `cast_column` remplit distance et projection. Elle est abandonnée à la fin de la colonne et recréée pour la suivante.

| Groupe | Question répondue |
|---|---|
| `camerax`, `raydir*` | dans quelle direction part le rayon ? |
| `map*`, `step*` | dans quelle case est-il et vers quel indice avance-t-il ? |
| `delta*`, `side*` | quelle prochaine frontière de grille est la plus proche ? |
| `perpwalldist`, `side` | à quelle distance et sur quelle face a-t-il frappé ? |
| `lineheight`, `draw*` | quelle bande verticale faut-il dessiner ? |

Le bonus ajoute `dhit`, `dside`, `ddist` pour mémoriser la première porte ouverte traversée.

## 2.7 `t_game`

```c
typedef struct s_game
{
    void     *mlx;
    void     *win;
    t_img    frame;
    t_img    tex[4];
    t_player player;
    t_map    map;
    t_config cfg;
} t_game;
```

C’est le propriétaire principal. `main` conserve son adresse pendant toute la boucle. Les callbacks reçoivent cette même adresse comme paramètre utilisateur MLX. Le bonus ajoute `mouse_on` et `mouse_x`.

## 2.8 Les quatre systèmes de coordonnées

```text
             x / colonne
              0 1 2 3 4 5
          y 0 1 1 1 1 1 1
            1 1 0 0 0 0 1
            2 1 0 P 0 0 1
            3 1 1 1 1 1 1
              ↓ y / ligne
```

1. **Carte entière** : `grid[y][x]`, indices entiers.
2. **Joueur** : `(posx,posy)`, nombres réels dans le même repère. La case est `((int)posx, (int)posy)` tant que les coordonnées restent positives.
3. **Écran** : `(x,y)` en pixels, origine en haut à gauche, X vers la droite et Y vers le bas.
4. **Texture** : `(texx,texy)`, origine également en haut à gauche, mais dimensions propres à chaque XPM.

> **Erreur fréquente** — Une position s’écrit naturellement `(x,y)`, mais un tableau C s’indexe `[ligne][colonne]`, donc `[y][x]`. Inverser les deux peut sembler fonctionner sur une carte carrée avant de provoquer une mauvaise collision ou un dépassement sur une carte irrégulière.

## 2.9 Allocation dynamique et durée de vie

La pile contient `game` et chaque `t_ray`; ils disparaissent automatiquement à la fin de leur fonction. Le tas contient les lignes de carte et chemins de textures, qui survivent au parsing et doivent être `free`. Les images et la fenêtre sont gérées par MLX : on appelle leur destructeur, pas seulement `free`.

Une fonction qui alloue transfère ici généralement la propriété à `t_game`. Exemple : `extract_path` renvoie une chaîne allouée ; `parse_texture` la range dans `cfg.tex_path[idx]`; `free_config` la libère à la fin.

