# README_00 — Comprendre Cub3D avant de coder

## 1. C'est quoi Cub3D ?

Cub3D est un projet de l'École 42 où tu dois créer une vue 3D à partir d'une carte 2D.

Important :

Cub3D ne crée pas une vraie 3D avec des objets 3D, des triangles, des modèles, des shaders, etc.

Cub3D utilise une technique ancienne appelée **raycasting**.

Le raycasting donne l'impression d'être dans un monde 3D alors que le programme travaille surtout avec une carte 2D.

## 2. La carte 2D

Exemple de carte :

```text
111111111
100000001
100N00001
100000001
111111111
```

Chaque caractère veut dire quelque chose :

```text
1 = mur
0 = sol vide
N = joueur tourné vers le nord
S = joueur tourné vers le sud
E = joueur tourné vers l'est
W = joueur tourné vers l'ouest
```

Vue du dessus :

```text
+---------+
|#########|
|#       #|
|#   ↑   #|
|#       #|
|#########|
+---------+
```

Le joueur est dans une case de la carte.

Il ne voit pas la carte du dessus dans le jeu final. Mais le programme, lui, utilise cette carte pour savoir où sont les murs.

## 3. L'illusion 3D

Le joueur regarde dans une direction.

Le programme envoie beaucoup de rayons devant lui.

Chaque rayon avance dans la carte jusqu'à toucher un mur.

Schéma :

```text
Vue du dessus

############
#          #
#    P---->#  rayon qui touche un mur
#   /|\    #
#  / | \   #
############
```

Chaque rayon correspond à une colonne verticale sur l'écran.

Si un rayon touche un mur proche, on dessine une grande colonne.

Si un rayon touche un mur loin, on dessine une petite colonne.

```text
Mur proche       Mur loin

█████            ██
█████            ██
█████            ██
█████            ██
█████            ██
```

Donc l'écran est construit colonne par colonne.

## 4. Le pipeline complet

Un pipeline, c'est l'ordre logique des grandes étapes.

```text
Lancer le programme
        |
        v
Lire le fichier .cub
        |
        v
Vérifier les textures, couleurs, carte
        |
        v
Créer les structures en mémoire
        |
        v
Initialiser MiniLibX
        |
        v
Créer une fenêtre
        |
        v
Charger les textures
        |
        v
Entrer dans la boucle principale
        |
        v
Lire clavier / souris
        |
        v
Déplacer le joueur
        |
        v
Lancer les rayons
        |
        v
Dessiner l'image
        |
        v
Afficher l'image dans la fenêtre
```

## 5. Pourquoi on ne dessine pas directement dans la fenêtre ?

Avec MiniLibX, tu pourrais dessiner pixel par pixel dans la fenêtre avec `mlx_pixel_put`.

Mais c'est lent.

La bonne méthode :

1. créer une image en mémoire ;
2. modifier les pixels de cette image ;
3. envoyer l'image complète dans la fenêtre.

Schéma :

```text
Mémoire RAM

image.addr
   |
   v
+-----------------------+
| pixel pixel pixel ... |
| pixel pixel pixel ... |
| pixel pixel pixel ... |
+-----------------------+

Puis :

mlx_put_image_to_window(...)
```

## 6. Les grands blocs du projet

Un Cub3D propre peut être découpé ainsi :

```text
src/
├── main.c
├── parsing/
│   ├── parse_file.c
│   ├── parse_texture.c
│   ├── parse_color.c
│   └── parse_map.c
├── validation/
│   ├── check_map.c
│   └── flood_fill.c
├── mlx/
│   ├── init_mlx.c
│   ├── image.c
│   └── hooks.c
├── raycasting/
│   ├── ray.c
│   ├── dda.c
│   ├── wall.c
│   └── render.c
├── movement/
│   ├── move.c
│   └── collision.c
└── cleanup/
    └── free_game.c
```

## 7. Le rôle de `main`

`main` doit rester simple.

Il ne doit pas contenir toute la logique.

Exemple d'idée :

```c
int main(int argc, char **argv)
{
    t_game game;

    check_args(argc, argv);
    init_game(&game);
    parse_cub_file(&game, argv[1]);
    validate_game(&game);
    init_mlx(&game);
    load_textures(&game);
    start_loop(&game);
    free_game(&game);
    return (0);
}
```

Même sans connaître les fonctions, tu peux lire l'histoire :

```text
1. je vérifie les arguments
2. je prépare la structure
3. je lis le fichier
4. je valide
5. j'ouvre MiniLibX
6. je charge les textures
7. je lance le jeu
8. je libère
```

## 8. Mémoire globale du programme

Cub3D a souvent une grosse structure centrale :

```c
typedef struct s_game
{
    t_map       map;
    t_player    player;
    t_mlx       mlx;
    t_texture   texture;
}   t_game;
```

En mémoire :

```text
t_game game
+----------------------+
| map                  |
|  - char **grid       |
|  - width             |
|  - height            |
+----------------------+
| player               |
|  - x                 |
|  - y                 |
|  - dir_x             |
|  - dir_y             |
+----------------------+
| mlx                  |
|  - mlx_ptr           |
|  - win_ptr           |
|  - img               |
+----------------------+
| texture              |
|  - north             |
|  - south             |
|  - east              |
|  - west              |
+----------------------+
```

Pourquoi une structure centrale ?

Parce que beaucoup de fonctions ont besoin des mêmes informations.

Exemple :

- le raycasting a besoin de la position du joueur et de la carte ;
- le rendu a besoin de l'image MLX ;
- les collisions ont besoin de la carte ;
- le nettoyage a besoin de tout libérer.

## 9. Les erreurs à éviter dès le début

### Erreur 1 : coder le raycasting avant le parsing

Mauvaise idée.

Le raycasting dépend d'une carte valide.

Ordre conseillé :

```text
parsing -> validation -> mlx -> raycasting
```

### Erreur 2 : utiliser des variables globales

À 42, il faut éviter.

Passe une structure `t_game *game` aux fonctions.

### Erreur 3 : ne pas penser aux erreurs

Chaque `malloc`, chaque ouverture de fichier, chaque chargement d'image peut échouer.

Exemple :

```c
ptr = malloc(sizeof(t_game));
if (!ptr)
    return (error);
```

### Erreur 4 : ne pas libérer la mémoire en cas d'erreur

Si le parsing échoue au milieu, il faut libérer ce qui a déjà été alloué.

## 10. Mini-exercice

Prends cette carte :

```text
11111
10001
10N01
10001
11111
```

Réponds :

1. Où est le joueur ?
2. Est-ce que la carte est fermée ?
3. Que représente `N` ?
4. Pourquoi le programme peut remplacer `N` par `0` après avoir enregistré la position du joueur ?
5. Pourquoi un rayon doit s'arrêter quand il touche `1` ?
