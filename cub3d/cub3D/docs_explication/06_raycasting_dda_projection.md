# 6 — Raycasting, caméra, DDA et projection

[← Sommaire](../README_EXPLICATION.md)

## 6.1 L’illusion générale

Un rayon est une demi-droite partant du joueur dans une direction. Le programme associe exactement un rayon à chaque colonne de l’écran :

```text
                  mur
           #################
              /   |   \
             /    |    \
            /     |     \
           P------+------> direction
          gauche centre droite
```

```text
une colonne écran
      = un rayon
      = une première intersection avec un mur
      = une distance perpendiculaire
      = une hauteur de bande texturée
```

Le rayon ne dessine pas une ligne visible. Il mesure le monde. La bande verticale est une projection simplifiée d’un mur de hauteur constante.

## 6.2 Direction et plan caméra

`dir` pointe au centre du regard. `plane` est perpendiculaire et relie conceptuellement les extrémités gauche/droite de l’écran :

```text
plane gauche  <----------+----------> plane droite
                         P
                         |
                         v dir
```

La longueur `0.66` contrôle l’ouverture. Si elle grandit, les rayons extrêmes s’écartent davantage : champ de vision plus large, objets visuellement plus petits.

## 6.3 `camera_x` très lentement

Dans `init_ray` :

```c
r->camerax = 2.0 * x / WIN_W - 1;
```

Pour `WIN_W = 1280` :

1. `x / 1280` transforme la colonne en proportion proche de `[0,1[`.
2. Multiplier par 2 donne `[0,2[`.
3. Soustraire 1 donne `[-1,1[`.

| Colonne | Calcul | `camera_x` |
|---:|---|---:|
| 0 | `2×0/1280-1` | `-1` |
| 640 | `2×640/1280-1` | `0` |
| 1279 | `2×1279/1280-1` | `0.9984375` |

Le bord droit n’atteint pas exactement 1 car la dernière colonne est 1279, pas 1280. Le `2.0` force le calcul flottant ; sans lui, une division entière serait catastrophique.

## 6.4 Direction de chaque rayon

```c
raydirx = dirx + planex * camerax;
raydiry = diry + planey * camerax;
```

Pour un joueur regardant au nord, `dir=(0,-1)`, `plane=(0.66,0)` :

| Rayon | `camera_x` | direction |
|---|---:|---|
| gauche | -1 | `(-0.66,-1)` |
| centre | 0 | `(0,-1)` |
| droite | ≈1 | `(0.659,-1)` |

Ces rayons ne sont pas normalisés. C’est volontaire : leur paramétrage, combiné au plan caméra, permet à la distance DDA calculée de correspondre directement à une distance perpendiculaire de projection.

## 6.5 Pourquoi DDA

Avancer par minuscules pas (`position += rayon × 0.001`) demanderait beaucoup de tests et pourrait manquer un mur selon le pas. DDA, *Digital Differential Analyzer*, saute exactement d’une frontière de case à la suivante.

```text
      +---+---+---+---+
      | P | / |   |   |
      +---+/--+---+---+
      |  /|   | / | # |
      +-/ +---+/--+---+
      |   |  /|   | # |
      +---+-/-+---+---+
```

Il ne visite que les cases traversées.

## 6.6 Initialisation DDA

`mapx=(int)posx`, `mapy=(int)posy` sont entiers parce qu’ils désignent une case.

```c
deltadistx = fabs(1.0 / raydirx);
deltadisty = fabs(1.0 / raydiry);
```

`delta_dist_x` est la distance paramétrique entre deux frontières verticales successives du rayon. Un rayon presque horizontal traverse souvent les frontières X : petite delta X. Si `raydirx == 0`, la division flottante produit typiquement l’infini IEEE : le DDA ne choisira jamais X. Ce n’est pas une division entière ni un signal, mais cela dépend du comportement flottant attendu de la plateforme.

`stepx` vaut -1 si le rayon part vers X négatif, sinon +1. `sidedistx` mesure la distance depuis le joueur jusqu’à la **première** frontière verticale :

```text
vers -X : (posx - mapx) × deltadistx
vers +X : (mapx + 1 - posx) × deltadistx
```

Même logique sur Y.

## 6.7 Boucle DDA

Pseudo-code exact de `run_dda` :

```text
tant que hit == 0 :
    si sidedistx < sidedisty :
        sidedistx += deltadistx
        mapx += stepx
        side = 0
    sinon :
        sidedisty += deltadisty
        mapy += stepy
        side = 1
    si is_wall(mapx,mapy) : hit = 1
```

Comparer les side distances revient à demander : « quelle frontière le rayon rencontre-t-il en premier ? ». `side=0` signifie qu’il a changé X et touché une face verticale ; `side=1`, qu’il a changé Y et touché une face horizontale.

`is_wall` traite hors carte comme mur, garantissant théoriquement la terminaison même si la carte avait échappé au validateur.

## 6.8 Distance perpendiculaire et fish-eye

Après l’entrée dans la case mur, le DDA a déjà ajouté la prochaine delta. Le point d’impact se retrouve donc par :

```c
si side == 0 : perpwalldist = sidedistx - deltadistx;
sinon         : perpwalldist = sidedisty - deltadisty;
```

Cette valeur est le paramètre du rayon construit avec `dir + plane*camera_x`. Géométriquement, elle correspond à la profondeur mesurée perpendiculairement au plan caméra, et non à la longueur euclidienne du vecteur oblique.

```text
mur
########################
       A        B
       |       /
       |      / distance oblique plus longue
       |     /
       P---->
 profondeur perpendiculaire identique pour mur plat
```

Utiliser la longueur PA/PB ferait paraître les extrémités d’un mur plat plus éloignées et courberait visuellement le mur : effet fish-eye. La distance perpendiculaire garde une hauteur constante pour un mur parallèle à la caméra.

Le code protège `perpwalldist <= 0` en la remplaçant par `1e-6`.

## 6.9 De distance à hauteur

```c
lineheight = (int)(WIN_H / perpwalldist);
drawstart = -lineheight / 2 + WIN_H / 2;
drawend   =  lineheight / 2 + WIN_H / 2;
```

La division traduit la perspective inverse :

| Distance | Hauteur avec `WIN_H=720` | Bande théorique |
|---:|---:|---|
| 0.5 | 1440 | dépasse tout l’écran |
| 1.0 | 720 | écran entier |
| 1.5 | 480 | y=120 à 600 |
| 3.0 | 240 | y=240 à 480 |
| 6.0 | 120 | y=300 à 420 |

`drawstart` est limité à 0, `drawend` à 719. Important : `lineheight` conserve la hauteur théorique non coupée, nécessaire pour échantillonner la bonne portion verticale de texture.

> **À retenir** — DDA ne cherche pas tous les pixels du mur. Il trouve une case et une distance ; la projection transforme ensuite cette seule distance en une bande verticale entière.

