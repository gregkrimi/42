# Life — reconstruire ta solution de Train, pas à pas

Ce guide reprend [ton code dans Train](./Train/life.c) et suit le
[sujet local](./subject%281%29.txt). Il garde ta manière de faire :

- une structure `t_board` pour les dimensions et le nombre d'itérations ;
- tes constantes `valid`, `error`, `down`, `up`, `alive` et `dead` ;
- un plateau `int **board`, alloué ligne par ligne ;
- `x` pour la ligne et `y` pour la colonne ;
- huit conditions explicites pour compter les voisines ;
- une copie du plateau **avant** le calcul de chaque génération ;
- tes fonctions, jusqu'à `ft_solve` qui rassemble les opérations.

Le [README](./README.md) explique une autre implémentation, avec un tableau
à une dimension et d'autres noms de fonctions. Pour reconstruire **ta
solution**, suis les conventions de ce guide.

La progression ci-dessous permet de tester chaque morceau séparément. Les
versions temporaires sont indiquées ; à la fin, tu retrouves la logique de
ton fichier actuel. Ton fichier `Train/life.c` n'a pas été modifié pendant
cette relecture.

## Comment utiliser le guide

Les commandes se lancent depuis `life/Train`. Ton exercice étant déjà écrit,
tu peux lire les étapes en le comparant au guide. Si tu veux le refaire,
utilise un autre dossier d'entraînement pour conserver ta version actuelle.

Après chaque étape, compile :

```bash
cc -Wall -Wextra -Werror -std=c99 life.c -o life
```

Lance les tests seulement si cette compilation réussit, pour ne pas tester
un ancien exécutable.

- Une fonction **à ajouter** se place avant celles qui l'appellent.
- Une fonction **à remplacer** remplace entièrement son ancienne version.
- Conserve le reste du fichier, sauf indication contraire.
- Retire les affichages temporaires lorsque l'étape suivante le demande.

Dans les résultats, `cat -e` ajoute `$` pour montrer la fin d'une ligne.
`O  $` représente donc une cellule vivante suivie de deux espaces. Le `$`
n'est pas affiché par `life`.

Avec `read`, le programme attend la fin de l'entrée avant d'afficher le
plateau. Les tests avec `echo ... | ./life ...` terminent automatiquement
l'entrée. Au terminal, fais Entrée, puis Ctrl+D sur une ligne vide.

## Étape 1 — Préparer ta structure, tes constantes et main

**But :** récupérer les trois arguments dans `info_board`.

Pour `./life 4 2 0`, `argc` vaut `4` : le nom du programme et trois arguments.
La largeur est dans `argv[1]`, la hauteur dans `argv[2]`, puis le nombre
d'itérations dans `argv[3]`.

**Écris ce premier fichier complet :**

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_board
{
    int height;
    int width;
    int iteration;
} t_board;

enum valid_error
{
    valid = 0,
    error = 1
};

enum pen_down_up
{
    down = 0,
    up = 1
};

enum alive_dead
{
    alive = 1,
    dead = 0
};

int main(int argc, char **argv)
{
    t_board info_board;

    if (argc != 4)
        return (error);
    info_board.width = atoi(argv[1]);
    if (info_board.width <= 0)
        return (error);
    info_board.height = atoi(argv[2]);
    if (info_board.height <= 0)
        return (error);
    info_board.iteration = atoi(argv[3]);
    if (info_board.iteration < 0)
        return (error);
    putchar('O');
    putchar('\n');
    return (valid);
}
```

Les `enum` donnent des noms à des valeurs entières. Ils ne créent ni
plateau ni variable de stylo : tu utiliseras ces constantes ensuite.

Chez toi, **`down` vaut `0`** et **`up` vaut `1`**. C'est correct : il faudra
tester `pen_state == down` pour savoir si on dessine. Un simple
`if (pen_state)` testerait au contraire si le stylo est levé.

`info_board.width` accède à un champ de la structure. Quand tu passeras
`&info_board` à une fonction, celle-ci recevra son adresse et utilisera
`info_board->width` pour accéder au même champ.

**Compile, puis teste :**

```bash
./life 4 2 0 | cat -e
```

```text
O$
```

Les deux `putchar` sont **temporaires**. Ils confirment seulement que les
arguments ont passé les vérifications.

```bash
./life 4 2
echo $?
```

Le programme ne doit rien afficher et `echo $?` doit afficher `1`. Vérifie
le code de retour immédiatement après `./life`, sans `cat -e` : après un
pipeline, `$?` peut désigner le résultat de la dernière commande du pipeline.

**Tu peux avancer si :** les dimensions positives sont acceptées, un
argument manquant est rejeté, et zéro itération reste autorisé.

## Étape 2 — Allouer, afficher et libérer ton `int **board`

**But :** construire le plateau comme dans ton code, ligne par ligne.

Tu utilises les coordonnées suivantes :

```text
                 y = colonne
                 0       1       2       3
x = ligne  0   [0][0]  [0][1]  [0][2]  [0][3]
           1   [1][0]  [1][1]  [1][2]  [1][3]
```

`board[x][y]` désigne donc la case de ligne `x`, colonne `y`. `x` se compare
à `height`, et `y` se compare à `width`. Ces noms sont ton choix : il faut
surtout conserver les mêmes rôles dans toutes les fonctions.

L'allocation se fait en deux niveaux :

```text
board ----> tableau de height pointeurs
              board[0] ----> width entiers
              board[1] ----> width entiers
              ...
```

**Ajoute `ft_free_board`, `ft_display_board`, puis `ft_solve` avant `main` :**

```c
static void ft_free_board(int **board, t_board *info_board)
{
    int i = 0;

    if (board != NULL)
    {
        while (i < info_board->height)
        {
            free(board[i]);
            board[i] = NULL;
            i++;
        }
        free(board);
    }
}

static void ft_display_board(int **board, t_board *info_board)
{
    int i = 0;
    int j = 0;

    while (i < info_board->height)
    {
        j = 0;
        while (j < info_board->width)
        {
            if (board[i][j] == dead)
                putchar(' ');
            else if (board[i][j] == alive)
                putchar('O');
            j++;
        }
        putchar('\n');
        i++;
    }
}

static int ft_solve(t_board *info_board)
{
    int **board;
    int x = 0;

    board = calloc(info_board->height, sizeof(int *));
    if (board == NULL)
        return (error);
    while (x < info_board->height)
    {
        board[x] = calloc(info_board->width, sizeof(int));
        if (board[x] == NULL)
        {
            ft_free_board(board, info_board);
            return (error);
        }
        x++;
    }
    board[0][0] = alive;
    ft_display_board(board, info_board);
    ft_free_board(board, info_board);
    return (valid);
}
```

**Dans `main`, remplace les deux `putchar` et `return (valid)` par :**

```c
    return (ft_solve(&info_board));
```

Ton `main` a maintenant son rôle définitif : vérifier les arguments et
confier le travail à `ft_solve`. Il ne changera plus dans les étapes suivantes.

Le premier `calloc` réserve des **pointeurs de lignes**, donc utilise
`sizeof(int *)`. Chaque `calloc` dans la boucle réserve des **cases**, donc
utilise `sizeof(int)`. Les cases commencent à zéro, qui correspond à `dead`.

Pour libérer le plateau, tu libères chaque ligne, puis le tableau de
pointeurs. Si l'allocation d'une ligne échoue, ton nettoyage fonctionne
aussi : sur l'environnement visé, les pointeurs des lignes non allouées
sont nuls grâce au premier `calloc`, et `free(NULL)` est autorisé.

`board[i] = NULL` n'est pas indispensable juste avant de libérer le tableau
de pointeurs, mais ce n'est pas une erreur. Après `ft_free_board`, le
pointeur du code appelant ne doit plus être utilisé : la fonction ne remet
pas cette variable à `NULL`.

`board[0][0] = alive` est un marquage **temporaire**, pour tester l'affichage.
Dans les boucles, `j = 0` doit se refaire au début de chaque ligne.

**Compile, puis teste :**

```bash
./life 4 2 0 | cat -e
```

```text
O   $
    $
```

```bash
./life 1 1 0 | cat -e
```

```text
O$
```

**Tu peux avancer si :** la largeur, la hauteur et les retours à la ligne
sont corrects, avec une seule cellule vivante en haut à gauche.

## Étape 3 — Construire la lecture de Ft_get_command

**But :** vérifier que `read` récupère toutes les commandes et détecte la
fin de l'entrée. On ne dessine pas encore.

**Ajoute cette version temporaire de `Ft_get_command` avant `ft_solve` :**

```c
static int Ft_get_command(void)
{
    char command;
    ssize_t result;

    while ((result = read(0, &command, 1)) > 0)
        putchar(command);
    if (result == -1)
        return (error);
    return (valid);
}
```

**Dans `ft_solve`, remplace `board[0][0] = alive;` par :**

```c
    if (Ft_get_command() == error)
    {
        ft_free_board(board, info_board);
        return (error);
    }
```

Garde l'affichage et la libération du plateau après ce bloc.

Dans `read(0, &command, 1)` :

- `0` est le descripteur de l'entrée standard ;
- `&command` est l'adresse où stocker le caractère ;
- `1` est le nombre d'octets demandés.

Pour cette lecture, `result` vaut `1` si un caractère a été lu, `0` à la fin
de l'entrée, ou `-1` en cas d'erreur. Le type `ssize_t` correspond au retour
de `read` et peut représenter `-1`.

L'affectation dans la condition garde le résultat pour pouvoir distinguer
une fin normale d'une erreur après la boucle. Ton `ft_solve` libère le
plateau si la lecture échoue.

**Compile, puis teste :**

```bash
echo 'dxss' | ./life 3 3 0 | cat -e
```

```text
dxss$
   $
   $
   $
```

La première ligne est un affichage de contrôle, avec le retour à la ligne
ajouté par `echo`. Le plateau est vide, puisque le marquage temporaire a
été retiré.

**Tu peux avancer si :** les caractères sont lus dans l'ordre, puis le
programme affiche le plateau et termine.

## Étape 4 — Déplacer le stylo avec tes coordonnées

**But :** vérifier les déplacements et les limites avant de dessiner le trajet.

Pour cet essai, on rend vivante **une seule case**, à la position finale du
stylo. Le trajet ne sera dessiné qu'à l'étape 5.

**Ajoute ta fonction `ft_initialisation` avant `Ft_get_command` :**

```c
static int ft_initialisation(t_board *info_board, int **board,
    int pen_state, int x, int y)
{
    if (x >= info_board->height || x < 0)
        return (error);
    if (y >= info_board->width || y < 0)
        return (error);
    if (pen_state == down)
        board[x][y] = alive;
    return (valid);
}
```

Cette fonction ne crée pas le plateau : elle vérifie une position et y
dessine si le stylo est baissé. Les limites sont vérifiées **avant**
d'accéder à `board[x][y]`.

**Remplace `Ft_get_command` par cette version temporaire :**

```c
static int Ft_get_command(t_board *info_board, int **board)
{
    char command;
    ssize_t result;
    int x = 0;
    int y = 0;

    while ((result = read(0, &command, 1)) > 0)
    {
        if (command == 'w')
            x--;
        else if (command == 's')
            x++;
        else if (command == 'a')
            y--;
        else if (command == 'd')
            y++;
        else
            continue;
    }
    if (result == -1)
        return (error);
    ft_initialisation(info_board, board, down, x, y);
    return (valid);
}
```

**Dans `ft_solve`, adapte la condition de l'appel :**

```c
    if (Ft_get_command(info_board, board) == error)
```

Garde le bloc de nettoyage qui suit. La fonction reçoit désormais les
informations du plateau et son adresse.

| Commande | Déplacement | Variable modifiée chez toi |
|---|---|---|
| `w` | Monter d'une ligne. | `x--` |
| `s` | Descendre d'une ligne. | `x++` |
| `a` | Aller à gauche d'une colonne. | `y--` |
| `d` | Aller à droite d'une colonne. | `y++` |

L'appel à `ft_initialisation` est **après** la lecture et reçoit
temporairement `down` : seule la position finale est marquée. La commande
`x` n'est pas encore interprétée.

Le stylo peut sortir du plateau puis revenir. `ft_initialisation` renvoie
`error` pour une position extérieure, mais cela signifie ici « aucune case
à dessiner ». Tu ne dois pas transformer ce retour en arrêt du programme.
Une erreur de `read`, elle, remonte bien jusqu'à `ft_solve`.

**Compile, puis teste un plateau rectangulaire :**

```bash
echo 'ddds' | ./life 4 2 0 | cat -e
```

```text
    $
   O$
```

Trois déplacements à droite et un en bas donnent `x = 1`, `y = 3`.
Ce test repère une confusion entre la hauteur et la largeur.

```bash
echo 'sdwa' | ./life 3 2 0 | cat -e
```

```text
O  $
   $
```

Le stylo a fait bas, droite, haut, gauche : il revient au départ.

```bash
echo 'a' | ./life 3 1 0 | cat -e
```

```text
   $
```

```bash
echo 'ad' | ./life 3 1 0 | cat -e
```

```text
O  $
```

**Tu peux avancer si :** les directions sont correctes, une position
extérieure n'est pas dessinée, et le stylo peut revenir dans le plateau.

## Étape 5 — Ajouter up, down et le dessin du trajet

**But :** obtenir ta version définitive de `Ft_get_command`.

Le stylo commence levé : `pen_state = up`. La commande `x` inverse son état.
Tu appelles maintenant `ft_initialisation` **dans la boucle**, après chaque
commande reconnue, pour dessiner immédiatement si le stylo est baissé.

**Remplace seulement `Ft_get_command` :**

```c
static int Ft_get_command(t_board *info_board, int **board)
{
    char command;
    ssize_t result;
    int x = 0;
    int y = 0;
    int pen_state = up;

    while ((result = read(0, &command, 1)) > 0)
    {
        if (command == 'w')
            x--;
        else if (command == 's')
            x++;
        else if (command == 'a')
            y--;
        else if (command == 'd')
            y++;
        else if (command == 'x')
            pen_state = !pen_state;
        else
            continue;
        ft_initialisation(info_board, board, pen_state, x, y);
    }
    if (result == -1)
        return (error);
    return (valid);
}
```

Avec tes constantes, `!up` vaut `0`, donc `down`, et `!down` vaut `1`, donc
`up`. Le `x` qui baisse le stylo dessine aussi la case où il se trouve.
Lever le stylo conserve les cellules déjà dessinées.

Le `continue` ignore les caractères inconnus, notamment le `\n` ajouté par
`echo`, et passe directement à la lecture suivante.

**Compile, puis teste :**

```bash
echo 'dxss' | ./life 3 3 0 | cat -e
```

```text
 O $
 O $
 O $
```

| Commande | Position `(x, y)` après la commande | Effet |
|---|---|---|
| `d` | `(0, 1)` | Le stylo est levé : rien à dessiner. |
| `x` | `(0, 1)` | Le stylo se baisse : `board[0][1] = alive`. |
| `s` | `(1, 1)` | `board[1][1] = alive`. |
| `s` | `(2, 1)` | `board[2][1] = alive`. |

```bash
echo 'ds' | ./life 3 3 0 | cat -e
```

```text
   $
   $
   $
```

Sans `x`, le stylo reste levé. Le marqueur de position finale de l'étape 4
a disparu : on dessine maintenant selon l'état réel du stylo.

```bash
echo 'xxd' | ./life 3 1 0 | cat -e
```

```text
O  $
```

Le premier `x` dessine la case de départ. Le second relève le stylo avant
le déplacement à droite.

```bash
echo 'axdd' | ./life 3 2 0 | cat -e
```

```text
OO $
   $
```

Le stylo sort à gauche, se baisse à l'extérieur, puis revient en dessinant
les colonnes `0` et `1`.

**Tu peux avancer si :** ces dessins sont corrects avec `0` itération.
La lecture, le déplacement et l'initialisation du plateau sont terminés.

## Étape 6 — Compter les huit voisines dans ft_calcul

**But :** vérifier tes huit conditions avant d'appliquer les règles de vie.

Avec `x` pour la ligne et `y` pour la colonne, les voisines sont :

```text
          colonne y-1     colonne y     colonne y+1
ligne x-1   [x-1][y-1]     [x-1][y]      [x-1][y+1]
ligne x     [x][y-1]       CENTRE        [x][y+1]
ligne x+1   [x+1][y-1]     [x+1][y]      [x+1][y+1]
```

Tu testes chaque voisine explicitement. La case centrale n'apparaît dans
aucun de ces huit tests, donc elle ne se compte jamais elle-même.

**Ajoute cette version temporaire de `ft_calcul` avant `Ft_get_command` :**

```c
static int ft_calcul(t_board *info_board, int **board, int x, int y)
{
    int count_alive = 0;

    if (x + 1 < info_board->height && board[x + 1][y] == alive)
        count_alive++;
    if (x - 1 >= 0 && board[x - 1][y] == alive)
        count_alive++;
    if (y + 1 < info_board->width && board[x][y + 1] == alive)
        count_alive++;
    if (y - 1 >= 0 && board[x][y - 1] == alive)
        count_alive++;
    if (x - 1 >= 0 && y - 1 >= 0 && board[x - 1][y - 1] == alive)
        count_alive++;
    if (x - 1 >= 0 && y + 1 < info_board->width
        && board[x - 1][y + 1] == alive)
        count_alive++;
    if (x + 1 < info_board->height && y - 1 >= 0
        && board[x + 1][y - 1] == alive)
        count_alive++;
    if (x + 1 < info_board->height && y + 1 < info_board->width
        && board[x + 1][y + 1] == alive)
        count_alive++;
    return (count_alive);
}
```

Pour l'instant, `ft_calcul` renvoie **le nombre de voisines**, uniquement
pour le vérifier. À l'étape suivante, elle écrira l'état suivant dans un
plateau et retrouvera ton `return (valid)`.

Les `&&` évaluent de gauche à droite et s'arrêtent dès qu'une condition est
fausse. Au bord gauche, `y - 1 >= 0` est faux : l'accès à `board[x][y - 1]`
n'est pas effectué. Une position extérieure ne contribue donc rien au
compteur, comme une cellule morte.

Les appels ci-dessous donnent toujours à `ft_calcul` une case centrale
valide. Les conditions vérifient ensuite les coordonnées de ses voisines.

**Dans les déclarations de `ft_solve`, ajoute :**

```c
    int y = 0;
```

**Juste après `ft_display_board(board, info_board);`, ajoute ce contrôle :**

```c
    x = 0;
    while (x < info_board->height)
    {
        y = 0;
        while (y < info_board->width)
        {
            putchar('0' + ft_calcul(info_board, board, x, y));
            y++;
        }
        putchar('\n');
        x++;
    }
```

Garde la libération du plateau après ces boucles. On affiche le dessin, puis
une grille de chiffres donnant le nombre de voisines de chaque case.

Le compteur va de `0` à `8`. `putchar('0' + count_alive)` permet d'afficher
un de ces chiffres : cette astuce ne suffit pas pour un nombre à plusieurs
chiffres.

**Compile, puis teste :**

```bash
echo 'dxss' | ./life 3 3 0 | cat -e
```

```text
 O $
 O $
 O $
212$
323$
212$
```

La case centrale a deux voisines vivantes. Les cases mortes à sa gauche
et à sa droite en ont trois : les diagonales comptent aussi.

```bash
echo 'xddssaawwds' | ./life 3 3 0 | cat -e
```

```text
OOO$
OOO$
OOO$
353$
585$
353$
```

Un coin a trois voisines possibles, une case de bord hors coin en a cinq,
et le centre en a huit. Un `9` au centre révélerait un comptage de la
cellule elle-même.

```bash
echo 'x' | ./life 1 1 0 | cat -e
```

```text
O$
0$
```

**Tu peux avancer si :** les comptes sont corrects au centre, sur les bords
et dans les coins. Tu peux maintenant utiliser ce calcul pour transformer
les cellules.

## Étape 7 — Copier le plateau, puis calculer une génération

**But :** appliquer tes règles à toutes les cases en conservant l'ancien
plateau pour les lectures.

La démarche de ta version est :

1. Allouer `copy_board`.
2. Copier chaque case de `board` dans `copy_board`.
3. Lire les voisines dans `copy_board` et modifier les cases de `board`.
4. Libérer `copy_board` une fois toute la génération calculée.

Il faut une copie des **cases**, pas seulement `copy_board = board`.
Cette simple affectation ferait pointer les deux variables vers le même
plateau : une écriture modifierait aussi ce que les calculs suivants lisent.

Les règles du jeu sont :

| État actuel | Voisines vivantes | État suivant |
|---|---|---|
| `dead` | Exactement 3. | `alive` : naissance. |
| `alive` | Moins de 2, ou plus de 3. | `dead` : mort. |
| `alive` | 2 ou 3. | Reste `alive`. |
| `dead` | Un autre nombre que 3. | Reste `dead`. |

**Remplace `ft_calcul` par ta version définitive :**

```c
static int ft_calcul(t_board *info_board, int **board, int x, int y,
    int **final_board)
{
    int count_alive = 0;

    if (x + 1 < info_board->height && board[x + 1][y] == alive)
        count_alive++;
    if (x - 1 >= 0 && board[x - 1][y] == alive)
        count_alive++;
    if (y + 1 < info_board->width && board[x][y + 1] == alive)
        count_alive++;
    if (y - 1 >= 0 && board[x][y - 1] == alive)
        count_alive++;
    if (x - 1 >= 0 && y - 1 >= 0 && board[x - 1][y - 1] == alive)
        count_alive++;
    if (x - 1 >= 0 && y + 1 < info_board->width
        && board[x - 1][y + 1] == alive)
        count_alive++;
    if (x + 1 < info_board->height && y - 1 >= 0
        && board[x + 1][y - 1] == alive)
        count_alive++;
    if (x + 1 < info_board->height && y + 1 < info_board->width
        && board[x + 1][y + 1] == alive)
        count_alive++;
    if (board[x][y] == dead && count_alive == 3)
        final_board[x][y] = alive;
    if (board[x][y] == alive && (count_alive < 2 || count_alive > 3))
        final_board[x][y] = dead;
    return (valid);
}
```

**Pourquoi tes deux `if` suffisent :** avant de traiter une case, sa valeur
dans le plateau de destination est encore celle de la génération actuelle.
Tu ne modifies donc que les cases qui naissent ou meurent. Une cellule qui
survit est déjà vivante ; une cellule qui reste morte est déjà morte.

Ce fonctionnement repose sur ton appel :

```c
ft_calcul(info_board, copy_board, x, y, board);
```

| Dans `ft_iterations` | Nom du paramètre dans `ft_calcul` | Rôle |
|---|---|---|
| `copy_board` | `board` | Lire l'ancienne génération, sans la modifier. |
| `board` | `final_board` | Écrire les changements de la nouvelle génération. |

Le paramètre nommé `board` dans `ft_calcul` désigne donc **la copie** passée
par l'appelant. Les noms des paramètres n'imposent pas les noms des variables
qu'on leur passe.

Les deux `if` lisent la même ancienne cellule dans la copie : une naissance
ne peut pas déclencher ensuite le test de mort en changeant ce qu'il lit.

Si tu utilisais un plateau de destination neuf rempli de zéros, les deux
`if` ne suffiraient plus : les cellules qui doivent survivre resteraient
à zéro. **Ils sont corrects avec l'organisation de ton code actuel.**

**Ajoute cette version de `ft_iterations` après `ft_calcul`, avant
`Ft_get_command`. Elle calcule temporairement une seule génération :**

```c
static int ft_iterations(t_board *info_board, int **board)
{
    int i = 0;
    int j = 0;
    int x = 0;
    int y = 0;
    int **copy_board;

    copy_board = calloc(info_board->height, sizeof(int *));
    if (copy_board == NULL)
        return (error);
    while (i < info_board->height)
    {
        copy_board[i] = calloc(info_board->width, sizeof(int));
        if (copy_board[i] == NULL)
        {
            ft_free_board(copy_board, info_board);
            return (error);
        }
        i++;
    }
    i = 0;
    while (i < info_board->height)
    {
        j = 0;
        while (j < info_board->width)
        {
            copy_board[i][j] = board[i][j];
            j++;
        }
        i++;
    }
    while (x < info_board->height)
    {
        y = 0;
        while (y < info_board->width)
        {
            ft_calcul(info_board, copy_board, x, y, board);
            y++;
        }
        x++;
    }
    ft_free_board(copy_board, info_board);
    return (valid);
}
```

La copie va bien dans le sens `copy_board[i][j] = board[i][j]` et elle est
**entièrement terminée avant** le premier appel à `ft_calcul`. Pendant le
calcul, tu parcours aussi les cases mortes, puisqu'elles peuvent naître.

Les variables `i` et `j` servent à la copie, `x` et `y` au calcul. Elles
gardent les mêmes rôles : ligne pour `i` et `x`, colonne pour `j` et `y`.

**Remplace `ft_solve` par sa version définitive :**

```c
static int ft_solve(t_board *info_board)
{
    int **board;
    int x = 0;

    board = calloc(info_board->height, sizeof(int *));
    if (board == NULL)
        return (error);
    while (x < info_board->height)
    {
        board[x] = calloc(info_board->width, sizeof(int));
        if (board[x] == NULL)
        {
            ft_free_board(board, info_board);
            return (error);
        }
        x++;
    }
    if (Ft_get_command(info_board, board) == error)
    {
        ft_free_board(board, info_board);
        return (error);
    }
    if (ft_iterations(info_board, board) == error)
    {
        ft_free_board(board, info_board);
        return (error);
    }
    ft_display_board(board, info_board);
    ft_free_board(board, info_board);
    return (valid);
}
```

La variable `y` et les boucles d'affichage des voisines de l'étape 6 ont
disparu. Seul le plateau après calcul est affiché.

Le nettoyage se partage ainsi : `ft_iterations` libère sa copie, même si
l'allocation d'une ligne échoue ; `ft_solve` libère son plateau initial
quand `ft_iterations` renvoie une erreur.

À cette étape, `ft_iterations` force **une génération**. Utilise `1` comme
troisième argument dans les tests. La répétition et le cas `0` sont ajoutés
à l'étape suivante.

**Compile, puis teste :**

```bash
echo 'dxss' | ./life 3 3 1 | cat -e
```

```text
   $
OOO$
   $
```

Les cellules du haut et du bas meurent avec une seule voisine. Celle du
centre survit avec deux voisines. Les deux cases mortes à sa gauche et à
sa droite naissent avec trois voisines.

```bash
echo 'x' | ./life 1 1 1 | cat -e
```

```text
 $
```

La cellule isolée meurt.

```bash
echo 'dxsa' | ./life 2 2 1 | cat -e
```

```text
OO$
OO$
```

Au départ, seule la case en haut à gauche est morte. Elle naît grâce à ses
trois voisines ; les trois cellules déjà vivantes survivent avec deux
voisines chacune.

**Tu peux avancer si :** une génération est correcte pour la naissance,
la survie et la mort, en lisant exclusivement l'ancienne génération.

## Étape 8 — Répéter avec ta boucle iteration

**But :** refaire exactement le même travail pour chaque génération demandée.

**Remplace seulement `ft_iterations` par ta version définitive :**

```c
static int ft_iterations(t_board *info_board, int **board)
{
    int i = 0;
    int x = 0;
    int y = 0;
    int **copy_board;
    int j = 0;
    int iteration = 0;

    while (iteration < info_board->iteration)
    {
        i = 0;
        copy_board = calloc(info_board->height, sizeof(int *));
        if (copy_board == NULL)
            return (error);
        while (i < info_board->height)
        {
            copy_board[i] = calloc(info_board->width, sizeof(int));
            if (copy_board[i] == NULL)
            {
                ft_free_board(copy_board, info_board);
                return (error);
            }
            i++;
        }
        i = 0;
        while (i < info_board->height)
        {
            j = 0;
            while (j < info_board->width)
            {
                copy_board[i][j] = board[i][j];
                j++;
            }
            i++;
        }
        x = 0;
        while (x < info_board->height)
        {
            y = 0;
            while (y < info_board->width)
            {
                ft_calcul(info_board, copy_board, x, y, board);
                y++;
            }
            x++;
        }
        ft_free_board(copy_board, info_board);
        iteration++;
    }
    return (valid);
}
```

`iteration` est le nombre de générations déjà calculées, tandis que
`info_board->iteration` est le nombre demandé. Avec `0`, la boucle ne
démarre pas : aucune copie n'est allouée et le dessin initial est affiché.

Au début de chaque génération, `board` contient le résultat de la précédente.
Tu le copies à nouveau, puis tu calcules à partir de cette nouvelle copie.
Il n'y a pas de copie du résultat à faire à la fin : les changements sont
déjà écrits dans `board`.

Tes remises à zéro ont chacune un rôle :

- `i = 0` avant d'allouer les lignes de la nouvelle copie ;
- `i = 0` une seconde fois avant de recopier leurs cases ;
- `j = 0` au début de chaque ligne pendant la copie ;
- `x = 0` avant de parcourir les cases à calculer ;
- `y = 0` au début de chaque ligne pendant le calcul.

**Compile, puis vérifie zéro, une et deux générations :**

```bash
echo 'dxss' | ./life 3 3 0 | cat -e
```

```text
 O $
 O $
 O $
```

```bash
echo 'dxss' | ./life 3 3 1 | cat -e
```

```text
   $
OOO$
   $
```

```bash
echo 'dxss' | ./life 3 3 2 | cat -e
```

```text
 O $
 O $
 O $
```

Le retour à la colonne initiale vérifie que la deuxième génération utilise
bien le résultat de la première.

```bash
echo '' | ./life 4 2 3 | cat -e
```

```text
    $
    $
```

Un plateau vide rectangulaire reste vide, avec la bonne largeur et la bonne
hauteur.

```bash
echo 'x' | ./life 1 1 3 | cat -e
```

```text
 $
```

La cellule isolée meurt à la première génération et reste morte ensuite.

```bash
echo 'xdsaw' | ./life 2 2 5 | cat -e
```

```text
OO$
OO$
```

Les quatre cellules du bloc ont chacune trois voisines : elles restent
vivantes à chaque génération.

```bash
echo 'sdxddssaaww' | ./life 5 5 0 | cat -e
```

```text
     $
 OOO $
 O O $
 OOO $
     $
```

Ce dernier test reprend le premier dessin du sujet, avec les espaces
explicitement conservés.

**Tu as terminé si :** ces tests passent et la sortie contient uniquement
le plateau final, avec `height` lignes de `width` cases.

## Ce qui reste dans ton fichier final

En plaçant chaque fonction avant celles qui l'appellent, tu retrouves
l'organisation de ton fichier `Train/life.c` :

| Élément | Rôle |
|---|---|
| Les trois `#include` | Déclarer les fonctions de bibliothèque utilisées. |
| `t_board` et les trois `enum` | Regrouper les paramètres et nommer les états. |
| `ft_free_board` | Libérer les lignes, puis le tableau de pointeurs. |
| `ft_display_board` | Afficher les cases, puis un retour à la ligne par ligne. |
| `ft_initialisation` | Vérifier les limites et dessiner si le stylo est baissé. |
| `ft_calcul` | Compter huit voisines et écrire les changements d'une case. |
| `ft_iterations` | Allouer une copie, recopier, calculer, libérer et recommencer. |
| `Ft_get_command` | Lire, déplacer, basculer le stylo et appeler le dessin. |
| `ft_solve` | Allouer, dessiner, simuler, afficher et nettoyer. |
| `main` | Vérifier les arguments et appeler `ft_solve`. |

Il ne reste aucun affichage des commandes ou des nombres de voisines, aucun
marquage forcé de la position finale, ni génération imposée lorsque le
nombre demandé vaut zéro.

Ton programme appelle seulement `atoi`, `read`, `putchar`, `calloc` et
`free`, qui figurent dans les fonctions autorisées par le sujet. Les
fonctions `ft_...` et `Ft_get_command` sont tes propres fonctions.

`static` devant une fonction limite sa visibilité à ce fichier C. Il ne
conserve pas les valeurs de ses variables locales entre deux appels :
`count_alive = 0` est refait à chaque appel de `ft_calcul`.

## Relecture de ta version actuelle

**Aucune erreur de logique trouvée dans les cas vérifiés.** La compilation
avec `-Wall -Wextra -Werror -std=c99` passe sans avertissement.

La vérification a couvert 2 421 cas : les 512 configurations possibles d'un
plateau de 3 × 3, chacune avec 0, 1, 2 et 3 générations, 350 suites de
commandes aléatoires sur différentes dimensions, ainsi que des exemples
avec résultats attendus et des retours d'erreur.

Le nettoyage a aussi été vérifié en forçant successivement les 20
allocations d'un cas de test à échouer. Valgrind n'a signalé ni fuite ni
accès mémoire invalide sur le scénario normal contrôlé et sur quatre
scénarios d'échec d'allocation.

Trois choix de ton code sont à comprendre et à conserver ensemble :

- **`down = 0` est correct**, puisque tu utilises `pen_state == down`.
- **Le retour de `ft_initialisation` peut être ignoré ici**, car une
  position hors du plateau doit seulement être ignorée pour le dessin.
- **Tes deux `if` dans `ft_calcul` sont corrects**, car la destination
  contient déjà l'état précédent de la case, et la lecture utilise la copie.

Quelques simplifications possibles, sans correction nécessaire :

- `ft_calcul` pourrait renvoyer `void` : son `return (valid)` n'est jamais
  utilisé et cette fonction ne signale actuellement aucune erreur.
- `Ft_get_command` pourrait s'appeler `ft_get_command` pour harmoniser les
  noms, à condition de changer aussi son appel.
- `copy_board` pourrait être alloué une seule fois et réutilisé entre les
  générations. Ta version le recrée à chaque tour : elle est correcte,
  mais effectue davantage d'allocations et de libérations.

Le guide conserve tes choix pour que tu puisses reconstruire ta solution.

## Retrouver l'étape responsable d'un problème

| Problème observé | Étape à revoir |
|---|---|
| Dimensions ou arguments mal récupérés. | 1 : `main` et les champs de `t_board`. |
| Largeur, hauteur ou fins de ligne incorrectes. | 2 : allocation et affichage. |
| Programme qui attend encore des commandes. | 3 : `read` et la fin de l'entrée. |
| Déplacements inversés ou accès hors du plateau. | 4 : `x` est la ligne, `y` la colonne, et les limites précèdent les accès. |
| Dessin faux avec zéro itération. | 5 : `up`, `down` et l'appel à `ft_initialisation`. |
| Nombre de voisines incorrect. | 6 : les huit positions et leurs limites. |
| Naissance, survie ou mort incorrecte. | 7 : les deux règles, la copie complète et le sens des paramètres. |
| Une génération fonctionne, plusieurs échouent. | 8 : refaire la copie et remettre les indices à zéro à chaque tour. |
| Fuite lors d'une erreur d'allocation. | 2 et 7 : libérer les lignes allouées, puis le tableau de pointeurs. |

La phrase à savoir expliquer pour ta méthode est :

> Je dessine dans `board`. À chaque génération, je copie son état dans
> `copy_board`, je lis cette copie pour modifier `board`, puis je libère
> la copie. Après toutes les générations, j'affiche et je libère `board`.
