# 5 — Mathématiques, mouvements et collisions

[← Sommaire](../README_EXPLICATION.md)

## 5.1 Vecteurs depuis zéro

Un vecteur 2D est une paire `(x,y)` qui décrit une direction et une longueur. `(1,0)` pointe à droite, `(0,-1)` vers le haut de la carte, `(0.6,0.8)` en diagonale.

Sa longueur est :

```text
longueur = sqrt(x² + y²)
```

La longueur de `(0.6,0.8)` est `sqrt(0.36 + 0.64) = 1`. Un vecteur de longueur 1 est **normalisé**. Les quatre directions initiales du joueur le sont. Cela permet à `MOVE_SPEED` de représenter directement une distance constante.

Normaliser `(x,y)` signifie le diviser par sa longueur. Le code ne le fait pas à chaque frame : une matrice de rotation conserve théoriquement la longueur.

## 5.2 Angles, radians et trigonométrie

Un tour fait 360 degrés ou `2π` radians. Donc :

```text
radians = degrés × π / 180
degrés  = radians × 180 / π
```

`ROT_SPEED = 0.045 rad` vaut environ `2.58°`. `cos(angle)` donne la composante horizontale d’une direction unitaire ; `sin(angle)` sa composante verticale dans le repère mathématique. La tangente relie angle et ouverture : le demi-champ de vision est `atan(longueur_du_plan)`.

## 5.3 Rotation 2D réelle

`rotate_player` applique :

```text
nouveau_x = ancien_x × cos(a) - ancien_y × sin(a)
nouveau_y = ancien_x × sin(a) + ancien_y × cos(a)
```

Elle le fait au vecteur `dir` et au vecteur `plane`, afin qu’ils restent perpendiculaires et que le champ de vision ne change pas.

Exemple : direction `(1,0)`, rotation de 90° (`π/2`) :

```text
cos(π/2) ≈ 0 ; sin(π/2) = 1
x' = 1×0 - 0×1 = 0
y' = 1×1 + 0×0 = 1
```

La nouvelle direction est `(0,1)`.

Pourquoi sauver `old_dirx` ? Après le calcul de `p->dirx`, l’ancienne valeur serait perdue. Or la formule de `diry` exige **ancien_x**, pas `nouveau_x`. Même raison pour `old_planex`.

## 5.4 Mouvements dans `apply_move`

Avec direction `(dirx,diry)` :

| Touche | Vecteur ajouté |
|---|---|
| W | `(dirx, diry) × 0.07` |
| S | `(-dirx, -diry) × 0.07` |
| A | `(diry, -dirx) × 0.07` |
| D | `(-diry, dirx) × 0.07` |

Les vecteurs latéraux sont des rotations à ±90° de la direction.

Exemple vers l’est : position `(3.5,2.5)`, direction `(1,0)` :

```text
W : (3.5 + 1×0.07, 2.5 + 0×0.07) = (3.57,2.5)
S : (3.43,2.5)
A : (3.5,2.43)
D : (3.5,2.57)
```

Ici Y positif descend dans les lignes. Pour un joueur `N`, W diminue `posy`.

## 5.5 Position réelle contre case

La carte ne connaît que des indices entiers ; le joueur glisse dans cet espace continu :

```text
case x=3
3.0              3.5              4.0
|----------------P----------------|
```

Le cast `(int)3.57` donne 3. Comme le validateur et les collisions empêchent des coordonnées négatives, la troncature se comporte comme `floor`. Pour une valeur négative, `(int)-0.2 == 0` alors que `floor(-0.2) == -1`; `is_wall` protège normalement l’accès au vide avant que ce cas devienne stable.

## 5.6 Collision axe par axe

`move_player(game,mvx,mvy)` calcule `nx = posx + mvx` et `ny = posy + mvy`. Il teste ensuite :

```c
if (!is_wall(game, (int)nx, (int)posy))
    posx = nx;
if (!is_wall(game, (int)posx, (int)ny))
    posy = ny;
```

Le second test emploie éventuellement le X déjà mis à jour. Si X est bloqué mais Y libre, Y change quand même : le joueur glisse le long du mur au lieu de rester collé.

```text
11111
10P11   déplacement diagonal bas-droite
10001   X est bloqué, Y est libre
11111   résultat : glissement vers le bas
```

Dans l’obligatoire, `is_wall` retourne vrai pour hors limites, fin d’une ligne irrégulière, espace, mur et en pratique tout caractère différent de `0`. Après parsing, le symbole joueur a déjà été remplacé par `0`.

## 5.7 Limites du modèle de collision

- Le joueur est un **point**, sans rayon. Il peut se rapprocher arbitrairement d’un mur.
- Seule la case de la destination finale est testée. Avec la vitesse actuelle `0.07 < 1`, on ne saute pas normalement une case entière ; une vitesse beaucoup plus grande pourrait traverser un mur mince.
- Près d’un coin, le test séparé et l’absence de marge peuvent permettre une sensation de clipping visuel, sans pénétrer la case mur.
- La vitesse dépend des événements KeyPress, pas du temps. Elle varie donc avec l’auto-répétition et la machine plutôt qu’avec un delta time.

Une collision plus robuste testerait plusieurs points autour d’un rayon de joueur, par exemple `pos ± 0.2`, tout en gardant X/Y séparés.

> **À retenir** — La position est continue, mais la décision « mur ou non » est discrète : le cast vers `int` choisit la case à interroger.

## 5.8 Petite carte pratique

```text
111111
100001
10N001
100001
111111
```

Le `N` se trouve à l’indice `(x=2,y=2)` ; après parsing, joueur `(2.5,2.5)`, direction `(0,-1)`. Autour : gauche `(1,2)=0`, droite `(3,2)=0`, haut `(2,1)=0`, bas `(2,3)=0`.

- W donne `(2.5,2.43)` ; la case `(2,2)` est libre.
- Plusieurs W font entrer dans `(2,1)` ; en approchant `y=1.0`, le prochain pas vers `(2,0)` est refusé car c’est `1`.
- Flèche droite applique `+0.045`; direction approximative `(0.045,-0.999)`. Le regard tourne légèrement vers l’est tout en restant presque nord.

