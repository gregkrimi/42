# README_02 — Structures de données et mémoire

## 1. Pourquoi les structures sont importantes ?

Cub3D manipule beaucoup d'informations :

- la carte ;
- la position du joueur ;
- les directions ;
- la fenêtre MiniLibX ;
- l'image ;
- les textures ;
- les touches pressées ;
- les couleurs ;
- les rayons.

Si tu mets tout dans des variables séparées, le code devient impossible à suivre.

Donc on regroupe les données dans des `struct`.

## 2. Une structure simple

Exemple :

```c
typedef struct s_player
{
    double x;
    double y;
    double dir_x;
    double dir_y;
}   t_player;
```

Cela veut dire :

```text
t_player contient :
- x : position horizontale
- y : position verticale
- dir_x : direction horizontale
- dir_y : direction verticale
```

## 3. Mémoire d'une structure

Si on écrit :

```c
t_player player;
```

La mémoire ressemble à ça :

```text
player
+------------------+
| x     = 2.5      |
+------------------+
| y     = 3.5      |
+------------------+
| dir_x = 0.0      |
+------------------+
| dir_y = -1.0     |
+------------------+
```

## 4. Pourquoi `double` ?

Un joueur ne doit pas seulement être sur des cases entières.

La carte est en cases :

```text
x = 0 1 2 3 4
```

Mais le joueur peut être au milieu :

```text
x = 2.5
```

Et il peut avancer petit à petit :

```text
x = 2.50
x = 2.55
x = 2.60
x = 2.65
```

Donc on utilise `double`.

## 5. Structure de carte

```c
typedef struct s_map
{
    char    **grid;
    int     width;
    int     height;
}   t_map;
```

### `grid`

C'est la carte.

```text
grid[0] -> "11111"
grid[1] -> "10001"
grid[2] -> "10N01"
grid[3] -> "11111"
grid[4] -> NULL
```

### `width`

Largeur maximale.

### `height`

Nombre de lignes.

## 6. Pourquoi parfois rendre la carte rectangulaire ?

Certaines lignes peuvent être plus courtes :

```text
111111
1001
111111
```

Mais accéder à `map[y][x]` devient dangereux si `x` dépasse la longueur de la ligne.

Solution : compléter avec des espaces.

```text
111111
1001  
111111
```

Maintenant toutes les lignes ont la même longueur.

## 7. Structure image MiniLibX

Une image MLX contient généralement :

```c
typedef struct s_img
{
    void    *ptr;
    char    *addr;
    int     bits_per_pixel;
    int     line_length;
    int     endian;
}   t_img;
```

### `ptr`

Pointeur opaque vers l'image MiniLibX.

Tu ne sais pas ce qu'il y a dedans.

MiniLibX le sait.

### `addr`

Adresse du premier pixel.

C'est ce que tu modifies.

### `bits_per_pixel`

Nombre de bits par pixel.

Souvent 32.

32 bits = 4 octets.

### `line_length`

Nombre d'octets par ligne.

Attention :

```text
line_length != forcément width * 4
```

MiniLibX peut ajouter du padding.

### `endian`

Ordre des octets en mémoire.

## 8. Mémoire d'une image

Pour une image de 4 pixels de large et 3 pixels de haut :

```text
addr
 |
 v
ligne 0: [p0][p1][p2][p3]
ligne 1: [p0][p1][p2][p3]
ligne 2: [p0][p1][p2][p3]
```

Si chaque pixel fait 4 octets :

```text
pixel = 4 octets
```

Pour accéder au pixel `(x, y)` :

```c
offset = y * line_length + x * (bits_per_pixel / 8);
```

Schéma :

```text
pixel(x, y)
= début image
+ taille des lignes avant
+ taille des pixels avant dans la ligne
```

## 9. Structure ray

Pendant le raycasting, on utilise souvent une structure :

```c
typedef struct s_ray
{
    double ray_dir_x;
    double ray_dir_y;
    int    map_x;
    int    map_y;
    double side_dist_x;
    double side_dist_y;
    double delta_dist_x;
    double delta_dist_y;
    int    step_x;
    int    step_y;
    int    side;
}   t_ray;
```

## 10. Variable par variable

### `ray_dir_x`

Direction horizontale du rayon.

### `ray_dir_y`

Direction verticale du rayon.

### `map_x`

Case actuelle du rayon sur l'axe X.

### `map_y`

Case actuelle du rayon sur l'axe Y.

### `side_dist_x`

Distance jusqu'à la prochaine ligne verticale de la grille.

### `side_dist_y`

Distance jusqu'à la prochaine ligne horizontale de la grille.

### `delta_dist_x`

Distance nécessaire pour passer d'une ligne verticale à la suivante.

### `delta_dist_y`

Distance nécessaire pour passer d'une ligne horizontale à la suivante.

### `step_x`

Vaut `1` si le rayon avance vers la droite, `-1` s'il avance vers la gauche.

### `step_y`

Vaut `1` si le rayon avance vers le bas, `-1` s'il avance vers le haut.

### `side`

Indique si le mur touché est vertical ou horizontal.

## 11. Structure centrale `t_game`

```c
typedef struct s_game
{
    t_map       map;
    t_player    player;
    t_img       frame;
    void        *mlx;
    void        *win;
}   t_game;
```

Mémoire :

```text
game
+---------------------------+
| map                       |
|  grid                     |
|  width                    |
|  height                   |
+---------------------------+
| player                    |
|  x, y                     |
|  dir_x, dir_y             |
+---------------------------+
| frame                     |
|  ptr, addr, bpp, line_len |
+---------------------------+
| mlx                       |
+---------------------------+
| win                       |
+---------------------------+
```

## 12. Pourquoi passer `t_game *game` ?

Si tu passes `t_game game`, tu copies toute la structure.

Si tu passes `t_game *game`, tu passes juste une adresse.

```c
void move_player(t_game *game)
{
    game->player.x += 0.1;
}
```

Schéma :

```text
move_player reçoit :
game = adresse de la vraie structure

donc modification réelle
```

## 13. Différence entre `.` et `->`

Si tu as une structure :

```c
game.player.x
```

Si tu as un pointeur vers une structure :

```c
game->player.x
```

Ces deux lignes sont liées :

```c
game->player.x
(*game).player.x
```

`->` est juste plus lisible.

## 14. Exercice

Soit :

```c
typedef struct s_pos
{
    double x;
    double y;
}   t_pos;
```

Questions :

1. Pourquoi `double` au lieu de `int` ?
2. Quelle est la différence entre `pos.x` et `ptr->x` ?
3. Si `ptr` vaut `NULL`, que se passe-t-il avec `ptr->x` ?
4. Pourquoi faut-il initialiser toutes les valeurs d'une structure ?
