# README_03 — MiniLibX expliquée depuis zéro

## 1. C'est quoi MiniLibX ?

MiniLibX est une petite bibliothèque graphique utilisée à 42.

Elle permet de :

- créer une fenêtre ;
- créer une image ;
- modifier des pixels ;
- afficher une image ;
- écouter le clavier ;
- écouter la souris ;
- fermer proprement la fenêtre.

Elle est volontairement simple, mais peu documentée.

## 2. Initialiser MiniLibX

On commence avec :

```c
void *mlx;

mlx = mlx_init();
if (!mlx)
    return (error);
```

`mlx_init` prépare la connexion avec le système graphique.

Sur Linux, MiniLibX travaille avec X11.

Le pointeur retourné est opaque.

Opaque veut dire :

> tu l'utilises, mais tu ne regardes pas ce qu'il contient.

## 3. Créer une fenêtre

```c
void *win;

win = mlx_new_window(mlx, 800, 600, "cub3D");
if (!win)
    return (error);
```

Paramètres :

```text
mlx      = contexte MiniLibX
800      = largeur
600      = hauteur
"cub3D"  = titre
```

Schéma :

```text
mlx_init()
    |
    v
mlx context
    |
    v
mlx_new_window()
    |
    v
window
```

## 4. Créer une image

```c
void *img;

img = mlx_new_image(mlx, 800, 600);
```

Cela crée une image en mémoire.

Mais pour modifier ses pixels, il faut récupérer son adresse :

```c
addr = mlx_get_data_addr(img, &bpp, &line_len, &endian);
```

## 5. Comprendre `mlx_get_data_addr`

Prototype typique :

```c
char *mlx_get_data_addr(void *img, int *bpp, int *line_len, int *endian);
```

Elle retourne l'adresse du premier pixel.

Elle remplit aussi :

```text
bpp       = bits par pixel
line_len  = nombre d'octets par ligne
endian    = ordre des octets
```

Exemple :

```text
bpp = 32
line_len = 3200 pour une largeur de 800
endian = 0
```

Si `bpp = 32`, alors un pixel fait :

```text
32 / 8 = 4 octets
```

## 6. Écrire un pixel

Fonction classique :

```c
void put_pixel(t_img *img, int x, int y, int color)
{
    char *dst;

    dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
    *(unsigned int *)dst = color;
}
```

Explication ligne par ligne :

```c
char *dst;
```

`dst` va contenir l'adresse du pixel à modifier.

```c
dst = img->addr + ...
```

On part du début de l'image.

Puis on avance de `y` lignes.

Puis on avance de `x` pixels.

```c
*(unsigned int *)dst = color;
```

On écrit la couleur à cette adresse.

## 7. Schéma mémoire d'un pixel

Image 5x3 :

```text
y=0  [0,0][1,0][2,0][3,0][4,0]
y=1  [0,1][1,1][2,1][3,1][4,1]
y=2  [0,2][1,2][2,2][3,2][4,2]
```

Adresse du pixel `(3, 1)` :

```text
addr + 1 * line_length + 3 * 4
```

## 8. Afficher l'image dans la fenêtre

```c
mlx_put_image_to_window(mlx, win, img, 0, 0);
```

Paramètres :

```text
mlx = contexte
win = fenêtre
img = image
0   = position x dans la fenêtre
0   = position y dans la fenêtre
```

Tu peux imaginer :

```text
image mémoire -> fenêtre visible
```

## 9. Pourquoi ne pas utiliser `mlx_pixel_put` ?

`mlx_pixel_put` dessine directement dans la fenêtre.

Mais pour Cub3D, tu dois dessiner des centaines de milliers de pixels par frame.

C'est trop lent.

Mauvais :

```c
mlx_pixel_put(...)
mlx_pixel_put(...)
mlx_pixel_put(...)
```

Mieux :

```text
écrire tous les pixels dans l'image
puis afficher l'image une seule fois
```

## 10. Charger une texture XPM

```c
void *tex;

tex = mlx_xpm_file_to_image(mlx, path, &width, &height);
if (!tex)
    return (error);
```

La texture devient une image MiniLibX.

Ensuite on récupère son `addr` avec `mlx_get_data_addr`.

## 11. Boucle MiniLibX

MiniLibX fonctionne avec une boucle :

```c
mlx_loop(mlx);
```

Quand tu appelles `mlx_loop`, le programme reste vivant et attend des événements.

Événements :

```text
clavier
souris
fermeture fenêtre
redessin
```

## 12. Hooks

Un hook est une fonction appelée quand un événement arrive.

Exemple clavier :

```c
mlx_hook(win, 2, 1L << 0, key_press, game);
```

Idée :

```text
si une touche est pressée
    appelle key_press(game)
```

## 13. Loop hook

```c
mlx_loop_hook(mlx, render_next_frame, game);
```

Cela demande à MiniLibX :

> appelle cette fonction régulièrement pendant la boucle.

Dans Cub3D, cette fonction :

```text
1. lit les touches actives
2. déplace le joueur
3. lance le raycasting
4. dessine l'image
5. affiche l'image
```

## 14. Fermeture propre

Quand l'utilisateur appuie sur ESC ou clique sur la croix, il faut :

```text
détruire les images
détruire la fenêtre
libérer la carte
libérer les chemins de texture
quitter
```

Exemple :

```c
mlx_destroy_image(mlx, img);
mlx_destroy_window(mlx, win);
```

Sur Linux, on peut aussi voir :

```c
mlx_destroy_display(mlx);
free(mlx);
```

## 15. Ordre conseillé d'initialisation

```text
mlx_init
    |
mlx_new_window
    |
mlx_new_image
    |
mlx_get_data_addr
    |
load textures
    |
setup hooks
    |
mlx_loop
```

## 16. Mini programme mental

```c
int main(void)
{
    void *mlx;
    void *win;

    mlx = mlx_init();
    win = mlx_new_window(mlx, 800, 600, "test");
    mlx_loop(mlx);
    return (0);
}
```

Ce programme ouvre une fenêtre vide.

Mais il ne sait pas encore dessiner.

## 17. Exercice

Réponds :

1. Pourquoi `mlx_init` doit être appelé avant `mlx_new_window` ?
2. Pourquoi `mlx_get_data_addr` est nécessaire ?
3. Pourquoi `mlx_pixel_put` est mauvais pour Cub3D ?
4. Que contient `line_length` ?
5. Pourquoi faut-il détruire les images avant de quitter ?
