# 7 — Textures et exemple complet d’une frame

[← Sommaire](../README_EXPLICATION.md)

## 7.1 Choisir la texture de face

`pick_texture`, dans `render/draw.c`, combine `side` et le signe du rayon :

| Impact | Sens du rayon | Face vue | Texture |
|---|---|---|---|
| `side=0`, frontière verticale | `raydirx > 0` | ouest du mur | `TEX_WE` |
| `side=0` | `raydirx <= 0` | est | `TEX_EA` |
| `side=1`, frontière horizontale | `raydiry > 0` | nord | `TEX_NO` |
| `side=1` | `raydiry <= 0` | sud | `TEX_SO` |

Un rayon allant vers l’est atteint le côté ouest de la case mur, comme une personne arrivant devant la façade ouest d’un bâtiment.

## 7.2 Trouver la colonne dans la texture

`wall_texx` calcule le point d’impact le long de la face :

```c
si side == 0:
    wallx = posy + perpwalldist * raydiry;
sinon:
    wallx = posx + perpwalldist * raydirx;
wallx -= floor(wallx);
texx = (int)(wallx * tex->w);
```

Sur une face verticale, la variation utile est Y ; sur une face horizontale, X. Retirer `floor` conserve seulement la fraction dans `[0,1[`. Si `wallx=5.25` et texture large de 64 pixels, `texx=(int)(0.25×64)=16`.

```text
face du mur : 0.00 -------------------------- 1.00
                         ^ impact 0.25
texture     : colonne 0 ----- 16 ------------ 63
```

Deux orientations inversent ensuite `texx` avec `tex->w - texx - 1`. Sans ce miroir, certaines faces montreraient l’image à l’envers par rapport aux autres.

## 7.3 Échantillonnage vertical

La texture entière doit tenir dans `lineheight` pixels écran. Le pas vertical vaut :

```text
step = texture_height / lineheight
```

Pour une texture de 64 et une bande de 480 : `step = 0.133333`. Plusieurs pixels écran liront donc le même texel, ce qui agrandit le mur proche. Pour une bande de 32 : `step=2`, un texel sur deux est sauté, ce qui réduit le mur éloigné.

La position initiale :

```c
pos = (drawstart - WIN_H / 2.0 + lineheight / 2.0)
    * (tex->h / (double)lineheight);
```

Si la bande théorique commence hors écran, `drawstart` a été ramené à 0. Cette formule avance alors dans la texture pour ne dessiner que la partie centrale visible au lieu de recommencer à sa première ligne.

Pour chaque `y`, `texy=(int)pos`, borné entre 0 et `h-1`, puis `pos += step`. La couleur vient de `tex_pixel`, puis va dans `put_pixel(frame,x,y,color)`.

## 7.4 Couleurs unies du fond

Les RGB analysés deviennent `0x00RRGGBB`. Les décalages déplacent chaque composante dans son octet :

```text
R = 220 = 0xDC --> 0x00DC0000 après << 16
G = 100 = 0x64 --> 0x00006400 après << 8
B =   0 = 0x00 --> 0x00000000
OU binaire            0x00DC6400
```

`draw_background` remplit d’abord la moitié haute avec `ceil_color` et la moitié basse avec `floor_color`. Il n’y a pas de texture ni de perspective pour ces surfaces.

## 7.5 Exemple complet d’une colonne

Prenons cette carte cohérente avec le code :

```text
111111
100001
10N001
100001
111111
```

Après `find_player` : position `(2.5,2.5)`, direction `(0,-1)`, plan `(0.66,0)`. Étudions la colonne centrale `x=640` de l’écran 1280 × 720.

### 1. Caméra et rayon

```text
camera_x = 2×640/1280 - 1 = 0
raydir   = (0,-1) + (0.66,0)×0 = (0,-1)
map      = ((int)2.5,(int)2.5) = (2,2)
```

### 2. Deltas et premiers côtés

```text
delta_x = |1/0| = +inf
delta_y = |1/-1| = 1
step_x  = +1 (branche else, mais X ne sera jamais choisi)
step_y  = -1
side_x  = (3 - 2.5) × inf = inf
side_y  = (2.5 - 2) × 1 = 0.5
```

### 3. Marche DDA

- `0.5 < inf` côté Y : `side_y=1.5`, `mapy=1`, case `(2,1)='0'`, continuer.
- encore Y : `side_y=2.5`, `mapy=0`, case `(2,0)='1'`, mur. `side=1`.

### 4. Distance et bande

```text
perpwalldist = side_y - delta_y = 2.5 - 1 = 1.5
lineheight   = 720 / 1.5 = 480
drawstart    = -240 + 360 = 120
drawend      =  240 + 360 = 600
```

### 5. Texture

Le rayon va vers Y négatif et `side=1`, donc texture sud `TEX_SO`.

```text
wallx = posx + distance × raydirx = 2.5 + 1.5×0 = 2.5
fraction = 0.5
```

Avec une texture hypothétique 64×64, `texx=32`, puis miroir car `side=1` et `raydiry<0`: `texx=64-32-1=31`.

```text
pos initial = (120 - 360 + 240) × (64/480) = 0
step = 64/480 = 0.133333
```

À `y=120`, le pixel vient de `(31,0)`. Aux lignes suivantes, `pos` avance de 0.1333. Vers `y=360`, il lit environ la ligne texture 32. À `y=600`, il atteint la fin de texture. La colonne est écrite sur le fond déjà coloré.

### 6. Frame entière

`render_frame` répète ce calcul pour `x=0` à `1279`. Les rayons de gauche/droite frappent potentiellement d’autres cases ou plus loin, donc leurs hauteurs et `texx` diffèrent. Enfin `mlx_put_image_to_window` affiche l’image en une opération.

## 7.6 Trajet d’un rayon dans la petite carte

Pour le rayon central nord :

```text
 y=0  1 1 X 1 1 1     X = mur touché, case (2,0)
 y=1  1 0 ↑ 0 0 1     case traversée (2,1)
 y=2  1 0 P 0 0 1     départ (2.5,2.5)
 y=3  1 0 0 0 0 1
 y=4  1 1 1 1 1 1
          x=2
```

Après une rotation, `raydirx` n’est plus zéro : le DDA alterne frontières X et Y selon les deux side distances, et le point d’impact se déplace le long du mur, changeant `texx`.

## 7.7 Risques de texture

- `mlx_get_data_addr` fournit `bpp/endian`, mais `tex_pixel` suppose une lecture 32 bits native.
- `wall_texx` est normalement dans les limites grâce à la fraction `[0,1[`, et `tex_pixel` protège tout écart.
- Une texture de hauteur zéro rendrait les calculs incohérents, mais un XPM MLX valide devrait avoir des dimensions positives.
- Les chemins acceptent n’importe quelle extension au parsing ; l’erreur apparaît seulement au chargement MLX.

