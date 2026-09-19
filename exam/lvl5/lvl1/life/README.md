# Life — comprendre l'exercice

Commence par [l'illustration interactive](./Illustration_life.html) pour voir
les commandes dessiner les cellules, puis comprendre pourquoi une génération
les transforme. Les boutons permettent d'avancer une action à la fois.

Ce guide suit le [sujet local](./subject%281%29.txt) et le
[code de référence](./life.c). L'objectif est de comprendre les étapes pour
pouvoir les reconstruire à l'examen avec des boucles `while` et des conditions.

Pour écrire le programme depuis un fichier vide, suis le
[guide pas à pas avec vérification après chaque étape](./Guide_pas_a_pas.md).
Il commence par les petits calculs, puis les utilise sur tout le plateau,
comme ton test d'un carré avant la recherche du plus grand carré dans BSQ.

Le sujet impose le comportement du programme. Le tableau à une dimension,
les noms des fonctions et l'utilisation de deux tableaux sont nos choix pour
réaliser ce comportement simplement. La partie 5 présente aussi la copie des
cases proposée pour ta version d'entraînement ; le code de référence utilise
encore un échange de pointeurs.

## 1. But du programme

Le programme doit :

1. créer un plateau vide ;
2. lire sur l'entrée standard des commandes qui permettent de dessiner des
   cellules vivantes ;
3. appliquer les règles du jeu de la vie pendant le nombre d'itérations
   demandé ;
4. afficher le plateau final.

Le programme s'utilise ainsi :

```bash
./life largeur hauteur iterations
```

Par exemple :

```bash
echo 'dxss' | ./life 3 3 1
```

Ici, le plateau fait 3 colonnes, 3 lignes, et le jeu de la vie est simulé
pendant une itération.

**Une itération est le calcul d'un nouveau plateau complet.** Les commandes
servent d'abord à dessiner. Le programme attend la fin de l'entrée pour faire
les itérations, puis affiche uniquement le plateau final.

Avec `0` itération, il affiche le dessin initial. Avec `2`, il calcule une
première génération, puis une deuxième à partir de la première.

Le sujet attend des fichiers `*.c` et éventuellement `*.h` : un seul fichier
`life.c` suffit. La sortie est du texte dans le terminal, avec exactement
`height` lignes de `width` caractères, chacune terminée par `\n`.

### Comprendre les arguments

Pour ce lancement :

```bash
./life 5 3 2
```

| Variable | Contenu | Signification |
|---|---|---|
| `argc` | `4` | Nom du programme et trois arguments. |
| `argv[0]` | `"./life"` | Nom utilisé pour lancer le programme. |
| `argv[1]` | `"5"` | Largeur : nombre de colonnes. |
| `argv[2]` | `"3"` | Hauteur : nombre de lignes. |
| `argv[3]` | `"2"` | Nombre de générations à calculer. |

`argv` contient des chaînes. `atoi` convertit une chaîne en entier :

```c
if (argc != 4)
    return (1);
width = atoi(argv[1]);
height = atoi(argv[2]);
iterations = atoi(argv[3]);
```

La vérification de `argc` se fait avant d'accéder aux trois arguments.
Le code vérifie ensuite que `width` et `height` sont strictement positifs et
que `iterations` est positif ou nul.

Le sujet local ne précise ni message d'erreur ni code de retour pour des
arguments invalides. Le `return (1)` est un choix de cette solution. `atoi`
ne valide pas à lui seul une chaîne entière : par exemple, `"3abc"` donne `3`.
Pour construire l'exercice, commence avec les arguments numériques prévus.

## 2. Comment fonctionne le stylo ?

On imagine un stylo placé au départ dans la case en haut à gauche :

```text
(0, 0) (1, 0) (2, 0) ...
(0, 1) (1, 1) (2, 1) ...
(0, 2) (1, 2) (2, 2) ...
  ...
```

Sa position est mémorisée avec deux variables :

- `x` représente la colonne ;
- `y` représente la ligne.

Dans ton `BSQ/Train/bsq2.c`, tes variables `x` et `y` ont les rôles inverses.
Pour Life, retiens bien **`x` horizontal et `y` vertical**, ou utilise les noms
`column` et `row` dans ta propre version.

Le stylo commence **levé**, donc ses premiers déplacements ne dessinent rien.
Ce fonctionnement est notamment confirmé par l'exemple `dxss` du sujet.

Les commandes possibles sont :

| Commande | Action | Modification |
|---|---|---|
| `w` | monter | `y--` |
| `a` | aller à gauche | `x--` |
| `s` | descendre | `y++` |
| `d` | aller à droite | `x++` |
| `x` | lever ou baisser le stylo | inversion de son état |

Quand le stylo est baissé :

- sa position actuelle est dessinée au moment où l'on appuie sur `x` ;
- chaque déplacement dessine ensuite la case d'arrivée.

Une cellule dessinée reçoit la valeur `1`, ce qui signifie qu'elle est vivante.
Repasser dessus la laisse à `1`. Lever le stylo arrête de dessiner et conserve
les cellules déjà tracées.

Le sujet ne donne pas de règle qui bloque les déplacements aux bords. Dans
cette solution, le stylo peut sortir du plateau : sa position continue de
changer, mais aucune case n'est dessinée tant qu'il reste dehors. Il peut
ensuite revenir dans le plateau. La vérification des limites se fait avant
d'accéder au tableau.

L'état du stylo est un entier : `0` signifie levé et `1` signifie baissé.
L'instruction `pen_down = !pen_down;` inverse cet état : `!0` vaut `1` et `!1`
vaut `0`.

### Exemple avec `dxss`

Le plateau fait 3 par 3 et le stylo part en `(0, 0)` :

1. `d` : il va en `(1, 0)`, mais il est encore levé ;
2. `x` : il est baissé et dessine `(1, 0)` ;
3. `s` : il descend et dessine `(1, 1)` ;
4. `s` : il descend et dessine `(1, 2)`.

Le dessin initial est donc une ligne verticale :

```text
 O 
 O 
 O 
```

### Lire les commandes et comprendre la fin de l'entrée

```c
char command;

while (read(0, &command, 1) > 0)
{
    /* Traiter la commande, puis dessiner si le stylo est baisse. */
}
```

Dans `read(0, &command, 1)` :

- `0` désigne l'entrée standard ;
- `&command` est l'adresse où `read` doit ranger le caractère reçu ;
- `1` demande de lire un seul octet, ce qui suffit pour ces commandes.

Avec cette taille de lecture, `read` renvoie `1` lorsqu'un caractère a été lu,
`0` à la fin de l'entrée, et `-1` en cas d'erreur. La boucle continue tant que
le résultat est positif. Le code de référence sort aussi de la boucle en cas
d'erreur de lecture ; il ne la traite pas séparément.

Dans `echo 'dxss' | ./life 3 3 1`, le symbole `|` envoie la sortie de `echo`
vers l'entrée de `life`. `echo` fournit `d`, `x`, `s`, `s`, puis `\n`, et
termine : `life` atteint alors la fin de l'entrée, appelée **EOF**.

Avec une saisie directe dans le terminal, Entrée termine une ligne, mais
la lecture continue. Pour signaler la fin, fais Entrée puis **Ctrl+D sur la
ligne vide** dans un terminal habituel. EOF est une fin de flux, pas un
caractère à comparer dans `command`.

Les caractères non reconnus, comme `\n`, ne changent ni la position ni l'état
du stylo. Dans le code, ils peuvent réécrire `1` sur la case courante si le
stylo est baissé : cela ne change pas le dessin.

## 3. Les règles du jeu de la vie

Le sujet nomme le jeu de la vie sans détailler ses règles. Voici les règles
classiques à connaître pour réaliser la simulation demandée.

Pour chaque cellule, on compte ses huit voisines possibles :

```text
1 2 3
4 X 5
6 7 8
```

`X` est la cellule étudiée. Elle ne doit pas être comptée parmi ses propres
voisines.

Les règles sont :

| État actuel | Nombre de voisines vivantes | État suivant |
|---|---:|---|
| vivante | 2 ou 3 | vivante |
| vivante | autre nombre | morte |
| morte | exactement 3 | vivante |
| morte | autre nombre | morte |

Toutes les positions situées hors du plateau sont considérées mortes.
Les diagonales comptent aussi parmi les voisines. Les bords ne se rejoignent
pas : sortir à gauche ne mène pas à la dernière colonne.

Dans l'exemple précédent, les trois cellules verticales deviennent trois
cellules horizontales après une itération :

```text
   
OOO
   
```

Après une seconde itération, elles redeviennent verticales. Cette forme est un
« oscillateur ».

Pour comprendre la première transformation :

- la cellule du haut n'a qu'une voisine vivante : elle meurt ;
- la cellule centrale en a deux : elle reste vivante ;
- la cellule du bas n'en a qu'une : elle meurt ;
- les cases mortes à gauche et à droite du centre ont chacune trois voisines
  vivantes : elles deviennent vivantes.

On doit donc parcourir **toutes les cases**, y compris les cases mortes,
puisqu'elles peuvent devenir vivantes.

## 4. Comment le plateau est stocké ?

Le code utilise un tableau à une dimension :

```c
int *board;
```

Il contient pourtant toutes les lignes du plateau. Pour convertir les
coordonnées `(x, y)` en une position dans ce tableau, on utilise :

```c
y * width + x
```

Pour un plateau de largeur 4 :

```text
Coordonnées : (0,0) (1,0) (2,0) (3,0) (0,1) (1,1) ...
Indices     :   0     1     2     3     4     5   ...
```

Le calcul `y * width` saute les `y` lignes précédentes ; `+ x` avance dans la
ligne choisie. Par exemple, pour une largeur de 4, la case `(1, 2)` a pour
indice `2 * 4 + 1`, donc `9` :

```text
           x=0  x=1  x=2  x=3
y=0         0    1    2    3
y=1         4    5    6    7
y=2         8    9   10   11
```

Une case contient :

- `0` si elle est morte ;
- `1` si elle est vivante.

Le tableau est créé avec `calloc`, qui remplit directement toute la mémoire
avec des zéros. Le plateau commence donc entièrement mort.

```c
board = calloc(width * height, sizeof(int));
```

Le premier argument est le nombre de cases et le second la taille d'une case.
`int *board` contient l'adresse du début de cette mémoire ; `board[index]`
permet de lire ou de modifier un entier dans cette mémoire.

Une fonction qui reçoit `int *board` reçoit une copie de cette adresse et
accède donc aux mêmes cases que `main`. Elle peut dessiner dans le plateau
avec `board[index] = 1;` sans devoir renvoyer le tableau.

Après une allocation, il faut vérifier que le résultat n'est pas `NULL`.
À la fin, `free(board)` libère le plateau. Comme il s'agit d'une seule
allocation, un seul `free` suffit pour ce tableau. On fait la même chose
pour `next` ; `free(NULL)` est autorisé lors du nettoyage d'un échec.

### Vérifier les limites et parcourir les cases

Une position est dans le plateau si :

```c
x >= 0 && x < width && y >= 0 && y < height
```

Pour une largeur de 4, les colonnes valides sont `0`, `1`, `2`, `3` :
`x == width` est déjà hors du tableau. Vérifie les coordonnées avant de lire
ou d'écrire la case.

Le parcours ressemble à tes doubles boucles de BSQ :

```c
y = 0;
while (y < height)
{
    x = 0;
    while (x < width)
    {
        /* Traiter board[y * width + x]. */
        x++;
    }
    y++;
}
```

Il faut remettre `x` à zéro au début de chaque ligne. Cette même forme de
boucle sert à calculer une génération et à afficher le plateau.

## 5. Pourquoi utiliser deux tableaux ?

Toutes les cellules doivent changer **en même temps** entre deux générations.

Si on modifiait directement `board`, les dernières cellules seraient calculées
à partir d'un mélange entre l'ancienne et la nouvelle génération. Le résultat
serait faux.

On utilise donc :

- `board` pour lire la génération actuelle ;
- `next` pour écrire la génération suivante.

### Pour ta version d'entraînement : recopier les cases

Après avoir calculé **toutes** les cases de `next`, recopie leur contenu dans
`board`. La boucle complète de simulation devient :

```c
while (iterations > 0)
{
    make_next_generation(board, next, width, height);
    i = 0;
    while (i < width * height)
    {
        board[i] = next[i];
        i++;
    }
    iterations--;
}
```

Pour utiliser cette variante dans `life.c`, remplace sa boucle de simulation
par ce bloc et remplace la déclaration `int *temporary;` par `int i;` dans
`main`. Les deux tableaux restent alloués jusqu'aux deux `free` de fin.

Cette copie demande un parcours supplémentaire du plateau. Elle permet de
suivre directement l'idée : **calculer le nouveau plateau en entier, puis
remplacer le contenu de l'ancien**.

### Dans le code de référence : échanger les pointeurs

Le `life.c` actuel utilise ces trois lignes à la place de la copie :

```c
temporary = board;
board = next;
next = temporary;
```

Cette opération ne copie aucun tableau. Elle change seulement le rôle de chacun.
`temporary` garde l'ancienne adresse de `board`, `board` reçoit celle du
plateau calculé et `next` récupère l'autre zone pour le prochain calcul.

Les deux méthodes donnent le même résultat. Choisis une seule méthode dans
ton programme.

Dans les deux cas, `next` n'a pas besoin d'être vidé, car **chaque case est
réécrite avec `0` ou `1`** lors du calcul suivant. Écrire uniquement les cases
vivantes laisserait d'anciennes valeurs dans les autres cases.

## 6. Rôle de chaque fonction

### `is_inside`

Vérifie que `(x, y)` appartient au plateau. Cette vérification sert pendant le
dessin et pendant le comptage des voisines.

### `draw_initial_board`

Lit une commande à la fois avec `read`, déplace le stylo, change son état avec
`x` et dessine les cellules vivantes.

La fin de ligne ajoutée par `echo` n'est pas une commande reconnue. Elle ne
déplace donc pas le stylo et ne pose aucun problème.

### `count_neighbors`

Parcourt le carré de 3 par 3 autour d'une cellule, ignore la cellule centrale et
additionne uniquement les voisines vivantes qui se trouvent dans le plateau.

Pour une cellule `(x, y)`, les coordonnées à examiner sont :

```text
(x-1, y-1)   (x, y-1)   (x+1, y-1)
(x-1, y)     (x, y)     (x+1, y)
(x-1, y+1)   (x, y+1)   (x+1, y+1)
```

Tu peux reprendre le raisonnement de ton `ft_square` : parcourir un petit
carré avec deux boucles. Ici, `neighbor_y` va de `y - 1` à `y + 1` inclus,
et `neighbor_x` de `x - 1` à `x + 1` inclus.

La condition suivante élimine seulement le centre :

```c
neighbor_x != x || neighbor_y != y
```

Elle signifie « au moins une coordonnée est différente ». Le voisin juste
au-dessus a le même `x`, mais un `y` différent : il doit compter. Utiliser
`&&` à cet endroit éliminerait aussi les voisins horizontaux et verticaux.

On vérifie ensuite que cette position est dans le plateau, avant d'accéder
à sa case. Comme les cases valent `0` ou `1`, l'instruction suivante ajoute
un au compteur uniquement quand la voisine est vivante :

```c
count += board[neighbor_y * width + neighbor_x];
```

Le compteur repart de `0` à chaque appel de `count_neighbors` et son résultat
est compris entre `0` et `8`.

### `make_next_generation`

Parcourt chaque cellule du plateau, appelle `count_neighbors`, puis applique les
règles du jeu de la vie pour écrire `0` ou `1` dans `next`.

En C, une comparaison produit `1` si elle est vraie, et `0` sinon. Ainsi :

```c
next[y * width + x] = (neighbors == 3);
```

écrit `1` si `neighbors` vaut `3`, et `0` dans tous les autres cas. C'est
la règle pour une case actuellement morte.

Pour une case actuellement vivante :

```c
next[y * width + x] = (neighbors == 2 || neighbors == 3);
```

écrit `1` avec deux ou trois voisines, sinon `0`. Tu peux écrire des
`if / else` qui affectent explicitement `1` et `0` si c'est plus facile
à reconstruire pour toi.

### `print_board`

Affiche exactement `width` caractères par ligne :

- `O` pour une cellule vivante ;
- un espace pour une cellule morte.

Elle ajoute ensuite `\n` à la fin de chaque ligne.

`putchar('O')` affiche la lettre O majuscule ; `putchar(' ')` affiche un espace.
Le tableau contient les nombres `0` et `1`, et la fonction d'affichage les
traduit en caractères. Un espace de fin de ligne est bien une case morte
à afficher, même s'il est peu visible dans le terminal.

### `main`

Le `main` effectue les étapes dans cet ordre :

1. vérifier le nombre d'arguments ;
2. convertir les arguments avec `atoi` ;
3. vérifier que les dimensions sont positives et les itérations non négatives ;
4. créer `board` et `next` avec `calloc` ;
5. lire et dessiner la configuration initiale ;
6. calculer toutes les générations demandées ;
7. afficher le résultat ;
8. libérer les deux tableaux avec `free`.

Si `iterations` vaut `0`, la boucle de simulation n'est jamais exécutée : le
programme affiche directement le dessin initial.

## 7. Fonctions autorisées

Le sujet autorise uniquement :

```text
atoi, read, putchar, malloc, calloc, realloc, free
```

Cette solution appelle seulement :

```text
atoi, read, putchar, calloc, free
```

Les autres fonctions présentes dans `life.c` sont nos propres fonctions et sont
donc autorisées.

Les en-têtes nécessaires aux appels de cette solution sont :

| En-tête | Fonctions utilisées |
|---|---|
| `<stdlib.h>` | `atoi`, `calloc`, `free` |
| `<unistd.h>` | `read` |
| `<stdio.h>` | `putchar` |

`static` devant une fonction limite sa visibilité à ce fichier C. Il ne
conserve pas automatiquement les valeurs de ses variables locales.

## 8. Compilation et tests

Les commandes suivantes se lancent depuis le dossier `life`.
Compiler avec les avertissements transformés en erreurs :

```bash
cc -Wall -Wextra -Werror life.c -o life
```

Tester le dessin initial :

```bash
echo 'dxss' | ./life 3 3 0
```

Tester une itération :

```bash
echo 'dxss' | ./life 3 3 1
```

Pour rendre les espaces et les fins de ligne visibles :

```bash
echo 'dxss' | ./life 3 3 1 | cat -e
```

Le caractère `$` affiché par `cat -e` montre simplement la fin d'une ligne. Il
ne fait pas partie de la sortie du programme.

Pour la dernière commande, la sortie attendue avec `cat -e` est :

```text
   $
OOO$
   $
```

Il y a bien trois espaces avant `$` sur la première et la dernière ligne.
Pour compter les caractères, chaque ligne normale contient `width` cases
plus son retour à la ligne.

Quelques essais à utiliser pendant ton entraînement :

| Commande | Résultat attendu |
|---|---|
| `echo '' \| ./life 4 2 0` | Deux lignes de quatre espaces. |
| `echo 'x' \| ./life 1 1 0` | Une ligne contenant `O`. |
| `echo 'x' \| ./life 1 1 1` | Une ligne contenant un espace : la cellule isolée meurt. |
| `echo 'dxss' \| ./life 3 3 2` | Retour aux trois cellules verticales. |
| `echo 'xdsaw' \| ./life 2 2 5` | Deux lignes `OO` : le bloc de quatre cellules reste stable. |
| `echo 'axdd' \| ./life 3 2 0` | Première ligne `OO `, deuxième ligne de trois espaces : le stylo revient dans le plateau. |

## 9. Les erreurs classiques à éviter

- oublier que le stylo commence levé ;
- oublier de dessiner la position où le stylo est baissé avec `x` ;
- empêcher complètement le stylo de se déplacer lorsqu'il sort du plateau ;
- compter la cellule centrale parmi ses propres voisines ;
- considérer une case extérieure comme vivante ;
- modifier le plateau actuel pendant le calcul d'une génération ;
- oublier que zéro itération signifie qu'on affiche seulement le dessin ;
- ne pas afficher les espaces situés à la fin des lignes ;
- oublier le retour à la ligne après chaque ligne ;
- oublier de libérer les deux tableaux.

## 10. Méthode rapide à retenir pour l'examen

Avec la variante par copie, la méthode à retenir est :

> Je dessine dans un premier tableau, je calcule chaque génération dans un
> second tableau, je recopie le résultat et je recommence. À la fin, j'affiche.

Pour construire ton programme progressivement, compile après chaque étape :

1. **Préparer `main`.** Vérifie `argc`, récupère les trois nombres, vérifie
   les dimensions et les itérations, alloue les deux tableaux et prévois les
   `free`. Vérifie les résultats des allocations avant d'utiliser les tableaux.
2. **Écrire l'affichage.** Parcours les lignes puis les colonnes avec deux
   `while`. Affiche le plateau encore vide : `./life 4 2 0` doit produire
   deux lignes de quatre espaces à ce stade.
3. **Ajouter le dessin.** Écris la vérification des limites et la boucle
   `read`. Appelle le dessin avant l'affichage. Teste avec `0` itération :
   `echo 'dxss' | ./life 3 3 0` doit donner la colonne de trois cellules.
4. **Écrire le comptage des voisines.** Fais le parcours de 3 par 3, ignore
   le centre et les positions extérieures. Pour le dessin précédent, les
   cellules vivantes du haut, du centre et du bas ont respectivement `1`, `2`
   et `1` voisines vivantes. Tu peux examiner ces valeurs au débogueur ; si tu
   ajoutes un affichage de contrôle, retire-le avant de vérifier la sortie.
5. **Calculer une génération.** Parcours toutes les cases, appelle le
   comptage et écris un `0` ou un `1` dans chaque case de `next`. Pour un
   premier essai, calcule une seule génération et affiche `next` : le dessin
   `dxss` doit devenir horizontal.
6. **Répéter les générations.** Remplace l'essai d'une génération par la
   boucle de la partie 5 : calcul, copie, puis `iterations--`. Après la
   boucle, affiche `board`. Vérifie les cas `0`, `1` et `2` itérations,
   puis la cellule isolée et le bloc stable.

Place chaque fonction au-dessus de celles qui l'appellent, ou déclare son
prototype avant l'appel. Si tu compiles avec `-Werror`, une fonction `static`
définie mais jamais appelée peut bloquer la compilation : intègre-la à son
appelant au même stade, ou utilise-la dans ton essai temporaire.

Les trois points à savoir expliquer sans regarder le code sont :

- **`y * width + x`** : sauter les lignes précédentes, puis avancer dans la
  ligne courante ;
- **les huit voisines** : parcourir le carré de 3 par 3, ignorer le centre,
  vérifier les limites et additionner les cases vivantes ;
- **les deux tableaux** : lire uniquement l'ancienne génération pendant le
  calcul complet de la suivante, puis recopier.
