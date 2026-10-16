# 9 — Bonus : portes, mini-carte et souris

[← Sommaire](../README_EXPLICATION.md)

## 9.1 Exécutable séparé

`make bonus` cible `cub3D_bonus` et ne mélange aucun objet `srcs/` avec `srcs_bonus/`. La scène doit contenir huit éléments : quatre murs, `DO` porte fermée, `OD` représentation ouverte, `F` et `C`. Les scènes `maze.cub`, `pillars.cub`, `rooms.cub` et `bonus.cub` suivent ce format ; `test.cub` est destiné à l’obligatoire.

Les différences de constantes : mouvement `0.105` au lieu de `0.07`, souris `0.000375` rad/pixel, six textures, touches E/Espace, événements souris, paramètres minimap.

### Structures qui diffèrent de l’obligatoire

`t_img`, `t_player` et `t_map` sont redéclarées à l’identique dans `cub3d_bonus.h`. Les trois déclarations modifiées sont :

```c
typedef struct s_config
{
    char *tex_path[TEX_COUNT];
    int  floor_color;
    int  ceil_color;
    int  tex_set[TEX_COUNT];
    int  floor_set;
    int  ceil_set;
} t_config;

typedef struct s_ray
{
    double camerax;
    double raydirx;
    double raydiry;
    int    mapx;
    int    mapy;
    double sidedistx;
    double sidedisty;
    double deltadistx;
    double deltadisty;
    double perpwalldist;
    int    stepx;
    int    stepy;
    int    side;
    int    lineheight;
    int    drawstart;
    int    drawend;
    int    dhit;
    int    dside;
    double ddist;
} t_ray;

typedef struct s_game
{
    void     *mlx;
    void     *win;
    t_img    frame;
    t_img    tex[TEX_COUNT];
    t_player player;
    t_map    map;
    t_config cfg;
    int      mouse_on;
    int      mouse_x;
} t_game;
```

`tex_path`/`tex_set` passent de 4 à 6 et sont remplis par le parsing `NO/SO/WE/EA/DO/OD`; `load_textures` remplit les six `tex`, et le nettoyage les parcourt tous. `dhit` est remis à 0 pour chaque rayon dans `run_dda`; `record_door` remplit `dside/ddist` lors de la première porte ouverte; `draw_door_overlay` les consomme. `mouse_on` et `mouse_x` sont initialisés dans `init_game`; seul le callback souris les lit/modifie. Les autres membres suivent exactement le cycle décrit au chapitre 2.

## 9.2 Deux états de porte

```text
'D' = fermée : bloque rayon et joueur
'd' = ouverte : traversable ; état créé pendant le jeu
```

`toggle_door` vise la case :

```text
tx = (int)(posx + dirx)
ty = (int)(posy + diry)
```

Elle vérifie les limites. `D` devient `d`; `d` redevient `D` sauf si le joueur se trouve dans cette case. Comme la direction peut être diagonale, le cast choisit la case contenant le point situé une unité devant ; ce n’est pas une recherche de proximité dans un cône.

## 9.3 Porte fermée au raycasting

`is_wall` bonus bloque uniquement `1` et `D`; `0` et `d` passent. Quand DDA s’arrête sur `D`, `pick_texture` détecte le caractère et renvoie `TEX_DOOR`, quelle que soit la face. La bande se calcule comme pour un mur.

## 9.4 Porte ouverte transparente

Une porte ouverte ne doit pas cacher la pièce derrière. DDA continue donc jusqu’au mur solide, mais `record_door` mémorise la **première** case `d` traversée : `dhit`, `dside`, `ddist`.

Ordre de dessin :

```text
1. dessiner le mur solide situé derrière
2. recalculer la bande de la porte plus proche
3. dessiner TEX_DOOR_OPEN par-dessus
4. ignorer les texels magenta DOOR_ALPHA = 0xFF00FF
```

Les trous magenta laissent visible le mur déjà dessiné. C’est une transparence par couleur sentinelle, sans canal alpha ni z-buffer.

Limites : seule la première porte ouverte du rayon est superposée ; la texture ouverte représente un panneau fixe, pas une animation géométrique. Voir aussi le bug de porte-frontière au chapitre 8.

## 9.5 Mini-carte

La minimap affiche un carré de `2×MINI_RADIUS+1 = 13` cases, chacune de 10 pixels, avec marge 12 : environ 130 × 130 pixels en haut à gauche.

`draw_cells` centre les indices autour de `(int)posx,(int)posy`. `cell_color` choisit noir pour vide/hors carte/espace, gris pour mur, laiton pour `D`, gris foncé pour sol et `d`. `fill_tile` remplit 9 × 9 pixels, laissant un trait de grille d’un pixel.

`draw_player` conserve la fraction de position dans la case centrale :

```c
px = margin + (radius + posx - (int)posx) * tile;
```

Il dessine une croix rouge et une ligne de direction longue de 20 pixels. L’ordre `raycasting → minimap → blit` garantit que l’overlay reste visible par-dessus la 3D.

## 9.6 Rotation souris

À l’initialisation, la souris est cachée et replacée au centre. `on_mouse_move(x,y,game)` ignore Y, calcule `dx = x - mouse_x`, puis tourne de `dx × MOUSE_SENS`.

Après rotation, le curseur revient au centre et `mouse_x` est remis à 640. Le déplacement artificiel déclenche un événement presque nul, évitant une boucle de rotation. Un delta supérieur à un quart de fenêtre est ignoré comme événement périmé/artéfact.

Exemple : 40 pixels à droite donnent `40 × 0.000375 = 0.015 rad`, environ `0.86°` vers la droite.

## 9.7 Boucle bonus

`hook_events` branche clavier, mouvement souris, fermeture et loop hook. Contrairement à l’obligatoire, `on_key_press` ne rappelle pas `render_frame`; il modifie seulement l’état. Le prochain tour de boucle redessine :

```text
entrées → player/carte modifiés
             |
loop hook → fond → rayons/portes → minimap → blit
```

Le membre `mouse_on` est initialisé à 1 et testé, mais aucune touche ne le bascule : dans ce code, la rotation souris reste toujours active jusqu’à la sortie.
