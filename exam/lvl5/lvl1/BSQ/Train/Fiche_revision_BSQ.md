# Fiche de révision — comprendre et réécrire ton BSQ

Pour reconstruire le programme depuis un fichier vide avec des tests à chaque
étape, suis le [guide pas à pas de ta méthode](../Guide_pas_a_pas_bsq2.md).

Cette fiche suit [ton fichier `bsq2.c`](./bsq2.c) et le
[sujet présent dans ce dossier](../subject%281%29.txt). Les noms de fonctions
et la méthode de recherche sont les tiens.

**Ton idée : chercher un carré de taille 1, puis 2, puis 3… À chaque taille
réussie, repartir en haut à gauche. Quand une taille est impossible partout,
garder le dernier carré trouvé.**

Les mentions **Sujet** indiquent une règle demandée. Les mentions **Ton code**
indiquent ta manière de la réaliser. Les corrections d'exercices sont dans
[un fichier séparé](./Corrections_revision_BSQ.md).

## 1. Ce que tu dois produire

Exemple de fichier d'entrée :

```text
4 . o x
.o..
....
....
....
```

La première ligne est l'**en-tête**. Elle annonce quatre lignes de carte,
`.` pour les cases vides, `o` pour les obstacles et `x` pour dessiner le carré.
L'en-tête ne compte pas dans les quatre lignes.

La sortie attendue est :

```text
.o..
xxx.
xxx.
xxx.
```

Le carré a un côté de trois cases. L'en-tête n'est pas affiché.
Le programme affiche le résultat ; il ne réécrit pas le fichier d'entrée.

| Sujet | Ton code |
|---|---|
| Trouver le plus grand carré de cases vides. | Tester des carrés entiers avec `ft_square`, en augmentant leur taille. |
| En cas d'égalité : le plus haut, puis le plus à gauche. | Parcourir les lignes du haut vers le bas, et chaque ligne de gauche à droite. |
| Remplacer les cases choisies par le symbole plein. | Modifier `map.lines` avec `ft_remplace`. |
| Lire les fichiers fournis, ou `stdin` sans argument. | Utiliser `main`, `fopen` et `ft_solve`. |
| Signaler une carte invalide avec `map error\n` sur `stderr`, puis passer à la suivante. | Faire le nettoyage dans `ft_solve`, puis laisser `main` continuer. |
| En mode plusieurs fichiers, faire suivre chaque résultat ou erreur d'un retour à la ligne. | Ajouter `fputs("\n", stdout)` après chaque argument quand `argc > 2`. |

Le sujet ne demande ni une structure particulière, ni les noms de tes
fonctions, ni une méthode de recherche particulière. Dans ce sujet local,
aucune complexité algorithmique précise n'est imposée.

Fonctions et flux autorisés par le sujet :

```text
malloc, calloc, realloc, free, fopen, fclose, getline, fscanf,
fputs, fprintf, stderr, stdout, stdin, errno
```

Tes propres fonctions sont évidemment permises. Tu n'es pas obligé d'utiliser
toute la liste. Évite d'ajouter un appel à `printf`, `strlen` ou `atoi` dans
le programme rendu : ils ne sont pas dans cette liste.

## 2. Ta structure : ranger ensemble les informations d'une carte

```c
typedef struct s_map
{
    int     line_count;
    int     width;
    char    empty;
    char    obstacle;
    char    full;
    char    **lines;
} t_map;
```

`struct` regroupe plusieurs variables. `typedef` donne à ce type le nom court
`t_map`. Tu peux donc déclarer une carte avec `t_map map;`.

| Champ | Rôle | Valeur dans l'exemple |
|---|---|---|
| `line_count` | Nombre de lignes de cases, donc hauteur. | `4` |
| `width` | Nombre de cases par ligne. | `4` |
| `empty` | Symbole d'une case disponible. | `'.'` |
| `obstacle` | Symbole d'une case interdite. | `'o'` |
| `full` | Symbole utilisé pour remplir le carré. | `'x'` |
| `lines` | Accès au tableau contenant les adresses des lignes. | Les quatre lignes lues. |

`char` contient ici un caractère. `char *` pointe vers une chaîne de
caractères. `char **` permet ici d'accéder à un tableau de ces pointeurs.

```text
map.lines[0]  pointe vers  ".o..\n\0"
map.lines[1]  pointe vers  "....\n\0"
map.lines[2]  pointe vers  "....\n\0"
map.lines[3]  pointe vers  "....\n\0"
```

Les écritures `\n` et `\0` rendent visibles deux caractères normalement
invisibles. `\n` est un retour à la ligne. `\0` marque la fin d'une chaîne C.
Chacun occupe ici un caractère en mémoire.

`map.lines[0][1]` désigne la deuxième case de la première ligne : `'o'`.
**Les indices commencent à zéro.**

Attention à tes noms de coordonnées : dans **ton code**, `x` désigne une
**ligne**, et `y` une **colonne**. Ainsi, `(1, 0)` est au début de la deuxième
ligne. `lastx` et `lasty` mémorisent le coin **supérieur gauche** du carré.

## 3. Les pointeurs : adresse et valeur

### `&map` : donner accès à la carte originale

Dans `ft_solve`, tu déclares une structure locale :

```c
t_map map;
ft_init_map(&map);
```

`map` est la structure. `&map` est son adresse.
Tu donnes cette adresse à `ft_init_map` pour que la fonction puisse modifier
la structure créée dans `ft_solve`.

La fonction reçoit cette adresse dans un pointeur :

```c
static void ft_init_map(t_map *map)
{
    map->width = 0;
    /* Les autres champs sont aussi initialisés dans ton code. */
}
```

Le nom `map` est le même, mais son type dépend de l'endroit :

| Endroit | Type de `map` | Accéder à la largeur |
|---|---|---|
| Dans `ft_solve` | `t_map`, la structure elle-même. | `map.width` |
| Dans `ft_init_map`, `ft_square`, etc. | `t_map *`, un pointeur vers la structure. | `map->width` |

`map->width` signifie exactement `(*map).width` : suivre le pointeur, puis
accéder au champ `width`.

En C, les arguments sont copiés. Ici, c'est **l'adresse** qui est copiée.
Les deux fonctions peuvent donc accéder à la même structure.

### `int *size` : modifier un entier de la fonction appelante

Dans `ft_solve` :

```c
int size = 1;
int lastx = -1;
int lasty = -1;

ft_bigest_square(&map, &size, &lastx, &lasty);
```

Dans `ft_bigest_square`, le paramètre `int *size` reçoit l'adresse de
l'entier `size` de `ft_solve`.

| Écriture dans `ft_bigest_square` | Signification |
|---|---|
| `size` | L'adresse de l'entier. |
| `*size` | L'entier situé à cette adresse. |
| `*size = 1;` | Écrire `1` dans l'entier de `ft_solve`. |
| `(*size)++;` | Augmenter cet entier de `1`. |
| `(*size)--;` | Diminuer cet entier de `1`. |

Petit exemple indépendant :

```c
int nombre = 4;
int *p = &nombre;

(*p)--;
/* nombre vaut maintenant 3. p contient toujours la même adresse. */
```

**Les parenthèses comptent.** `(*size)--` diminue la valeur pointée.
`*size--` se lit `*(size--)` : cela diminue le pointeur, et ce n'est pas
l'opération voulue. N'utilise pas cette dernière écriture ici.

Le principe est le même pour `int *i` dans tes fonctions de lecture :
`(*i)++` avance l'indice conservé dans `ft_solve`.

À l'inverse, `ft_square(..., int size)` reçoit une **copie de la taille**.
Cette fonction doit tester cette taille, elle n'a pas besoin de la changer
chez son appelant.

## 4. Chaque fonction a un travail précis

Les lignes indiquées correspondent à la version de `bsq2.c` utilisée pour
cette fiche.

| Fonction | Ligne | Ce qu'elle fait |
|---|---:|---|
| `ft_init_map` | 23 | Met les nombres et symboles à zéro, et `lines` à `NULL`. N'alloue rien. |
| `ft_free_map` | 33 | Libère chaque ligne, puis le tableau de pointeurs, puis réinitialise la structure. |
| `ft_is_a_number` | 49 | Lit le nombre de lignes, vérifie qu'il est positif et représentable dans un `int`, puis passe le premier espace. |
| `ft_is_printable` | 75 | Lit les trois symboles, vérifie leurs séparateurs, leur caractère affichable, leurs différences et le `\n` final. |
| `ft_is_right_char` | 100 | Vérifie les caractères d'une ligne : `empty`, `obstacle` ou son retour à la ligne. |
| `ft_square` | 116 | Vérifie qu'un carré d'une taille donnée tient dans la carte et ne contient que des cases vides. Ne modifie rien. |
| `ft_bigest_square` | 136 | Cherche des carrés de tailles croissantes. Écrit la taille finale et le coin du meilleur carré grâce aux pointeurs. |
| `ft_remplace` | 166 | Remplace les cases du carré retenu par `full`. |
| `ft_display` | 183 | Affiche les lignes avec `fputs`, sur `stdout`. |
| `ft_solve` | 194 | Organise la lecture, les validations, la recherche, l'affichage et le nettoyage d'une carte. |
| `main` | 298 | Choisit `stdin` ou les fichiers, ouvre et ferme les fichiers, puis passe au suivant. |

`static`, devant ces fonctions, limite leur utilisation à ce fichier C.
Cela ne veut pas dire que leurs variables locales sont conservées entre
deux appels.

Ton `enum` donne un nom aux résultats :

```c
enum valid_error
{
    valid = 0,
    error = 1
};
```

**Dans ta convention, zéro signifie réussite.** Écris donc :

```c
if (ft_square(map, currentx, currenty, *size) == valid)
```

Un simple `if (ft_square(...))` ferait entrer dans le bloc quand le résultat
est non nul, donc quand le carré est refusé.

## 5. Le trajet complet : du fichier au carré affiché

1. **`main` choisit la source.** Sans chemin, il appelle `ft_solve(stdin)`.
   Avec des chemins, il utilise `fopen(argv[i], "r")`. `"r"` signifie lecture.
2. **`ft_solve` initialise sa carte.** Ses pointeurs doivent avoir une valeur
   connue avant toute lecture ou libération.
3. **Un premier `getline` lit l'en-tête.** Son buffer est stocké dans `line`.
4. **Les deux fonctions d'en-tête remplissent la structure.** Elles récupèrent
   le nombre de lignes, puis `empty`, `obstacle` et `full`.
5. **Le buffer de l'en-tête est libéré.** Ses informations utiles sont déjà
   copiées dans les champs de `map`.
6. **`calloc` réserve le tableau de pointeurs.** Il contient un emplacement
   pour chacune des `map.line_count` lignes.
7. **La boucle lit exactement ce nombre de lignes.** Pour chacune : vérifier
   la longueur, les caractères et le `\n`, puis conserver son buffer dans
   `map.lines[i]`.
8. **Un `getline` supplémentaire cherche des données en trop.** S'il lit
   quelque chose, même une ligne vide, le nombre annoncé était incorrect.
9. **`ft_bigest_square` calcule le résultat.** Il écrit `size`, `lastx` et
   `lasty`. La carte contient encore ses caractères d'entrée.
10. **`ft_remplace` dessine le carré dans les lignes mémorisées.**
11. **`ft_display` affiche ces lignes.** Les `\n` sont déjà dans les chaînes.
12. **`ft_free_map` libère la carte.** De retour dans `main`, chaque fichier
    ouvert est fermé avec `fclose`, puis le prochain argument est traité.

`argc` compte aussi le nom du programme :

| Commande | `argc` | Lecture |
|---|---:|---|
| `./bsq` | `1` | `stdin` |
| `./bsq a.txt` | `2` | `argv[1]` |
| `./bsq a.txt b.txt` | `3` | `argv[1]`, puis `argv[2]` |

Un échec de `fopen` donne `NULL`. Dans ce cas, `main` affiche l'erreur et
continue ; il n'appelle pas `fclose` sur ce pointeur nul.

Un `return (error)` dans `ft_solve` revient dans `main`. Il ne termine pas
tout le programme. C'est ce qui permet de traiter le prochain fichier.

## 6. Bien comprendre `getline`, `length` et `capacity`

Ton point de départ est :

```c
char    *line = NULL;
size_t  capacity = 0;
ssize_t length;

length = getline(&line, &capacity, stream);
```

`getline` lit jusqu'au prochain `\n`, ou jusqu'à la fin du fichier.
Il réserve ou agrandit la mémoire du buffer si nécessaire. Il place un `\0`
à la fin des caractères lus pour former une chaîne C.

Il reçoit `&line` pour pouvoir changer le pointeur `line`. Le type de cette
adresse est `char **`. Il reçoit `&capacity` pour pouvoir mettre à jour la
taille du buffer alloué.

| Variable | Question à laquelle elle répond |
|---|---|
| `line` | Où sont les caractères lus ? |
| `length` | Combien de caractères cet appel a-t-il lus ? |
| `capacity` | Combien d'octets le buffer peut-il contenir au total ? |

Exemple pour une ligne `..o.` terminée par Entrée :

```text
Indice       0    1    2    3     4      5
Caractère   '.'  '.'  'o'  '.'  '\n'   '\0'
```

- `length` vaut **5** : les quatre cases et le `\n`.
- `\0` n'est **pas compté** dans `length`.
- `capacity` vaut **au moins 6**, éventuellement beaucoup plus. Tu ne dois
  pas supposer qu'elle vaut exactement `length + 1`.
- La largeur de la carte vaut **4**, donc `length - 1`.

**Tu retires le `\n` du calcul de largeur, pas de la chaîne stockée.**
Ton code n'efface pas ce caractère. C'est pourquoi :

```c
fputs(map->lines[i], stdout);
```

affiche déjà le retour à la ligne. `fputs` n'en ajoute pas lui-même.

`ssize_t` est un type entier signé : `length` peut valoir `-1`.
`size_t` est un type entier non signé adapté aux tailles mémoire : c'est
le type de `capacity`.

`getline` renvoie `-1` si aucun contenu n'a pu être lu, par exemple à la fin
du fichier, ou lors d'une erreur. Une ligne sans `\n` peut quand même être
lue avec une longueur positive. **Ce n'est donc pas à `getline` de valider
le format BSQ.**

Tes contrôles sur les lignes sont :

```c
if (length <= 1)
    /* Refuser une lecture échouée ou une ligne trop courte. */

if (line[length - 1] != '\n')
    /* Refuser une ligne sans retour à la ligne final. */
```

Ces deux extraits sont des repères, pas des blocs complets à compiler seuls.
Dans ton vrai code, chaque refus fait aussi le nettoyage et affiche l'erreur.

La ligne `"\n"` a une longueur de `1` mais aucune case. La ligne `".\n"`
a une longueur de `2` et une case : elle est assez longue.

Enfin, ne boucle pas jusqu'à `capacity` pour valider les caractères.
Seuls les `length` caractères lus font partie de la ligne.

## 7. Lire et valider l'en-tête

### Le nombre : `ft_is_a_number`

Tu commences par `*i = 0`, puis tu lis les chiffres.
`line[*i] - '0'` transforme un chiffre écrit en caractère en sa valeur :
`'7' - '0'` donne l'entier `7`.

Pour lire `12` :

| Caractère | Calcul | `result` |
|---|---|---:|
| `'1'` | `0 * 10 + 1` | `1` |
| `'2'` | `1 * 10 + 2` | `12` |

Avant chaque calcul, tu protèges l'entier :

```c
if (result > (INT_MAX - value) / 10)
    return (error);
```

Cela vérifie que `result * 10 + value` ne dépassera pas la plus grande
valeur autorisée pour un `int`. Le contrôle se fait **avant** le calcul
qui pourrait déborder.

Ensuite, tu refuses zéro, tu mémorises `line_count`, tu vérifies l'espace
séparateur et tu avances `i` vers le premier symbole.

**Sujet :** il faut au moins une ligne et un nombre cohérent avec la carte.
**Ton code :** tu utilises un `int`, une suite de chiffres sans signe et
une limite `INT_MAX`. Les zéros au début sont acceptés si le résultat est
positif : `01` donne `1`.

### Les trois symboles : `ft_is_printable`

Après la lecture du nombre, cette fonction poursuit au même indice `i`.

Pour `4 . o x\n` :

```text
Indice       0    1    2    3    4    5    6     7
Caractère   '4'  ' '  '.'  ' '  'o'  ' '  'x'  '\n'
                      ^
          i vaut 2 à l'entrée de ft_is_printable
```

Elle prend successivement `empty`, `obstacle` et `full`. Elle vérifie :

- un caractère affichable entre `' '` et `'~'` pour chaque symbole ;
- un espace séparateur après `empty` et après `obstacle` ;
- trois symboles tous différents ;
- un `\n` immédiatement après `full`.

**Sujet :** les trois symboles doivent être présents, affichables et
distincts. Les chiffres sont autorisés. La première ligne contient les
quatre informations séparées par des espaces.

**Ton code :** tu lis exactement un espace à chaque position de séparateur
et tu utilises la plage ASCII de l'espace au tilde. Tu ne sautes pas un
nombre quelconque d'espaces ou de tabulations.

L'espace lui-même est affichable. Par exemple, dans l'en-tête `1   o x`,
il y a trois espaces après `1` : séparateur, symbole vide, séparateur.
Ta lecture par positions sait gérer ce cas. Ne remplace pas les symboles
par des constantes `'.'`, `'o'`, `'x'` dans les fonctions de recherche.

## 8. La mémoire : qui alloue, qui conserve, qui libère ?

### `NULL` et initialisation

`NULL` représente un pointeur nul : il ne désigne aucun objet utilisable.
Ce n'est pas une chaîne vide et tu ne dois pas lire `line[0]` quand
`line == NULL`.

`ft_init_map` met les champs dans un état connu. La valeur `0` affectée à
`empty`, par exemple, n'est pas le caractère chiffre `'0'`.

`ft_init_map` ne libère rien. Si tu l'appelles directement sur une carte
encore allouée, tu perds son adresse `lines` et tu provoques une fuite.

### `calloc` réserve le tableau, `getline` réserve chaque ligne

```c
map.lines = calloc(map.line_count, sizeof(char *));
```

Tu réserves `line_count` emplacements de la taille d'un pointeur.
`sizeof(char *)` n'est pas la largeur d'une ligne.

`calloc` met la mémoire réservée à zéro. Dans l'environnement utilisé pour
cet exercice, les pointeurs du tableau sont ainsi initialisés à `NULL`.
Les caractères des lignes seront alloués séparément par `getline`.

Après une lecture validée :

```c
map.lines[i] = line;
line = NULL;
capacity = 0;
```

La première instruction **copie l'adresse**, pas les caractères.
Le tableau conserve maintenant le buffer lu.

Puis `line = NULL` permet au prochain `getline` de créer un autre buffer.
Cela ne change pas l'adresse déjà conservée dans `map.lines[i]`.
Tu remets `capacity` à zéro pour repartir avec ce nouveau buffer.

Si tu réutilisais directement le même buffer pour la ligne suivante, tu
pourrais écraser une ligne déjà stockée. Une réallocation pourrait aussi
rendre une ancienne adresse inutilisable.

### Tableau des responsabilités

| Ressource | Créée ou réservée par | Libérée par |
|---|---|---|
| Structure locale `map` | Déclaration `t_map map` dans `ft_solve`. | Sa durée de vie finit au retour de `ft_solve` ; aucun `free(&map)`. |
| Buffer de l'en-tête | Premier `getline`. | `free(line)` dans `ft_solve`, sur succès ou erreur. |
| Tableau `map.lines` | `calloc` dans `ft_solve`. | `ft_free_map`. |
| Ligne acceptée et stockée | `getline`, puis affectation à `map.lines[i]`. | `ft_free_map`, avec `free(map->lines[i])`. |
| Ligne en cours, refusée avant stockage | `getline`. | `free(line)` dans le bloc d'erreur de `ft_solve`. |
| Buffer de la lecture supplémentaire | Dernier `getline`. | `free(line)`, même lorsque `getline` a renvoyé `-1`. |
| Fichier ouvert | `fopen` dans `main`. | `fclose(stream)` dans `main`, même si la carte était invalide. |

`stdin`, `stdout` et `stderr` sont les flux standard déjà disponibles.
Ton code ne les ouvre pas et ne les ferme pas. Un `FILE *` ouvert se ferme
avec `fclose`, pas avec `free`.

### Pourquoi `ft_free_map` libère en deux étapes

Pour une carte de trois lignes, après stockage de la première :

```text
map.lines[0] = adresse d'une ligne allouée
map.lines[1] = NULL
map.lines[2] = NULL
```

Si la deuxième ligne est invalide, tu libères d'abord son buffer temporaire
avec `free(line)`. Ensuite `ft_free_map` parcourt les trois emplacements.

`free(NULL)` est autorisé et ne fait rien. Les emplacements encore inutilisés
ne posent donc pas de problème.

L'ordre de `ft_free_map` est :

1. Libérer chaque buffer `map->lines[i]` et remettre son pointeur à `NULL`.
2. Libérer le tableau de pointeurs `map->lines`.
3. Appeler `ft_init_map` pour remettre toute la structure à zéro.

Libérer seulement `map.lines` laisserait les buffers des lignes alloués.
Libérer le tableau d'abord ferait perdre le moyen de retrouver ces buffers.

`free(p)` rend le bloc à l'allocateur, mais ne met pas automatiquement `p`
à `NULL`. Lire le bloc ensuite, ou le libérer une deuxième fois, est une erreur.
Le principe à retenir : **un bloc alloué, une libération, après sa dernière
utilisation**.

## 9. Les boucles imbriquées, `break`, `continue`, `return`

### Deux boucles pour visiter des cases

Dans `ft_square` et `ft_remplace`, `i` est un décalage de ligne et `j` un
décalage de colonne à l'intérieur du carré.

```c
i = 0;
while (i < size)
{
    j = 0;
    while (j < size)
    {
        /* Case : map->lines[startx + i][starty + j] */
        j++;
    }
    i++;
}
```

Pour une taille `2`, les couples `(i, j)` sont visités dans cet ordre :

```text
(0, 0) -> (0, 1) -> (1, 0) -> (1, 1)
```

**Il faut remettre `j = 0` à chaque nouvelle ligne.** Sinon, après la première
ligne, `j` vaut déjà `size` et les suivantes ne sont pas parcourues.

### Trois instructions différentes

| Instruction | Effet | Exemple dans ton programme |
|---|---|---|
| `break;` | Quitte seulement la boucle la plus proche qui l'entoure. | Sort de la boucle sur `currenty` quand un carré convient. |
| `continue;` | Saute la fin du tour courant de la boucle la plus proche et passe au tour suivant. | Il n'y en a **aucun** dans ton fichier actuel. |
| `return (valeur);` | Termine toute la fonction et rend une valeur à son appelant. | Un obstacle fait terminer `ft_square` avec `error`. |

Un exemple de `continue`, ajouté uniquement pour l'explication :

```c
int i = 0;
while (i < 3)
{
    i++;
    if (i == 2)
        continue;
    fprintf(stdout, "%d\n", i);
}
```

Cela affiche `1`, puis `3`. Pour `i == 2`, l'affichage est sauté.
Dans un `while`, `continue` revient au test de la boucle : il n'exécute
pas automatiquement un `i++` placé plus bas. Oublier cela peut créer une
boucle infinie.

Un `return` ne fait aucun `free` à ta place. Les allocations nécessaires
doivent être libérées avant de sortir d'une fonction responsable de leur
nettoyage.

## 10. Tester un carré : `ft_square`

L'appel :

```c
ft_square(map, 1, 0, 3);
```

demande : « Le carré de côté 3, commençant à la ligne 1 et à la colonne 0,
est-il entièrement vide ? »

Première étape : vérifier ses limites.

```c
if (startx + size > map->line_count || starty + size > map->width)
    return (error);
```

Le dernier indice utilisé en ligne sera `startx + size - 1`.
Avec quatre lignes, `startx = 1` et `size = 3`, cela donne `3`, un indice
autorisé. `startx + size` vaut `4`, exactement la hauteur : le carré tient.

**Ici, le test doit donc utiliser `>`, pas `>=`.**

Deuxième étape : visiter toutes les cases du carré grâce aux deux boucles.

```c
if (map->lines[startx + i][starty + j] != map->empty)
    return (error);
```

La première case non vide suffit pour refuser le carré entier.
`return` quitte immédiatement les deux boucles **et la fonction**.
Si toutes les cases sont vides, la fonction atteint `return (valid)`.

Ici, `error` veut dire **« ce candidat ne convient pas »**. Ce n'est pas
une carte invalide et cela ne doit pas afficher `map error`.
Le chercheur essaie simplement une autre position.

## 11. Ta recherche du plus grand carré

Voici le cœur de `ft_bigest_square`, avec tes instructions et des commentaires :

```c
*size = 1;                     /* Taille que l'on essaie maintenant. */
*lastx = -1;                   /* Aucun carré trouvé pour l'instant. */
*lasty = -1;
while (currentx < map->line_count)
{
    currenty = 0;
    while (currenty < map->width)
    {
        if (ft_square(map, currentx, currenty, *size) == valid)
        {
            *lastx = currentx; /* Coin du carré qui vient de réussir. */
            *lasty = currenty;
            (*size)++;        /* Chercher maintenant un carré plus grand. */
            currentx = -1;
            break;            /* Quitter seulement la boucle des colonnes. */
        }
        currenty++;
    }
    currentx++;               /* Après -1, cette instruction redonne 0. */
}
(*size)--;                    /* Revenir à la dernière taille réussie. */
```

Dans la fonction complète, `currentx` et `currenty` sont déclarés et
initialisés à zéro avant ce bloc.

### Pourquoi `currentx = -1` ?

Quand un carré est trouvé :

1. Tu mémorises son coin.
2. Tu augmentes la taille à chercher.
3. Tu mets `currentx` à `-1`.
4. `break` quitte la boucle des colonnes.
5. Le `currentx++` situé après cette boucle s'exécute : `-1` devient `0`.
6. Le prochain tour remet `currenty` à `0`.

La taille suivante est donc cherchée à nouveau depuis `(0, 0)`.
Tu n'utilises pas `-1` pour accéder à la carte : l'incrément arrive avant
le prochain test de carré.

Si tu écrivais `currentx = 0` à cet endroit, l'incrément donnerait `1` et
tu sauterais la première ligne pour la nouvelle taille.

### Pourquoi `(*size)--` à la fin ?

Pendant la recherche, `*size` représente la taille **à essayer**.
Si un carré de taille `3` est trouvé, tu passes immédiatement à `4`.
Si aucun carré de taille `4` n'existe, la recherche se termine avec `4`.
Le résultat à dessiner est pourtant de taille `3` : tu retires donc `1`.

`lastx` et `lasty` restent ceux du dernier succès : ils ne changent pas
lorsqu'un candidat échoue.

### Pourquoi peut-on s'arrêter après une taille impossible ?

Un carré vide de côté `4` contient forcément un carré vide de côté `3`.
Donc, si aucun carré de côté `3` n'existe nulle part, il ne peut pas exister
de carré de côté `4`, `5`, etc.

Ta fonction termine après un parcours complet sans succès pour une taille.
C'est suffisant pour savoir que la taille précédente était maximale.

### Pourquoi l'égalité haut, puis gauche est respectée ?

Pour une taille donnée, tu essaies d'abord toutes les colonnes de la ligne
`0`, puis celles de la ligne `1`, etc. Tu gardes le **premier** succès et
tu passes immédiatement à la taille suivante.

Le premier succès de la taille maximale est donc le carré le plus haut,
puis le plus à gauche. Ne continue pas à remplacer ses coordonnées par
celles d'autres carrés de même taille.

## 12. Exemple déroulé sur une carte de quatre lignes

Les coordonnées écrites autour de la carte servent à l'explication ; elles
ne font pas partie du fichier.

```text
       y=0 1 2 3
x=0      . o . .
x=1      . . . .
x=2      . . . .
x=3      . . . .
```

Au début : `size = 1`, `lastx = -1`, `lasty = -1`.

**Recherche de taille 1.** Le départ `(0, 0)` contient `.` : succès.
Tu mémorises `(0, 0)`, passes à `size = 2`, puis repars au début.

**Recherche de taille 2.**

| Départ essayé | Résultat |
|---|---|
| `(0, 0)` | Échec : le carré contient l'obstacle `(0, 1)`. |
| `(0, 1)` | Échec : sa première case est cet obstacle. |
| `(0, 2)` | Succès : les quatre cases des lignes 0–1, colonnes 2–3 sont vides. |

Tu mémorises `(0, 2)`, passes à `size = 3`, puis repars au début.

**Recherche de taille 3.**

| Départ essayé | Résultat |
|---|---|
| `(0, 0)` | Échec : contient l'obstacle `(0, 1)`. |
| `(0, 1)` | Échec : contient cet obstacle. |
| `(0, 2)` | Échec : `2 + 3 > 4`, dépasse à droite. |
| `(0, 3)` | Échec : dépasse à droite. |
| `(1, 0)` | Succès : les neuf cases sont vides. |

Tu mémorises `(1, 0)` et passes à `size = 4`.
Il existe aussi un carré de taille 3 en `(1, 1)`, mais `(1, 0)` est plus
à gauche. Tu as déjà retenu le bon.

**Recherche de taille 4.** Tu repars en `(0, 0)`.
Ce seul départ qui pourrait tenir contient un obstacle.
Tous les autres départs dépassent à droite ou en bas. Aucun succès.
La boucle extérieure finit par atteindre `currentx == 4` et se termine.

| Moment | `size` | `(lastx, lasty)` |
|---|---:|---|
| Après le succès de taille 1 | `2` à essayer | `(0, 0)` |
| Après le succès de taille 2 | `3` à essayer | `(0, 2)` |
| Après le succès de taille 3 | `4` à essayer | `(1, 0)` |
| Après l'échec complet de taille 4 | `4` | `(1, 0)` |
| Après `(*size)--` | **`3` à dessiner** | **`(1, 0)`** |

`ft_remplace` remplit maintenant les lignes `1`, `2`, `3` et les colonnes
`0`, `1`, `2`. `ft_display` affiche :

```text
.o..
xxx.
xxx.
xxx.
```

### Cas particulier : seulement des obstacles

Avec `Train/map.txt`, aucune case ne permet même un carré de taille `1`.
La recherche finit avec `size = 0` après la décrémentation. Les coordonnées
restent `-1`.

Ce n'est pas une carte invalide. Dans `ft_remplace`, `i` vaut `0` et le test
`i < size` est faux immédiatement. Aucun accès avec l'indice `-1` n'a lieu.
La carte est affichée sans remplacement.

## 13. Validations obligatoires et emplacement des contrôles

Les règles de cette table viennent du sujet :

| À vérifier | Pourquoi refuser sinon ? | Où ton code le fait |
|---|---|---|
| Présence d'un en-tête. | Impossible de connaître la carte. | Premier `getline`. |
| Nombre de lignes strictement positif. | Il faut au moins une ligne. | `ft_is_a_number`. |
| Trois symboles présents, affichables et distincts. | Les trois rôles doivent être définis sans confusion. | `ft_is_printable`. |
| Format d'en-tête avec séparateurs et retour à la ligne. | Les informations doivent suivre le format annoncé. | Les deux fonctions d'en-tête. |
| Au moins une case par ligne. | Une ligne vide n'est pas une ligne de carte valide. | `length <= 1`. |
| Largeur identique pour toutes les lignes. | La carte doit être rectangulaire. | `map.width` puis comparaison avec `length - 1`. |
| Seulement `empty` ou `obstacle` dans les cases d'entrée. | `full` sert à dessiner le résultat. | `ft_is_right_char`. |
| Un `\n` à la fin de chaque ligne, y compris la dernière. | Le sujet exige un retour à la ligne à chaque fin de ligne. | `line[length - 1] != '\n'`. |
| Exactement le nombre de lignes annoncé. | Ni ligne manquante, ni donnée en trop. | Boucle de lecture puis `getline` supplémentaire. |
| Erreur sur `stderr`, puis traitement du fichier suivant. | Une carte invalide ne doit pas bloquer les suivantes. | Blocs d'erreur de `ft_solve` et boucle de `main`. |

`ft_is_right_char` autorise aussi `\n`, car ton buffer contient ce caractère
après les cases. Avec `getline`, un `\n` lu termine la ligne : ce n'est
pas une case supplémentaire. Le contrôle final vérifie qu'il est présent.

Le sujet dit que la carte d'entrée est faite de cases vides et d'obstacles.
Même si `full` est déclaré dans l'en-tête, il n'est pas accepté comme case
d'entrée par ton code, conformément à cette description.

À distinguer des règles de format : vérifier `calloc == NULL`, empêcher
un débordement d'entier et nettoyer les allocations sont des protections
nécessaires au fonctionnement du programme C.

Une carte toute vide est valide. Une carte toute en obstacles aussi.
Une carte `1 × 1` est valide. La carte peut être rectangulaire : c'est le
carré choisi qui doit avoir autant de lignes que de colonnes.

## 14. Les erreurs à éviter, et les points réels de ton fichier

### Ce qui peut facilement casser lors de la réécriture

| Erreur | Conséquence | Repère à retenir |
|---|---|---|
| Utiliser `.` sur un pointeur de structure. | Accès incorrect ; compilation refusée. | Structure : `.` ; pointeur : `->`. |
| Oublier `&` pour les résultats à modifier. | Tu ne passes pas l'adresse attendue. | `&size`, `&lastx`, `&lasty`, `&i`. |
| Écrire `*size--`. | Tu modifies le pointeur. | `(*size)--`. |
| Traiter `valid` comme vrai dans un `if`. | Tu inverses réussite et échec. | Chez toi, `valid == 0`. |
| Utiliser `capacity` comme longueur de ligne. | Tu examines des octets qui ne sont pas du texte lu. | Valider jusqu'à `length`. |
| Prendre `length` comme largeur. | Tu comptes le `\n` comme une case. | Largeur : `length - 1`, avec `\n` vérifié. |
| Oublier `j = 0` ou `currenty = 0`. | Tu sautes des cases des lignes suivantes. | Réinitialiser la colonne à chaque ligne. |
| Remplacer `currentx = -1` par `0`. | Tu sautes la ligne 0 à la taille suivante. | Tenir compte du `currentx++` après `break`. |
| Oublier le dernier `(*size)--`. | Tu remplis avec la taille qui vient d'échouer, avec un risque d'accès hors carte. | La taille finale est la dernière taille réussie. |
| Confondre ligne et colonne. | Les limites ne correspondent plus aux indices. | Chez toi : `x` = ligne, `y` = colonne. |
| Utiliser `>=` dans le contrôle des limites du carré. | Tu refuses les carrés qui touchent exactement un bord. | `start + size > dimension`. |
| Remplir les cases pendant la recherche. | Les prochains candidats voient déjà des caractères `full`. | Chercher tout d'abord, remplacer ensuite. |
| Libérer `line` après l'avoir stockée dans `map.lines[i]`. | Le tableau garde une adresse vers de la mémoire libérée. | Après transfert : `line = NULL`, libération finale par `ft_free_map`. |
| Réutiliser le buffer d'une ligne déjà conservée. | Tu risques d'écraser une ligne précédente. | Après stockage : `line = NULL`, `capacity = 0`. |
| Oublier la lecture après la dernière ligne annoncée. | Tu acceptes des données supplémentaires. | Faire le dernier `getline`, puis libérer son buffer. |
| Afficher `map error` à chaque carré refusé. | Une recherche normale produit des messages d'erreur. | Échec d'un candidat ≠ carte invalide. |

### Ce qui mérite attention dans la version actuelle

**1. La déclaration de `getline` en C99 strict.**

Dans l'environnement testé, ton fichier compile avec
`cc -Wall -Wextra -Werror`, mais échoue avec `-std=c99` seul : le compilateur
ne voit plus la déclaration de `getline`.

Pour compiler ton fichier actuel en C99 strict :

```bash
cc -Wall -Wextra -Werror -std=c99 -D_POSIX_C_SOURCE=200809L bsq2.c -o /tmp/bsq_revision
```

Autre possibilité lors de la réécriture : mettre cette ligne **avant tous
les `#include`** :

```c
#define _POSIX_C_SOURCE 200809L
```

Elle rend disponibles les déclarations POSIX concernées, dont celle de
`getline`, sur cet environnement. `getline` est bien autorisé par le sujet.
Le sujet local ne fixe pas lui-même l'option `-std=c99` : c'est un point de
compilation, pas une nouvelle règle de format des cartes.

**2. La largeur est stockée dans un `int`.**

Tu protèges le nombre de lignes contre un dépassement, mais tu affectes
`length - 1` à `map.width` sans vérifier qu'il tient dans un `int`.
Pour une ligne extrêmement longue, la conversion peut donner une mauvaise
largeur.

Une protection à ajouter lors de la réécriture, après `length <= 1` et
avant l'affectation de la largeur, serait :

```c
if (length - 1 > INT_MAX)
{
    free(line);
    ft_free_map(&map);
    fputs("map error\n", stderr);
    return (error);
}
```

Cela garde ta méthode. La limite vient du type `int` choisi, pas d'une limite
de dimensions indiquée dans le sujet. Les additions `startx + size` et
`starty + size` méritent également une protection pour des dimensions
extrêmes : deux entiers valides peuvent avoir une somme trop grande.

**3. La lecture supplémentaire assimile `-1` à la fin du fichier.**

C'est ce qui se passe sur les fichiers ordinaires testés. Techniquement,
`getline` peut aussi renvoyer `-1` en cas d'erreur de lecture ou d'allocation.
Le dernier test de ton code ne distingue pas ces causes. Retiens la
signification complète de `-1`, sans ajouter une fonction interdite par
le sujet pour le vérifier.

### Ce qui n'est pas un bug de recherche

- `ft_init_map(&map);` suivi immédiatement de `ft_free_map(&map);`, au début
  de `ft_solve`, est **redondant mais sans danger** : rien n'a encore été
  alloué. L'initialisation seule suffit à cet endroit. Il ne faut pas appeler
  `ft_free_map` sur une structure locale non initialisée.
- `ft_bigest_square` renvoie toujours `valid`. Le bloc qui teste son retour
  contre `error` dans `ft_solve` n'est donc jamais exécuté actuellement.
  Tes vrais résultats passent par les trois pointeurs.
- `main` ignore le retour de `ft_solve` et finit avec `valid`, même après une
  carte invalide. Le sujet fourni n'impose pas de code de sortie particulier.
  Le message sur `stderr` et la poursuite du traitement restent indispensables.
- `lenght`, `ft_bigest_square` et `ft_remplace` ont des noms approximatifs,
  mais leur orthographe ne casse rien si tu l'utilises partout de façon
  cohérente. La fiche garde tes noms pour que tu retrouves le code.
- En mode plusieurs fichiers, ton `main` ajoute un `\n` sur `stdout` après
  chaque argument, y compris le dernier et ceux en erreur. Les lignes de
  carte et `map error\n` possèdent déjà leur propre fin de ligne. Distingue
  bien ce séparateur ajouté par `main` du `\n` contenu dans chaque ligne.
  En cas d'erreur, le message est sur `stderr` et le séparateur sur `stdout`.

## 15. Reconstruire le programme dans un ordre simple

Pour le réécrire de mémoire, avance par responsabilités :

1. Définir `t_map`, `valid` et `error`.
2. Écrire `ft_init_map`, puis `ft_free_map` : prévoir le nettoyage avant
   d'accumuler des allocations.
3. Écrire les deux fonctions d'en-tête, puis `ft_is_right_char`.
4. Écrire `ft_square` : limites, deux boucles, refus à la première case
   non vide.
5. Écrire `ft_bigest_square` : taille 1, parcours, mémorisation, taille
   suivante, redémarrage, décrémentation finale.
6. Écrire `ft_remplace` et `ft_display`.
7. Écrire `ft_solve` dans l'ordre lecture → validation → stockage → recherche
   → remplacement → affichage → libération.
8. Écrire `main` : entrée standard ou boucle sur les fichiers.

Placer les petites fonctions avant celles qui les appellent permet de
garder ton organisation sans ajouter de prototypes.

Ton programme a été vérifié pour cette fiche avec l'exemple officiel,
les 682 cartes possibles utilisant `.` et `o` pour des hauteurs et largeurs
de 1 à 3, sept cas valides ciblés, 22 entrées rejetées et un lancement sur
plusieurs fichiers avec des erreurs intermédiaires. Sept parcours de succès
et d'erreur ont aussi été contrôlés avec AddressSanitizer et détection des
fuites, sans diagnostic. Cela ne prouve pas tous les cas extrêmes.

Les commandes ci-dessous se lancent **depuis `Train`**. Elles compilent
uniquement ton fichier et placent l'exécutable dans `/tmp` :

```bash
cc -Wall -Wextra -Werror -std=c99 -D_POSIX_C_SOURCE=200809L bsq2.c -o /tmp/bsq_revision
printf '1 . o x\n.\n' | /tmp/bsq_revision
printf '1 . o x\no\n' | /tmp/bsq_revision
printf '4 . o x\n.o..\n....\n....\n....\n' | /tmp/bsq_revision
printf '2 . o x\n..\n.\n' | /tmp/bsq_revision
printf '1 . o x\n..' | /tmp/bsq_revision
```

Attendus : `x`, puis `o`, puis la carte avec le carré de taille 3, puis
`map error` pour chacun des deux derniers tests. Les sorties normales et
les erreurs finissent par `\n`. Ici, `printf` est une commande du terminal,
pas un appel ajouté au programme C.

Ne compile pas automatiquement tous les `*.c` du dossier d'entraînement :
il contient aussi `bsq.c`, une autre version pouvant définir son propre
`main`. Pour cette fiche, la source à compiler est bien `bsq2.c`.

## 16. Checklist pour l'examen

### Sujet

- [ ] Je n'utilise que les fonctions externes autorisées.
- [ ] Sans argument, je lis `stdin` ; avec des arguments, je traite tous les fichiers.
- [ ] Je vérifie l'en-tête, ses séparateurs et les trois symboles affichables distincts.
- [ ] Les symboles ne sont pas figés : les chiffres et le symbole espace fonctionnent.
- [ ] Le nombre de lignes est positif et correspond exactement au contenu.
- [ ] Chaque ligne a au moins une case, la bonne largeur et son `\n` final.
- [ ] Les cases d'entrée contiennent seulement `empty` ou `obstacle`.
- [ ] Je rejette aussi une ligne supplémentaire, même vide.
- [ ] Je retiens le plus grand carré, puis le plus haut et le plus à gauche en cas d'égalité.
- [ ] Une carte toute en obstacles reste valide et s'affiche sans remplacement.
- [ ] J'affiche seulement la carte résolue, sans en-tête ni affichage de débogage.
- [ ] Une erreur produit exactement `map error\n` sur `stderr` et n'empêche pas le fichier suivant.
- [ ] Je vérifie les retours à la ligne demandés en mode plusieurs fichiers.

### Ma méthode et le C

- [ ] Je sais expliquer `&map`, `map->`, `&size` et `*size`.
- [ ] Je me rappelle que `valid` vaut `0`.
- [ ] Je distingue `length`, `capacity`, `\n` et `\0`.
- [ ] Je conserve chaque ligne avec `map.lines[i] = line`, puis je remets `line` et `capacity` à zéro.
- [ ] Je vérifie les échecs de lecture, d'ouverture et d'allocation avant d'utiliser les données.
- [ ] Je protège les nombres avant une conversion ou un calcul qui peut déborder.
- [ ] Je remets la colonne à zéro à chaque nouvelle ligne.
- [ ] Je sais pourquoi `currentx = -1` et `break` font repartir en `(0, 0)`.
- [ ] Je diminue la taille après le parcours final sans succès.
- [ ] Je cherche avant de remplacer les cases.
- [ ] Chaque buffer alloué est libéré une fois, sur succès comme sur erreur.
- [ ] Je libère les lignes avant leur tableau, et je ferme chaque fichier ouvert.
- [ ] Je compile le bon fichier avec les avertissements et je vérifie la déclaration de `getline`.
- [ ] Je teste au minimum : une case vide, un obstacle, une égalité, un rectangle, une carte invalide et plusieurs fichiers.

## 17. Exercices courts — sans regarder les corrections

**1. Structure et adresse.** Complète les trois blancs :

```c
static void changer(t_map *m)
{
    m___width = 7;
}

t_map map;
ft_init_map(&map);
changer(___map);
/* Lire ensuite la largeur : map___width */
```

**2. Valeur pointée.** Après ce code, combien vaut `taille` ? Que changerait
l'écriture `*p--` à la place de `(*p)--` ?

```c
int taille = 2;
int *p = &taille;
(*p)++;
(*p)--;
```

**3. Lecture.** `getline` lit `"..o..\n"` et annonce `capacity = 120`.
Donne `length`, la largeur, l'indice du `\n` et l'indice du `\0`.
Combien de caractères `ft_is_right_char` doit-elle examiner ?

**4. Deux boucles.** Écris dans l'ordre les couples `(i, j)` visités pour
`size = 2`. Quelles cases seraient oubliées si `j = 0` était placé seulement
avant la boucle extérieure ?

**5. Redémarrage.** Un carré vient d'être trouvé. Après `currentx = -1`,
`break`, puis le code qui suit la boucle intérieure, quelle est la valeur
de `currentx` ? Quelle valeur reçoit `currenty` au prochain tour ?

**6. `continue`.** Ce code progresse-t-il jusqu'à la fin ? Explique pourquoi.

```c
int i = 0;
while (i < 3)
{
    if (i == 1)
        continue;
    i++;
}
```

**7. Validations.** Avec l'en-tête `1 . o x\n`, indique si chacun de ces
contenus est valide, et pourquoi :

```text
A : ".\n"
B : "x\n"
C : "\n"
D : ".."
E : "o\n"
F : "..\n..\n"
```

**8. Recherche.** Donne `size`, `lastx`, `lasty` à la fin de la recherche,
puis la sortie de cette carte :

```text
3 . o x
....
..o.
....
```

**9. Mémoire.** Tu viens d'exécuter `map.lines[0] = line;`.
Faut-il exécuter `free(line)` immédiatement ? Quelles instructions ton code
utilise-t-il avant la lecture suivante, et qui libérera ce buffer ?

**10. Aucun carré vide.** Une carte valide ne contient que des obstacles.
Quelles sont les valeurs finales de `size`, `lastx` et `lasty` ? Pourquoi
`ft_remplace` ne lit-elle pas la case `[-1][-1]` ?

**11. Limites et retour.** Dans une carte de quatre lignes et cinq colonnes,
un carré de taille `2` partant de `(2, 3)` tient-il ? Si une de ses cases
est un obstacle, que fait `return (error)` dans `ft_square` : quitter une
boucle, quitter la fonction, ou arrêter tout le programme ?

Corrections à ouvrir après avoir essayé :
[Corrections_revision_BSQ.md](./Corrections_revision_BSQ.md).
