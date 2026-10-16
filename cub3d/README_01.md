# README_01 — Parsing du fichier `.cub`

## 1. C'est quoi le parsing ?

Parser veut dire :

> lire du texte et le transformer en données utilisables par le programme.

Dans Cub3D, on lit un fichier `.cub`.

Exemple :

```text
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 225,30,0

111111
100001
10N001
100001
111111
```

Le programme doit transformer ce texte en mémoire :

```text
texture nord  -> "./textures/north.xpm"
texture sud   -> "./textures/south.xpm"
texture ouest -> "./textures/west.xpm"
texture est   -> "./textures/east.xpm"

floor color   -> 220,100,0
ceiling color -> 225,30,0

map:
111111
100001
10N001
100001
111111
```

## 2. Pourquoi le parsing est difficile ?

Parce que le correcteur peut tester plein de fichiers invalides.

Exemples invalides :

```text
NO
```

```text
NO ./textures/north.xpm
NO ./textures/other.xpm
```

```text
F 300,0,0
```

```text
1111
10N1
1000
1111
```

Dans le dernier exemple, la carte est ouverte.

## 3. Ouvrir le fichier

On utilise souvent `open`.

```c
int fd;

fd = open(path, O_RDONLY);
if (fd < 0)
    return (error);
```

### `open`

`open` demande au système d'exploitation :

> donne-moi un descripteur de fichier pour lire ce fichier.

Un descripteur de fichier est un nombre.

```text
fd = 3
```

Pourquoi pas 0, 1 ou 2 ?

Parce que :

```text
0 = stdin
1 = stdout
2 = stderr
```

Donc le premier fichier ouvert reçoit souvent `3`.

## 4. Lire ligne par ligne

À 42, on utilise souvent `get_next_line`.

```c
line = get_next_line(fd);
```

La fonction retourne une ligne allouée avec `malloc`.

Donc il faudra faire :

```c
free(line);
```

Schéma mémoire :

```text
line
 |
 v
+------------------------------+
| "NO ./textures/north.xpm\n\0" |
+------------------------------+
```

## 5. Identifier le type de ligne

Une ligne peut être :

```text
NO texture nord
SO texture sud
WE texture ouest
EA texture est
F couleur sol
C couleur plafond
ligne de carte
ligne vide
```

Pseudo-code :

```text
si ligne commence par "NO "
    lire texture nord
sinon si ligne commence par "SO "
    lire texture sud
sinon si ligne commence par "WE "
    lire texture ouest
sinon si ligne commence par "EA "
    lire texture est
sinon si ligne commence par "F "
    lire couleur sol
sinon si ligne commence par "C "
    lire couleur plafond
sinon si ligne contient 0/1/N/S/E/W/espace
    lire carte
sinon
    erreur
```

## 6. Parser une texture

Ligne :

```text
NO ./textures/north.xpm
```

On veut récupérer :

```text
"./textures/north.xpm"
```

En C, on peut avancer après les deux lettres :

```c
line + 2
```

Mais attention aux espaces.

Exemple :

```text
NO        ./textures/north.xpm
```

Il faut skip les espaces.

Pseudo-code :

```text
i = 2
tant que line[i] est un espace
    i++
path = strdup(line + i)
```

## 7. Vérifier les doublons

Si `NO` apparaît deux fois, c'est invalide.

Structure :

```c
typedef struct s_texture_path
{
    char *north;
    char *south;
    char *west;
    char *east;
}   t_texture_path;
```

Validation :

```c
if (game->texture.north != NULL)
    return (error_duplicate_texture);
game->texture.north = ft_strdup(path);
```

Mémoire :

```text
game.texture.north
        |
        v
+------------------------+
| "./textures/north.xpm" |
+------------------------+
```

## 8. Parser une couleur

Ligne :

```text
F 220,100,0
```

On veut trois nombres :

```text
R = 220
G = 100
B = 0
```

Règles :

- il doit y avoir exactement 3 valeurs ;
- chaque valeur doit être entre 0 et 255 ;
- pas de lettres ;
- pas de valeur vide.

Invalides :

```text
F 220,100
F 220,100,0,5
F 300,100,0
F 220,,0
F a,b,c
```

## 9. Stocker une couleur

MiniLibX utilise souvent un entier pour représenter la couleur.

Formule classique :

```c
color = (r << 16) | (g << 8) | b;
```

Exemple :

```text
R = 220 = 0xDC
G = 100 = 0x64
B = 0   = 0x00
```

En mémoire binaire simplifiée :

```text
R        G        B
11011100 01100100 00000000
```

En hexadécimal :

```text
0xDC6400
```

## 10. Parser la carte

La carte commence après les textures et les couleurs.

Exemple :

```text
111111
100001
10N001
100001
111111
```

On peut stocker chaque ligne dans une liste temporaire, puis convertir en `char **`.

```text
char **map

map[0] -> "111111"
map[1] -> "100001"
map[2] -> "10N001"
map[3] -> "100001"
map[4] -> "111111"
map[5] -> NULL
```

En mémoire :

```text
map
 |
 v
+--------+      +----------+
| map[0] | ---> | "111111" |
+--------+      +----------+
| map[1] | ---> | "100001" |
+--------+      +----------+
| map[2] | ---> | "10N001" |
+--------+      +----------+
| NULL   |
+--------+
```

## 11. Trouver le joueur

Pendant la lecture de la carte, on cherche :

```text
N S E W
```

Il doit y en avoir exactement un.

Si on trouve `N` :

```c
player.x = colonne + 0.5;
player.y = ligne + 0.5;
player.dir_x = 0;
player.dir_y = -1;
```

Pourquoi `+ 0.5` ?

Parce que le joueur doit être au centre de la case.

```text
case (2, 3)

+-------+
|       |
|   P   |
|       |
+-------+

x = 2.5
y = 3.5
```

## 12. Remplacer le joueur par `0`

Après avoir enregistré la position, on peut remplacer `N` par `0`.

Avant :

```text
10N001
```

Après :

```text
100001
```

Pourquoi ?

Parce que la carte doit contenir uniquement le terrain.

Le joueur est stocké ailleurs :

```text
map      -> terrain
player   -> position et direction
```

## 13. Vérifier que la carte est fermée

Une carte est fermée si le joueur ne peut pas sortir dans le vide.

Exemple valide :

```text
11111
10001
10N01
10001
11111
```

Exemple invalide :

```text
11111
10001
10N00
10001
11111
```

Le côté droit est ouvert.

## 14. Problème des espaces

Dans Cub3D, les espaces peuvent exister dans la carte.

Exemple :

```text
111111
1N0001
111 11
```

Un espace n'est pas une case jouable.

Si un `0` touche un espace, la carte est souvent considérée ouverte.

Schéma :

```text
111 11
  ^
  espace
```

## 15. Technique de validation simple

Pour chaque case jouable (`0`, `N`, `S`, `E`, `W`) :

vérifier les 4 voisins :

```text
haut
bas
gauche
droite
```

Si un voisin est hors carte ou espace, erreur.

```text
   haut
    |
gauche - case - droite
    |
   bas
```

## 16. Exercice

Pour chaque carte, dis si elle est valide.

Carte A :

```text
111
1N1
111
```

Carte B :

```text
111
1N0
111
```

Carte C :

```text
11111
1N001
111 1
11111
```

Carte D :

```text
11111
1N001
11111
```
