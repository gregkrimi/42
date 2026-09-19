# BSQ — construire ta méthode de `bsq2.c`, étape par étape

Ce guide suit [ton `bsq2.c`](./Train/bsq2.c) et le
[sujet local](./subject%281%29.txt). On garde ta structure `t_map`, tes noms
de fonctions et ta recherche : **essayer une taille sur la carte, puis
repartir en haut à gauche avec la taille suivante**.

Le parcours sera : lire → valider → garder les lignes → tester un carré
→ chercher un carré de taille donnée → chercher le plus grand → remplir.
Chaque étape fournit le code à écrire, des tests et leurs résultats attendus.

La [fiche de révision](./Train/Fiche_revision_BSQ.md) détaille les pointeurs
et le fonctionnement de ton fichier si tu veux approfondir un passage.

## Préparer ton entraînement

Depuis le dossier `BSQ`, prépare un dossier pour ce nouvel essai :

```bash
mkdir -p Train/Etapes
cd Train/Etapes
```

Crée ton nouveau `bsq.c` dans ce dossier. Toutes les commandes suivantes se
lancent depuis `BSQ/Train/Etapes`.

Prépare une petite carte que l'on réutilisera :

```bash
printf '4 . o x\n.o..\n....\n....\n....\n' > carte.txt
```

Elle contient :

```text
4 . o x
.o..
....
....
....
```

L'en-tête annonce quatre lignes, `.` pour vide, `o` pour obstacle et `x`
pour remplir. La largeur sera déduite de la première ligne de cases.

Dans ce guide, comme dans ton code, on lit **un espace à chaque position de
séparateur de l'en-tête**. On ne saute pas un nombre quelconque d'espaces.
Un symbole peut lui-même être un espace : `1   o x` contient alors le
séparateur, le symbole vide espace, puis le séparateur suivant. Le sujet
indique des champs séparés par des espaces ; c'est la convention précise
de lecture utilisée dans `bsq2.c` que l'on reproduit ici.

Les commandes `printf` des tests sont celles du terminal. Dans le programme C,
on utilise seulement les fonctions autorisées, notamment `getline`, `fputs`
et `fprintf` ; `printf` et `atoi` ne font pas partie de cette liste.

## Comment utiliser les étapes

- **Ajouter une fonction** : la placer avant celle qui l'appelle.
- **Remplacer une fonction** : retirer toute l'ancienne version et mettre la
  nouvelle à sa place. On ne garde pas deux fonctions portant le même nom.
- Conserver le reste du fichier, sauf indication explicite de retrait.
- Les affichages **temporaires** servent à vérifier un petit calcul. Leur
  retrait est indiqué au moment où ils ne sont plus utiles.
- Compiler après chaque étape. Si la compilation échoue, corriger avant de
  lancer les tests : un ancien exécutable peut encore être présent.

La commande de compilation est :

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

Dans les sorties montrées avec `cat -e`, `$` indique une fin de ligne.
Une ligne contenant seulement `$` est une ligne vide.
`2>&1` réunit temporairement `stderr` et `stdout` pour voir les erreurs dans
un test. Le programme écrit toujours `map error\n` sur `stderr`.

Deux conventions de ton code sont à garder en tête :

- `valid` vaut **0**, `error` vaut **1**. Écris donc
  `ft_square(...) == valid` pour tester une réussite.
- **`x` est la ligne et `y` la colonne**, comme dans ton `bsq2.c`.
  L'accès à une case s'écrit `map->lines[x][y]`.

## Étape 1 — Choisir l'entrée standard ou ouvrir un fichier

**But :** vérifier l'accès à la source avant de lire une carte.

Le `main` choisit la source. `ft_solve` recevra un `FILE *` et travaillera
de la même manière avec `stdin` ou avec un fichier ouvert.

Pour commencer, on accepte zéro ou un fichier. L'étape 11 ajoutera le
traitement de plusieurs fichiers.

**Écris ce premier fichier complet :**

```c
#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <limits.h>

enum valid_error
{
    valid = 0,
    error = 1
};

static int ft_solve(FILE *stream)
{
    (void)stream;
    fputs("source ouverte\n", stdout);
    return (valid);
}

int main(int argc, char **argv)
{
    FILE *stream;
    int result;

    if (argc > 2)
        return (error);
    if (argc == 1)
        return (ft_solve(stdin));
    stream = fopen(argv[1], "r");
    if (stream == NULL)
    {
        fputs("map error\n", stderr);
        return (error);
    }
    result = ft_solve(stream);
    fclose(stream);
    return (result);
}
```

`(void)stream` évite l'avertissement de paramètre inutilisé pendant que cette
fonction est un simple contrôle. Il disparaîtra à l'étape suivante.

La première ligne `#define` permet d'obtenir la déclaration de `getline`
avec la compilation C99 stricte sur cet environnement. Elle doit rester
avant les `#include`.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq | cat -e
```

```text
source ouverte$
```

À cette étape, le programme ne lit encore rien : il termine immédiatement.

```bash
./bsq carte.txt | cat -e
```

```text
source ouverte$
```

Avec un nom qui n'existe pas dans ton dossier :

```bash
./bsq absente.txt 2>&1 | cat -e
```

```text
map error$
```

**Tu peux avancer si :** `stdin` et un fichier existant arrivent à `ft_solve`,
et un échec de `fopen` est signalé sans plantage.

## Étape 2 — Lire et réafficher une seule ligne

**But :** comprendre `getline` avant d'analyser les caractères de l'en-tête.

**Remplace uniquement `ft_solve` :**

```c
static int ft_solve(FILE *stream)
{
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;

    length = getline(&line, &capacity, stream);
    if (length == -1)
    {
        free(line);
        fputs("map error\n", stderr);
        return (error);
    }
    fputs(line, stdout);
    free(line);
    return (valid);
}
```

`getline` peut allouer ou agrandir `line`, d'où `&line`. Il met la capacité
du buffer dans `capacity`. Sa valeur de retour, `length`, est le nombre de
caractères lus, avec le `\n` s'il était présent, sans compter le `\0` final.

`capacity` décrit la mémoire réservée ; elle ne donne pas la longueur du texte.
Le buffer doit être libéré, même après un appel qui renvoie `-1`.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
4 . o x$
```

Seule la première ligne est lue. Vérifie aussi `stdin` :

```bash
printf 'bonjour\n' | ./bsq | cat -e
```

```text
bonjour$
```

Ce texte n'est pas une carte valide : son acceptation à cette étape est
normale, car on teste uniquement la lecture.

```bash
printf '' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

**Tu peux avancer si :** tu lis une ligne depuis les deux sources et
rejettes une entrée complètement vide.

## Étape 3 — Ranger la carte et lire le nombre de lignes

**But :** construire `t_map` et vérifier seulement le premier champ de l'en-tête.

**Ajoute cette structure après les `#include`, avant les fonctions :**

```c
typedef struct s_map
{
    int line_count;
    int width;
    char empty;
    char obstacle;
    char full;
    char **lines;
} t_map;
```

**Ajoute ces trois fonctions avant `ft_solve`, dans cet ordre :**

```c
static void ft_init_map(t_map *map)
{
    map->line_count = 0;
    map->width = 0;
    map->empty = 0;
    map->obstacle = 0;
    map->full = 0;
    map->lines = NULL;
}

static void ft_free_map(t_map *map)
{
    int i = 0;

    if (map->lines != NULL)
    {
        while (i < map->line_count)
        {
            free(map->lines[i]);
            map->lines[i] = NULL;
            i++;
        }
        free(map->lines);
    }
    ft_init_map(map);
}

static int ft_is_a_number(char *line, int *i, t_map *map)
{
    int result = 0;
    int value;

    *i = 0;
    if (line[*i] < '0' || line[*i] > '9')
        return (error);
    while (line[*i] >= '0' && line[*i] <= '9')
    {
        value = line[*i] - '0';
        if (result > (INT_MAX - value) / 10)
            return (error);
        result = result * 10 + value;
        (*i)++;
    }
    if (result == 0 || line[*i] != ' ')
        return (error);
    map->line_count = result;
    (*i)++;
    return (valid);
}
```

`ft_init_map` prépare une structure connue. `ft_free_map` pourra nettoyer
les lignes quand elles seront allouées. Pour l'instant, `lines` reste à
`NULL`, donc cette fonction réinitialise simplement la structure.

Le calcul `result * 10 + value` reconstruit le nombre chiffre par chiffre.
Le test avec `INT_MAX` refuse un nombre trop grand **avant** de le calculer.

`i` est un pointeur vers l'indice du lecteur. `(*i)++` modifie cet indice
chez l'appelant. À la fin, il désigne le symbole vide, juste après le premier
espace. C'est cet indice que la fonction suivante utilisera.

**Remplace `ft_solve` :**

```c
static int ft_solve(FILE *stream)
{
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    t_map map;
    int i = 0;

    ft_init_map(&map);
    length = getline(&line, &capacity, stream);
    if (length == -1)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    if (ft_is_a_number(line, &i, &map) == error)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    fprintf(stdout, "lignes=%d\n", map.line_count);
    free(line);
    ft_free_map(&map);
    return (valid);
}
```

Dans `ft_solve`, `map` est une structure : on utilise `map.line_count`.
Dans les fonctions qui reçoivent son adresse, on utilise `map->line_count`.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
lignes=4$
```

```bash
printf '12 . o x\n' | ./bsq | cat -e
```

```text
lignes=12$
```

Les douze lignes ne sont pas encore lues : on vérifie seulement le nombre.

```bash
printf '0 . o x\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

```bash
printf '999999999999999999999999999 . o x\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

**Tu peux avancer si :** les nombres sont lus correctement, zéro et un
nombre non représentable dans un `int` sont rejetés.

## Étape 4 — Lire et valider les trois symboles

**But :** finir l'en-tête avant de lire le contenu de la carte.

On vérifie les symboles affichables, les séparateurs, les différences entre
les trois symboles et le retour à la ligne final.

**Ajoute `ft_is_printable` avant `ft_solve` :**

```c
static int ft_is_printable(char *line, int *i, t_map *map)
{
    if (line[*i] < ' ' || line[*i] > '~')
        return (error);
    map->empty = line[*i];
    (*i)++;
    if (line[*i] != ' ')
        return (error);
    (*i)++;
    if (line[*i] < ' ' || line[*i] > '~' || line[*i] == map->empty)
        return (error);
    map->obstacle = line[*i];
    (*i)++;
    if (line[*i] != ' ')
        return (error);
    (*i)++;
    if (line[*i] < ' ' || line[*i] > '~'
        || line[*i] == map->empty || line[*i] == map->obstacle)
        return (error);
    map->full = line[*i];
    (*i)++;
    if (line[*i] != '\n')
        return (error);
    return (valid);
}
```

`' '` à `'~'` couvre les caractères ASCII affichables, y compris les chiffres
et l'espace. Les symboles sont lus comme des caractères.

**Remplace `ft_solve` :**

```c
static int ft_solve(FILE *stream)
{
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    t_map map;
    int i = 0;

    ft_init_map(&map);
    length = getline(&line, &capacity, stream);
    if (length == -1)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    if (ft_is_a_number(line, &i, &map) == error
        || ft_is_printable(line, &i, &map) == error
        || i != length - 1)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    fprintf(stdout, "lignes=%d vide=[%c] obstacle=[%c] plein=[%c]\n",
        map.line_count, map.empty, map.obstacle, map.full);
    free(line);
    ft_free_map(&map);
    return (valid);
}
```

Les `||` s'évaluent de gauche à droite et s'arrêtent au premier résultat vrai.
Si le nombre est invalide, on ne lance donc pas le lecteur des symboles.
Le dernier contrôle vérifie qu'on a atteint la fin de l'en-tête lu.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
lignes=4 vide=[.] obstacle=[o] plein=[x]$
```

Vérifie des symboles numériques :

```bash
printf '2 0 1 2\n' | ./bsq | cat -e
```

```text
lignes=2 vide=[0] obstacle=[1] plein=[2]$
```

Vérifie le symbole vide espace :

```bash
printf '1   o x\n' | ./bsq | cat -e
```

```text
lignes=1 vide=[ ] obstacle=[o] plein=[x]$
```

Deux symboles identiques doivent être refusés :

```bash
printf '2 . . x\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

Un symbole manquant doit être refusé :

```bash
printf '2 . o\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

**Tu peux avancer si :** les trois symboles sont correctement enregistrés
et les en-têtes incomplets ou avec doublons sont rejetés.

## Étape 5 — Lire et vérifier une seule ligne de cases

**But :** vérifier une ligne avant de répéter la lecture sur toute la carte.

Une ligne de cases contient uniquement `empty` et `obstacle`, puis `\n`.
Le symbole `full` servira lors du remplissage du résultat.

**Ajoute `ft_is_right_char` avant `ft_solve` :**

```c
static int ft_is_right_char(char *line, t_map *map, size_t length)
{
    size_t i = 0;

    if (line == NULL)
        return (error);
    while (i < length)
    {
        if (!(line[i] == map->empty || line[i] == map->obstacle
                || line[i] == '\n'))
            return (error);
        i++;
    }
    return (valid);
}
```

Comme dans ton code, cette fonction examine aussi le `\n`, donc l'autorise.
Avec `getline`, ce caractère termine la ligne lue. La présence du `\n` final
sera vérifiée séparément par `ft_solve`.

**Remplace `ft_solve` :**

```c
static int ft_solve(FILE *stream)
{
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    t_map map;
    int i = 0;

    ft_init_map(&map);
    length = getline(&line, &capacity, stream);
    if (length == -1)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    if (ft_is_a_number(line, &i, &map) == error
        || ft_is_printable(line, &i, &map) == error
        || i != length - 1)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    free(line);
    line = NULL;
    capacity = 0;
    length = getline(&line, &capacity, stream);
    if (length <= 1 || length - 1 > INT_MAX
        || line[length - 1] != '\n'
        || ft_is_right_char(line, &map, length) == error)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    map.width = length - 1;
    fprintf(stdout, "largeur=%d\n", map.width);
    fputs(line, stdout);
    free(line);
    ft_free_map(&map);
    return (valid);
}
```

Après la lecture de l'en-tête, on libère son buffer et remet `line` à `NULL`,
`capacity` à zéro. Le prochain `getline` pourra créer un nouveau buffer.

Pour une ligne `..o.\n`, `length` vaut **5** et la largeur vaut **4**.
`length <= 1` refuse une lecture impossible ou une ligne sans aucune case.
Le contrôle contre `INT_MAX` vérifie que la largeur peut être rangée dans
le champ `int width` avant la conversion.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
largeur=4$
.o..$
```

Seule la première ligne de cases est traitée pour le moment.

```bash
printf '1 . o x\n.\n' | ./bsq | cat -e
```

```text
largeur=1$
.$
```

Vérifie un caractère interdit :

```bash
printf '1 . o x\n.?\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

Vérifie une ligne vide :

```bash
printf '1 . o x\n\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

Vérifie l'absence du dernier retour à la ligne :

```bash
printf '1 . o x\n..' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

**Tu peux avancer si :** une ligne valide donne la bonne largeur et les
lignes mal formées sont rejetées. Tu peux maintenant répéter ce contrôle.

## Étape 6 — Stocker et valider toutes les lignes

**But :** obtenir une carte complète et valide avant de chercher un carré.

On alloue un tableau de `char *`. Chaque `getline` alloue une ligne de texte,
et on conserve son adresse dans `map.lines[i]`, exactement comme dans `bsq2.c`.

**Ajoute `ft_display` avant `ft_solve` :**

```c
static void ft_display(t_map *map)
{
    int i = 0;

    while (i < map->line_count)
    {
        fputs(map->lines[i], stdout);
        i++;
    }
}
```

**Remplace `ft_solve` :**

```c
static int ft_solve(FILE *stream)
{
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    t_map map;
    int i = 0;

    ft_init_map(&map);
    length = getline(&line, &capacity, stream);
    if (length == -1)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    if (ft_is_a_number(line, &i, &map) == error
        || ft_is_printable(line, &i, &map) == error
        || i != length - 1)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    free(line);
    line = NULL;
    capacity = 0;
    map.lines = calloc(map.line_count, sizeof(char *));
    if (map.lines == NULL)
    {
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    i = 0;
    while (i < map.line_count)
    {
        length = getline(&line, &capacity, stream);
        if (length <= 1 || length - 1 > INT_MAX
            || line[length - 1] != '\n'
            || ft_is_right_char(line, &map, length) == error)
        {
            free(line);
            ft_free_map(&map);
            fputs("map error\n", stderr);
            return (error);
        }
        if (i == 0)
            map.width = length - 1;
        if (length - 1 != map.width)
        {
            free(line);
            ft_free_map(&map);
            fputs("map error\n", stderr);
            return (error);
        }
        map.lines[i] = line;
        line = NULL;
        capacity = 0;
        i++;
    }
    length = getline(&line, &capacity, stream);
    if (length != -1)
    {
        free(line);
        ft_free_map(&map);
        fputs("map error\n", stderr);
        return (error);
    }
    free(line);
    line = NULL;

    /* Traitement de la carte valide. */
    ft_display(&map);
    ft_free_map(&map);
    return (valid);
}
```

`i` repart à zéro après son utilisation pour l'en-tête. Il compte maintenant
les lignes de cases. La première donne la largeur ; les suivantes doivent
avoir exactement cette même largeur.

Les trois instructions qui conservent une ligne sont essentielles :
`map.lines[i] = line`, puis `line = NULL`, puis `capacity = 0`.
Mettre la variable `line` à `NULL` ne libère pas la mémoire ; son adresse
est conservée dans `map.lines[i]`. Le prochain `getline` utilisera un autre
buffer. `ft_free_map` libérera les lignes stockées à la fin.

`calloc` initialise les pointeurs du tableau à `NULL` sur cet environnement.
Si une erreur arrive au milieu, `ft_free_map` peut parcourir tous les
emplacements : `free(NULL)` est autorisé pour ceux qui ne sont pas remplis.

Le dernier `getline` sert à détecter une ligne supplémentaire. Il faut
aussi libérer le buffer de cet appel. L'affichage de la largeur de l'étape 5
a disparu : on affiche maintenant toutes les lignes de cases.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
.o..$
....$
....$
....$
```

L'en-tête n'est plus affiché. La carte n'est pas encore transformée.

Vérifie des largeurs différentes :

```bash
printf '2 . o x\n..\n...\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

Vérifie une ligne manquante :

```bash
printf '2 . o x\n..\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

Vérifie une ligne en trop :

```bash
printf '1 . o x\n..\n..\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

Vérifie que le symbole de remplissage n'est pas accepté comme case d'entrée :

```bash
printf '1 . o x\nx\n' | ./bsq 2>&1 | cat -e
```

```text
map error$
```

**Tu peux avancer si :** la carte entière est conservée, affichée correctement
et les lignes manquantes, supplémentaires ou invalides sont rejetées.

À partir de maintenant, la lecture reste celle de cette étape. Nous allons
modifier seulement le traitement situé à la fin de `ft_solve`.

## Étape 7 — Vérifier un seul carré, à une position donnée

**But :** écrire ton `ft_square` et le vérifier avant toute recherche.

Un candidat est décrit par son coin supérieur gauche `(startx, starty)` et
sa taille. On vérifie d'abord qu'il tient dans la carte, puis on parcourt
toutes ses cases. La première case qui n'est pas vide fait échouer ce candidat.

**Ajoute `ft_square` avant `ft_solve` :**

```c
static int ft_square(t_map *map, int startx, int starty, int size)
{
    int i = 0;
    int j = 0;

    if (startx + size > map->line_count || starty + size > map->width)
        return (error);
    while (i < size)
    {
        j = 0;
        while (j < size)
        {
            if (map->lines[startx + i][starty + j] != map->empty)
                return (error);
            j++;
        }
        i++;
    }
    return (valid);
}
```

Les appels du guide donnent des positions positives ou nulles et des tailles
strictement positives. `i` et `j` sont des décalages dans le carré :
`startx + i` donne la ligne, `starty + j` la colonne.

Il faut remettre `j` à zéro à chaque ligne. La condition de dépassement
utilise **`>`**, car un carré peut toucher exactement le bord. Par exemple,
un carré de taille 2 commencé à la ligne 0 utilise les lignes 0 et 1.
Il tient bien dans une carte de deux lignes : `0 + 2 == 2`.

**Dans `ft_solve`, remplace le bloc qui commence par le commentaire
`/* Traitement de la carte valide. */`, jusqu'au `return (valid);` final,
par ce bloc. Garde l'accolade qui ferme `ft_solve` :**

```c
    /* Traitement de la carte valide. */
    ft_display(&map);
    if (ft_square(&map, 0, 0, 2) == valid)
        fputs("carre valide\n", stdout);
    else
        fputs("carre invalide\n", stdout);
    ft_free_map(&map);
    return (valid);
```

On teste seulement **un carré de taille 2 en haut à gauche**. La carte est
affichée avant le résultat du contrôle, mais aucune case n'est modifiée.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
printf '2 . o x\n..\n..\n' | ./bsq | cat -e
```

```text
..$
..$
carre valide$
```

Un obstacle dans ce carré doit faire échouer le candidat :

```bash
printf '2 . o x\n.o\n..\n' | ./bsq | cat -e
```

```text
.o$
..$
carre invalide$
```

Une carte trop petite doit aussi faire échouer ce candidat :

```bash
printf '1 . o x\n.\n' | ./bsq | cat -e
```

```text
.$
carre invalide$
```

Ces cartes restent **valides**. L'échec d'un carré ne produit pas `map error`.
Il indique simplement qu'il faut essayer une autre position ou une autre taille.

**Tu peux avancer si :** le carré vide réussit, l'obstacle et le dépassement
échouent. Tu as validé le petit calcul de base.

## Étape 8 — Chercher le premier carré de taille 2 sur toute la carte

**But :** réutiliser `ft_square` pour essayer tous les départs, avec une
taille qui reste fixe.

On parcourt les lignes du haut vers le bas, puis les colonnes de gauche à
droite. Le premier candidat réussi est donc le plus haut, puis le plus à gauche.

**Ajoute cette fonction temporaire après `ft_square`, avant `ft_solve` :**

```c
static int ft_find_square(t_map *map, int size, int *lastx, int *lasty)
{
    int currentx = 0;
    int currenty = 0;

    while (currentx < map->line_count)
    {
        currenty = 0;
        while (currenty < map->width)
        {
            if (ft_square(map, currentx, currenty, size) == valid)
            {
                *lastx = currentx;
                *lasty = currenty;
                return (valid);
            }
            currenty++;
        }
        currentx++;
    }
    return (error);
}
```

`lastx` et `lasty` sont des pointeurs pour écrire les coordonnées chez
l'appelant. `size` est ici une simple copie de la taille à tester.

**Remplace à nouveau le bloc de traitement final de `ft_solve` :**

```c
    /* Traitement de la carte valide. */
    int lastx = -1;
    int lasty = -1;

    ft_display(&map);
    if (ft_find_square(&map, 2, &lastx, &lasty) == valid)
        fprintf(stdout, "taille=2 ligne=%d colonne=%d\n", lastx, lasty);
    else
        fputs("aucun carre de taille 2\n", stdout);
    ft_free_map(&map);
    return (valid);
```

Ces variables appartiennent à `ft_solve`. Le C99 permet de les déclarer à
cet endroit, après les instructions de lecture.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
.o..$
....$
....$
....$
taille=2 ligne=0 colonne=2$
```

Le carré commencé en `(0, 0)` touche l'obstacle, comme celui en `(0, 1)`.
Celui en `(0, 2)` est vide : c'est le premier de taille 2.

Vérifie le premier départ quand plusieurs carrés conviennent :

```bash
printf '3 . o x\n...\n...\n...\n' | ./bsq | cat -e
```

```text
...$
...$
...$
taille=2 ligne=0 colonne=0$
```

Vérifie qu'il termine lorsqu'aucun carré de cette taille n'existe :

```bash
printf '2 . o x\n.o\n..\n' | ./bsq | cat -e
```

```text
.o$
..$
aucun carre de taille 2$
```

**Tu peux avancer si :** tu trouves les bonnes coordonnées et tu sais
terminer la recherche quand aucune position ne convient pour cette taille.

## Étape 9 — Augmenter la taille et garder le plus grand carré

**But :** reprendre ta méthode de `ft_bigest_square` dans `bsq2.c`.

Tu sais chercher une taille sur toute la carte. Maintenant, tu commences à
1 et, dès qu'un carré convient, tu mémorises ses coordonnées, augmentes la
taille et recommences depuis le début de la carte.

**Retire entièrement la fonction temporaire `ft_find_square`.** Ajoute
`ft_bigest_square` après `ft_square`, avant `ft_solve` :

```c
static int ft_bigest_square(t_map *map, int *size, int *lastx, int *lasty)
{
    int currentx = 0;
    int currenty = 0;

    *size = 1;
    *lastx = -1;
    *lasty = -1;
    while (currentx < map->line_count)
    {
        currenty = 0;
        while (currenty < map->width)
        {
            if (ft_square(map, currentx, currenty, *size) == valid)
            {
                *lastx = currentx;
                *lasty = currenty;
                (*size)++;
                currentx = -1;
                break;
            }
            currenty++;
        }
        currentx++;
    }
    (*size)--;
    return (valid);
}
```

C'est le même redémarrage que dans ton fichier :

1. `(*size)++` passe à la taille suivante.
2. `currentx = -1` prépare le retour à la première ligne.
3. `break` quitte seulement la boucle des colonnes.
4. Le `currentx++` qui suit transforme `-1` en `0`.
5. Au prochain tour, `currenty = 0` repart aussi à la première colonne.

Quand une taille échoue partout, aucun redémarrage n'a lieu. La boucle
atteint la fin de la carte, puis `(*size)--` retrouve la dernière taille
réussie. Les coordonnées mémorisées sont celles de ce dernier succès.

Pour `carte.txt`, le déroulement est :

| Taille essayée | Premier carré trouvé | Suite |
|---|---|---|
| 1 | Ligne 0, colonne 0. | Essayer 2 depuis le début. |
| 2 | Ligne 0, colonne 2. | Essayer 3 depuis le début. |
| 3 | Ligne 1, colonne 0. | Essayer 4 depuis le début. |
| 4 | Aucun. | Terminer avec taille 3, ligne 1, colonne 0. |

Si aucun carré de taille 2 n'existe, aucun carré plus grand ne peut exister :
un plus grand contiendrait lui-même un carré vide de taille 2. C'est ce qui
permet de terminer à la première taille impossible partout.

**Remplace le bloc de traitement final de `ft_solve` :**

```c
    /* Traitement de la carte valide. */
    int size = 1;
    int lastx = -1;
    int lasty = -1;

    ft_bigest_square(&map, &size, &lastx, &lasty);
    ft_display(&map);
    fprintf(stdout, "taille=%d ligne=%d colonne=%d\n", size, lastx, lasty);
    ft_free_map(&map);
    return (valid);
```

Cette fonction termine normalement même s'il n'y a aucune case vide : son
résultat est alors `size = 0`. Elle renvoie `valid` pour indiquer que la
recherche s'est déroulée normalement. Il n'est donc pas nécessaire d'ajouter
un bloc d'erreur autour de cet appel dans cette version.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
.o..$
....$
....$
....$
taille=3 ligne=1 colonne=0$
```

Vérifie deux grands carrés de même taille, placés côte à côte :

```bash
printf '3 . o x\n...o...\n...o...\n...o...\n' | ./bsq | cat -e
```

```text
...o...$
...o...$
...o...$
taille=3 ligne=0 colonne=0$
```

Le carré de gauche gagne l'égalité. À chaque taille, l'ordre de parcours
conserve le premier carré trouvé.

Vérifie une carte faite uniquement d'obstacles :

```bash
printf '2 . o x\noo\noo\n' | ./bsq | cat -e
```

```text
oo$
oo$
taille=0 ligne=-1 colonne=-1$
```

**Tu peux avancer si :** la taille et les coordonnées sont correctes, les
égalités favorisent le premier carré et l'absence de case vide donne taille 0.

## Étape 10 — Remplir le carré et afficher le résultat

**But :** transformer la carte une fois le meilleur carré connu.

La recherche doit être terminée avant de modifier les cases. Sinon, les
symboles de remplissage perturberaient les tests des candidats suivants.

**Ajoute `ft_remplace` avant `ft_solve` :**

```c
static void ft_remplace(t_map *map, int lastx, int lasty, int size)
{
    int i = 0;
    int j = 0;

    while (i < size)
    {
        j = 0;
        while (j < size)
        {
            map->lines[lastx + i][lasty + j] = map->full;
            j++;
        }
        i++;
    }
}
```

Tu retrouves le parcours de `ft_square`. Cette fois, le carré est déjà
validé : on écrit `map->full` dans ses cases.

Si `size` vaut zéro, la boucle ne démarre pas. Les coordonnées `-1` ne
sont donc jamais utilisées pour accéder au tableau.

**Remplace le bloc de traitement final de `ft_solve` :**

```c
    /* Traitement de la carte valide. */
    int size = 1;
    int lastx = -1;
    int lasty = -1;

    ft_bigest_square(&map, &size, &lastx, &lasty);
    ft_remplace(&map, lastx, lasty, size);
    ft_display(&map);
    ft_free_map(&map);
    return (valid);
```

Le `fprintf` qui affichait taille et coordonnées a disparu. Il reste
uniquement le résultat attendu par le sujet pour une carte.

**Compile, puis vérifie :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
.o..$
xxx.$
xxx.$
xxx.$
```

Vérifie la plus petite carte vide :

```bash
printf '1 . o x\n.\n' | ./bsq | cat -e
```

```text
x$
```

Vérifie une carte sans carré vide :

```bash
printf '2 . o x\noo\noo\n' | ./bsq | cat -e
```

```text
oo$
oo$
```

Vérifie la priorité au carré le plus haut, même si un autre est plus à gauche :

```bash
printf '4 . o x\nooo..\n.....\n..ooo\n..ooo\n' | ./bsq | cat -e
```

```text
oooxx$
...xx$
..ooo$
..ooo$
```

Un carré de taille 2 commence en `(0, 3)`, et d'autres commencent plus bas,
en `(1, 0)` et `(2, 0)`. Celui de la ligne 0 gagne parce qu'il est plus haut.

Vérifie que les symboles ne sont pas figés dans le code :

```bash
printf '2 0 1 2\n00\n00\n' | ./bsq | cat -e
```

```text
22$
22$
```

Vérifie aussi le symbole vide espace, avec un espace restant en fin de ligne :

```bash
printf '1   o x\n o \n' | ./bsq | cat -e
```

```text
xo $
```

**Tu peux avancer si :** le carré est correctement rempli et il n'y a
plus aucun affichage de contrôle. Le traitement d'une carte est terminé.

## Étape 11 — Traiter plusieurs fichiers et continuer après une erreur

**But :** terminer le `main` avec le fonctionnement de ton `bsq2.c`.

Chaque argument est traité dans l'ordre. Une erreur sur un fichier doit être
signalée, puis le programme passe au suivant. Quand plusieurs fichiers sont
fournis, on ajoute une ligne vide après chaque résultat, y compris le dernier.

**Remplace seulement `main` :**

```c
int main(int argc, char **argv)
{
    FILE *stream;
    int i = 1;

    if (argc == 1)
        ft_solve(stdin);
    while (i < argc)
    {
        stream = fopen(argv[i], "r");
        if (stream == NULL)
            fputs("map error\n", stderr);
        else
        {
            ft_solve(stream);
            fclose(stream);
        }
        if (argc > 2)
            fputs("\n", stdout);
        i++;
    }
    return (valid);
}
```

Le `main` ne renvoie plus immédiatement le résultat de `ft_solve`. Il
termine la boucle des fichiers et renvoie `valid`, comme ton fichier de
référence. Le sujet impose le message d'erreur et la poursuite du traitement,
sans fixer le code de retour du programme.

Les messages d'erreur restent sur `stderr`, et les séparateurs sont écrits
sur `stdout`, comme dans ton `bsq2.c`. Pour les tests mélangés, on inspecte
les deux sorties séparément : les réunir pourrait donner un ordre d'affichage
dépendant de leur mise en mémoire tampon.

**Compile, puis vérifie qu'un seul fichier fonctionne toujours :**

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
./bsq carte.txt | cat -e
```

```text
.o..$
xxx.$
xxx.$
xxx.$
```

Il n'y a pas de ligne vide supplémentaire avec un seul fichier.

Vérifie aussi `stdin` :

```bash
printf '1 . o x\n.\n' | ./bsq | cat -e
```

```text
x$
```

Prépare une petite carte valide et une carte invalide :

```bash
printf '1 . o x\n.\n' > petite.txt
printf '1 . o x\n?\n' > incorrecte.txt
```

Vérifie qu'une carte invalide n'écrit rien sur `stdout` :

```bash
./bsq incorrecte.txt > sortie.txt 2> erreurs.txt
wc -c < sortie.txt
```

```text
0
```

Le zéro est affiché par `wc` et signifie que le fichier de sortie est vide.
Inspecte l'autre sortie :

```bash
cat -e erreurs.txt
```

```text
map error$
```

Vérifie une carte valide, une erreur, puis une autre carte valide :

```bash
./bsq carte.txt incorrecte.txt petite.txt > sortie.txt 2> erreurs.txt
cat -e sortie.txt
```

```text
.o..$
xxx.$
xxx.$
xxx.$
$
$
x$
$
```

Les deux lignes vides consécutives sont les séparateurs après la première
carte et après la carte invalide. La dernière carte a bien été résolue.

```bash
cat -e erreurs.txt
```

```text
map error$
```

Les fichiers `sortie.txt` et `erreurs.txt` sont créés par les redirections
du terminal pour vérifier le résultat. Le programme ne crée aucun fichier
de sortie lui-même.

**Tu as terminé si :** une carte fonctionne depuis `stdin` ou un fichier,
plusieurs cartes sont traitées dans l'ordre, une erreur n'arrête pas les
suivantes et chaque sortie respecte son format.

## Ce qui reste dans ton fichier final

Conserve le `#define`, les en-têtes, `t_map`, l'`enum` et les fonctions suivantes :

| Fonction | Travail |
|---|---|
| `ft_init_map` | Préparer une structure vide. |
| `ft_free_map` | Libérer les lignes, puis leur tableau, et réinitialiser. |
| `ft_is_a_number` | Lire le nombre de lignes sans `atoi`. |
| `ft_is_printable` | Lire et vérifier les trois symboles. |
| `ft_is_right_char` | Vérifier les caractères d'une ligne. |
| `ft_display` | Afficher les lignes conservées avec leurs `\n`. |
| `ft_square` | Tester un candidat sans modifier la carte. |
| `ft_bigest_square` | Chercher les tailles successives avec ton redémarrage. |
| `ft_remplace` | Remplir le carré retenu. |
| `ft_solve` | Lire, valider, chercher, remplir, afficher et nettoyer. |
| `main` | Choisir les sources et continuer d'un fichier au suivant. |

Place `ft_solve` après les fonctions qu'il utilise, et `main` à la fin.
La fonction temporaire `ft_find_square` a été retirée. Il ne reste aucun
message comme `source ouverte`, `largeur=...` ou `taille=...`.

La solution appelle seulement `calloc`, `free`, `fopen`, `fclose`, `getline`,
`fputs` et `fprintf`, avec les flux `stdin`, `stdout`, `stderr`. Ils figurent
dans la liste autorisée du sujet.

Les quelques contrôles supplémentaires par rapport à ton fichier servent à
la compilation C99, à vérifier la fin de l'en-tête lu et à éviter de ranger
une largeur trop grande dans un `int`. La structure, le stockage des lignes
et la méthode de recherche restent ceux de ton `bsq2.c`.

## Retrouver l'étape responsable d'un problème

| Ce qui échoue | Étape à revoir |
|---|---|
| Ouverture d'un fichier ou choix de `stdin`. | 1 et 11. |
| Lecture d'une ligne, confusion entre capacité et longueur. | 2. |
| Nombre de lignes ou symboles incorrects. | 3 et 4. |
| Mauvaise largeur, caractère interdit, `\n` manquant. | 5. |
| Lignes répétées, ligne perdue, mauvais nombre de lignes, mémoire libérée trop tôt. | 6. |
| Un candidat avec obstacle est accepté, ou un carré touchant le bord est refusé. | 7. |
| Mauvaises premières coordonnées pour une taille donnée. | 8. |
| Mauvaise taille finale, égalité mal traitée, boucle qui ne termine pas. | 9. |
| Bonnes coordonnées mais mauvaises cases remplacées. | 10. |
| Une erreur empêche la lecture du fichier suivant, ou mauvais séparateurs. | 11. |

Pour refaire l'exercice de mémoire, reconstruis d'abord **une petite lecture
valide**, puis **un petit test de carré valide**. Les boucles suivantes
réutilisent ces deux morceaux déjà vérifiés.
