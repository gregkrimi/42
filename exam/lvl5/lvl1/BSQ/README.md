# BSQ — construire le programme pas à pas en C

Pour suivre ta méthode de `BSQ/Train/bsq2.c`, utilise le
[guide pas à pas basé sur `bsq2.c`](./Guide_pas_a_pas_bsq2.md) : un carré,
une taille sur toute la carte, puis les tailles successives, avec vérification
après chaque étape.

Ce guide part d’un fichier `bsq.c` vide et arrive progressivement à un
programme complet. Il suit le sujet fourni dans
[`subject(1).txt`](./subject(1).txt), pas une version voisine de BSQ trouvée
ailleurs.

L’objectif est de pouvoir s’arrêter après n’importe quelle étape, compiler,
faire les tests indiqués, puis reprendre sans devoir inventer une transition.
Les affichages marqués **temporaires** servent uniquement de points de
contrôle : le guide indique précisément quand les retirer.

> Le sujet est en **C** : les fichiers attendus sont `*.c` et `*.h`. Les
> exemples C++ comme `std::ifstream` ou `std::string` ne s’appliquent donc pas
> ici. Nous utiliserons `FILE *`, `fopen`, `getline`, `malloc` et `free`.

Le guide garde tout dans un unique fichier `bsq.c`. La mention `*.c *.h` dans
« Expected files » autorise plusieurs fichiers C et des en-têtes si on souhaite
découper le projet ; elle n’oblige pas à créer un `.h` pour cette version en un
seul fichier.

## Le contrat du sujet, avant de coder

Une carte commence par un en-tête, puis par ses cases :

```text
4 . o x
....
.o..
....
....
```

L’en-tête signifie ici :

| Information | Valeur | Rôle |
|---|---:|---|
| nombre de lignes | `4` | il doit y avoir exactement quatre lignes de carte |
| caractère vide | `.` | une case disponible |
| caractère obstacle | `o` | une case interdite |
| caractère plein | `x` | le caractère qui dessinera le carré trouvé |

Le programme doit trouver le plus grand carré ne contenant que des cases
vides, remplacer ses cases par le caractère plein, puis écrire la carte sur
`stdout`. Il ne faut créer **aucun fichier de sortie** : le sujet demande un
affichage dans la sortie standard.

En cas d’égalité, il faut garder le carré le plus proche du haut, puis le plus
à gauche. En cas de carte invalide, il faut écrire exactement :

```text
map error
```

sur `stderr`, avec un retour à la ligne, puis continuer avec le fichier
suivant s’il existe.

Le sujet autorise uniquement :

```text
malloc, calloc, realloc, free, fopen, fclose, getline, fscanf,
fputs, fprintf, stderr, stdout, stdin, errno
```

Le programme final de ce guide n’utilise qu’un sous-ensemble de cette liste.
Il n’utilise notamment ni `printf`, ni `strlen`, ni `atoi`, ni `memcpy`.
Le `printf` visible dans les commandes de test est la commande du shell : il
ne fait pas partie du programme rendu.

## Comment lire les étapes

À chaque étape :

- les blocs « à ajouter » sont du code nouveau ;
- les blocs « à remplacer » doivent remplacer la fonction temporaire portant
  le même nom ;
- toutes les fonctions sont placées avant `main`, sauf indication contraire ;
- le fichier est recompilé avant de poursuivre.

La commande de compilation restera :

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

`-Wall -Wextra` active beaucoup d’avertissements utiles et `-Werror` transforme
chaque avertissement en erreur. Une compilation réussie ne doit rien afficher.

---

# Étape 1 — Créer le tout premier `main`

## 1. Ce qu’on cherche à faire

Créer un programme C minimal qui démarre, reçoit ses arguments et se termine
proprement. Nous ne traitons encore ni fichier ni carte.

## 2. Pourquoi on le fait maintenant

`main` est le point d’entrée du programme. Commencer par lui permet de vérifier
immédiatement que le fichier porte le bon nom, que le compilateur fonctionne et
que l’exécutable peut être lancé.

Il faut déjà comprendre les trois lancements prévus par le sujet :

| Commande | Valeur de `argc` | Ce que le programme fera plus tard |
|---|---:|---|
| `./bsq` | `1` | lire une carte sur `stdin` |
| `./bsq carte.txt` | `2` | traiter `argv[1]` |
| `./bsq a.txt b.txt` | `3` | traiter `argv[1]`, puis `argv[2]` |

Il ne faut donc surtout pas écrire `if (argc != 2)`. Plusieurs fichiers sont
autorisés et l’absence de fichier signifie « lire l’entrée standard ».

## 3. Le petit morceau de code à ajouter

Dans le fichier `bsq.c` vide, écrire :

```c
#include <stdio.h>

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    return (0);
}
```

## 4. Explication ligne par ligne

- `#include <stdio.h>` rendra disponibles les outils d’entrée/sortie comme
  `FILE`, `stdin`, `stdout`, `stderr`, `fopen` et `fputs`. Nous ne les appelons
  pas encore, mais ils arriveront dès l’étape suivante.
- `int main(...)` déclare la fonction par laquelle le système commence
  l’exécution. Son résultat entier est le code de fin du programme.
- `argc` signifie *argument count* : c’est le nombre d’éléments du tableau
  d’arguments, **nom du programme compris**.
- `argv` signifie *argument vector*. Chaque argument est une chaîne C, donc un
  `char *`. Un tableau de `char *` est reçu sous la forme `char **argv`.
- `argv[0]` contient normalement le nom utilisé pour lancer le programme.
  `argv[1]` est le premier chemin éventuel, puis `argv[2]`, etc.
- Une chaîne C est une suite de `char` terminée par l’octet spécial `\0`.
- `(void)argc;` et `(void)argv;` disent au compilateur : « ces paramètres sont
  volontairement inutilisés pour l’instant ». Sans cela, `-Wextra` pourrait
  signaler un avertissement.
- `return (0);` termine `main`. Le sujet ne fixe pas de code de retour
  particulier ; `0` convient ici.

Une représentation simplifiée de `argv` pour `./bsq a.txt b.txt` est :

```text
argv
 |
 +--> argv[0] --> "./bsq\0"
 +--> argv[1] --> "a.txt\0"
 +--> argv[2] --> "b.txt\0"
 +--> argv[3] --> NULL
```

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

## 6. Quelques tests très rapides

```bash
./bsq
```

```text
Résultat attendu : aucun affichage, puis retour immédiat au terminal.
```

```bash
./bsq fichier
```

```text
Résultat attendu : aucun affichage. Le fichier n’est pas encore ouvert.
```

```bash
./bsq fichier arg1 arg2
```

```text
Résultat attendu : aucun affichage. Les arguments sont encore ignorés.
```

## 7. Résultat attendu

La compilation réussit et les trois commandes se terminent sans planter. À ce
checkpoint, le silence du programme est normal.

## 8. Erreurs fréquentes

- Écrire `void main` : en C portable, `main` renvoie un `int`.
- Croire que `argc == 0` sans argument : `argv[0]` existe, donc `argc == 1`.
- Écrire `char *argv` : cela ne représenterait qu’une chaîne, pas un tableau de
  chaînes.
- Rejeter `argc != 2` : cela contredirait les modes `stdin` et plusieurs
  fichiers du sujet.
- Oublier les deux lignes `(void)...` alors que les paramètres ne sont pas
  encore utilisés.

## 9. Validation avant l’étape suivante

Ne continuer que si `bsq` est créé sans avertissement et si les trois
lancements rendent la main. Nous allons maintenant donner un vrai rôle à
`argc` et `argv`.

---

# Étape 2 — Choisir l’entrée et ouvrir les fichiers

## 1. Ce qu’on cherche à faire

Gérer dès maintenant toutes les formes d’entrée imposées :

- sans chemin, utiliser `stdin` ;
- avec un ou plusieurs chemins, ouvrir chaque fichier ;
- signaler un échec d’ouverture avec `map error\n` sur `stderr` ;
- continuer après l’échec d’un fichier.

Le contenu de la carte n’est pas encore lu. Une petite fonction temporaire
confirmera seulement qu’un flux est disponible.

## 2. Pourquoi on le fait maintenant

Toutes les étapes suivantes liront un `FILE *`. En décidant maintenant d’où
vient ce flux, le reste du programme pourra traiter de la même manière `stdin`
et un fichier ouvert, sans dupliquer l’algorithme.

## 3. Le petit morceau de code à ajouter

Ajouter cette fonction **avant** `main` :

```c
static void solve_stream(FILE *stream)
{
    (void)stream;
    fputs("[flux ouvert]\n", stdout); /* affichage temporaire */
}
```

Puis remplacer entièrement `main` par :

```c
int main(int argc, char **argv)
{
    FILE *stream;
    int index;

    if (argc == 1)
    {
        solve_stream(stdin);
        return (0);
    }
    index = 1;
    while (index < argc)
    {
        stream = fopen(argv[index], "r");
        if (stream == NULL)
            fputs("map error\n", stderr);
        else
        {
            solve_stream(stream);
            fclose(stream);
        }
        index++;
    }
    return (0);
}
```

## 4. Explication ligne par ligne

- `static` limite le nom `solve_stream` à ce fichier source. Cela évite
  d’exporter une fonction interne dont aucun autre fichier n’a besoin.
- `void` signifie que `solve_stream` ne renvoie aucune valeur.
- `FILE *stream` est un pointeur vers un objet géré par la bibliothèque C. Cet
  objet mémorise l’état d’un flux : position de lecture, erreurs, buffer, etc.
- Le `(void)stream` est encore temporaire : la lecture commencera à l’étape 4.
- `fputs(chaine, flux)` écrit une chaîne sur le flux choisi. Contrairement à
  `printf`, `fputs` n’interprète pas de `%`.
- `stdout` est la sortie normale. `stderr` est la sortie réservée aux erreurs.
- `if (argc == 1)` reconnaît l’absence de chemin. `stdin` désigne alors
  l’entrée standard, que le terminal ou un pipe peut alimenter.
- Nous ne fermons pas `stdin` : le programme n’a pas lui-même ouvert ce flux.
- `index = 1` saute `argv[0]`, qui est le nom du programme.
- `while (index < argc)` parcourt tous les chemins, pas seulement `argv[1]`.
- `fopen(argv[index], "r")` demande l’ouverture en lecture (`r`). La fonction
  renvoie un `FILE *` en cas de succès et `NULL` en cas d’échec.
- En cas de `NULL`, le message est écrit sur `stderr`. Il n’y a ni `return` ni
  `break` : la boucle doit passer au fichier suivant.
- En cas de succès, le flux est traité, puis `fclose(stream)` libère les
  ressources associées au fichier.
- Il ne faut jamais appeler `fclose(NULL)` après un échec de `fopen`.
- `index++` ajoute `1` à l’index pour atteindre l’argument suivant.

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

## 6. Quelques tests très rapides

Sans argument, fournir une entrée vide pour éviter que le terminal attende :

```bash
./bsq < /dev/null
```

```text
Résultat attendu : [flux ouvert]
```

Créer un fichier qui existe, même vide, puis l’ouvrir :

```bash
printf '' > /tmp/bsq_existe
./bsq /tmp/bsq_existe
```

```text
Résultat attendu : [flux ouvert]
```

Essayer un chemin absent :

```bash
./bsq /tmp/bsq_fichier_qui_n_existe_pas
```

```text
Résultat attendu sur stderr : map error
```

Vérifier que la boucle continue :

```bash
./bsq /tmp/bsq_existe /tmp/bsq_absent /tmp/bsq_existe
```

```text
Résultat attendu : deux lignes [flux ouvert] sur stdout et une ligne
map error sur stderr. Le dernier fichier est bien traité malgré l’erreur.
```

## 7. Résultat attendu

Le programme distingue maintenant correctement `stdin`, un fichier, plusieurs
fichiers et un échec de `fopen`. Le contenu d’un fichier vide est encore
considéré comme « ouvert » ; il sera déclaré invalide dès que nous lirons
l’en-tête.

## 8. Erreurs fréquentes

- Utiliser le mode `"w"` : il viderait le fichier. Il faut le mode `"r"`.
- Faire `return` après le premier `map error` : les cartes suivantes ne seraient
  jamais traitées.
- Commencer à `index = 0` : le programme tenterait de lire son propre
  exécutable comme une carte.
- Afficher l’erreur sur `stdout` au lieu de `stderr`.
- Écrire `"map error"` sans `\n` ou avec une majuscule différente.
- Oublier `fclose` sur le chemin de succès.

## 9. Validation avant l’étape suivante

Ne poursuivre que si un chemin absent n’empêche pas le traitement du chemin
suivant. L’affichage `[flux ouvert]` est volontairement temporaire ; il sera
remplacé à l’étape 3.

---

# Étape 3 — Définir la carte, le carré et le nettoyage

## 1. Ce qu’on cherche à faire

Créer deux structures : une pour rassembler toutes les données d’une carte et
une pour mémoriser le meilleur carré. Ajouter immédiatement une initialisation
et une fonction capable de libérer une carte, même partiellement construite.

## 2. Pourquoi on le fait maintenant

La lecture va bientôt allouer de la mémoire ligne par ligne. Une erreur peut
arriver après zéro, une ou plusieurs allocations. Si le nettoyage est conçu
avant la lecture, chaque futur chemin d’erreur pourra revenir proprement à un
état vide.

## 3. Le petit morceau de code à ajouter

Ajouter `stdlib.h` aux inclusions :

```c
#include <stdio.h>
#include <stdlib.h>
```

Placer ensuite ces types et fonctions après les `#include`, avant
`solve_stream` :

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

typedef struct s_square
{
    int bottom_row;
    int right_column;
    int size;
} t_square;

static void init_map(t_map *map)
{
    map->line_count = 0;
    map->width = 0;
    map->empty = 0;
    map->obstacle = 0;
    map->full = 0;
    map->lines = NULL;
}

static void free_map(t_map *map)
{
    int row;

    if (map->lines != NULL)
    {
        row = 0;
        while (row < map->line_count && map->lines[row] != NULL)
        {
            free(map->lines[row]);
            row++;
        }
        free(map->lines);
    }
    init_map(map);
}
```

Remplacer provisoirement `solve_stream` par :

```c
static void solve_stream(FILE *stream)
{
    t_map map;

    (void)stream;
    init_map(&map);
    fprintf(stdout, "lignes=%d largeur=%d\n",
        map.line_count, map.width); /* affichage temporaire */
    free_map(&map);
}
```

## 4. Explication ligne par ligne

- `typedef struct s_map { ... } t_map;` définit une structure, puis donne au
  type complet le nom court `t_map`.
- `line_count` contiendra la hauteur annoncée par l’en-tête.
- `width` contiendra le nombre de cases par ligne.
- `empty`, `obstacle` et `full` mémorisent les trois symboles.
- `char **lines` pointera vers un tableau de lignes. `lines[row]` sera un
  `char *`, et `lines[row][column]` sera une case précise.
- `t_square` conserve le coin inférieur droit et la taille du meilleur carré.
  Ce choix deviendra naturel avec l’algorithme de l’étape 8.
- `t_map *map` est l’adresse d’une structure. Avec un pointeur de structure,
  `map->width` est une forme courte de `(*map).width`.
- `init_map` donne une valeur connue à chaque champ. La valeur `0` d’un `char`
  est l’octet nul ; elle ne représente encore aucun symbole de carte.
- `NULL` représente l’absence de pointeur valide.
- Dans `free_map`, le test protège l’accès au tableau lorsqu’il n’existe pas.
- `free(map->lines[row])` libérera chaque chaîne allouée.
- `free(map->lines)` libérera ensuite le tableau de pointeurs lui-même.
- Les lignes seront construites dans l’ordre. Comme `calloc` initialisera les
  autres pointeurs à `NULL`, la boucle s’arrête au premier emplacement pas
  encore construit. Elle ne parcourt donc pas inutilement toute une hauteur
  gigantesque annoncée par un fichier incomplet.
- Le dernier `init_map(map)` empêche de conserver des adresses devenues
  invalides après leur libération.
- `&map` dans `solve_stream` signifie « adresse de la variable `map` ».
- `fprintf` fonctionne comme un affichage formaté. `%d` est remplacé par un
  `int`. Il est autorisé par le sujet, mais cet affichage de diagnostic sera
  supprimé.

À ce stade, aucune mémoire dynamique n’est encore allouée. Appeler
`free_map(&map)` juste après `init_map(&map)` vérifie précisément que le cas
« rien à libérer » est sûr.

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

## 6. Quelques tests très rapides

```bash
./bsq < /dev/null
```

```text
Résultat attendu : lignes=0 largeur=0
```

```bash
./bsq /tmp/bsq_existe
```

```text
Résultat attendu : lignes=0 largeur=0
```

```bash
./bsq /tmp/bsq_absent /tmp/bsq_existe
```

```text
Résultat attendu : map error sur stderr, puis lignes=0 largeur=0 sur stdout.
Aucun crash ne doit se produire pendant free_map.
```

## 7. Résultat attendu

Les données ont maintenant une place précise et le nettoyage d’une structure
vide fonctionne. Le compilateur confirme également que `t_map`, `t_square`,
les pointeurs et l’opérateur `->` sont utilisés correctement.

## 8. Erreurs fréquentes

- Libérer `map->lines` avant ses lignes : leurs adresses seraient perdues.
- Utiliser `map.width` dans une fonction recevant `t_map *map` : il faut
  `map->width`.
- Oublier d’initialiser `lines` à `NULL` avant un éventuel nettoyage.
- Confondre `char *` (une ligne) et `char **` (un tableau de lignes).
- Appeler `free` deux fois sans remettre les pointeurs dans un état connu.
- Retirer déjà `t_square` parce qu’il n’est pas utilisé : un type déclaré mais
  inutilisé ne déclenche pas d’avertissement et il servira bientôt.

## 9. Validation avant l’étape suivante

Ne continuer que si `init_map` suivi de `free_map` ne plante dans aucun mode
d’entrée. À l’étape suivante, `solve_stream` utilisera enfin son paramètre et
lira la première ligne.

---

# Étape 4 — Lire une première ligne avec `getline`

## 1. Ce qu’on cherche à faire

Lire seulement la première ligne du flux, sans encore essayer de la
comprendre. Nous voulons observer exactement ce que `getline` renvoie et
apprendre à gérer son buffer.

## 2. Pourquoi on le fait maintenant

Mélanger dès le départ lecture, analyse de l’en-tête, allocations et validation
de la carte rendrait les erreurs difficiles à localiser. Ce checkpoint vérifie
une seule responsabilité : « puis-je obtenir une ligne complète depuis le
`FILE *` choisi à l’étape 2 ? »

## 3. Le petit morceau de code à ajouter

Ajouter cette définition **à la toute première ligne du fichier**, avant tous
les `#include`, puis ajouter `sys/types.h` :

```c
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
```

Ajouter cette première version volontairement incomplète de `read_map` après
`free_map` :

```c
static int read_map(FILE *stream, t_map *map)
{
    char *line;
    size_t capacity;
    ssize_t length;

    init_map(map);
    line = NULL;
    capacity = 0;
    length = getline(&line, &capacity, stream);
    if (length == -1)
    {
        free(line);
        return (0);
    }
    fprintf(stdout, "longueur=%zd\n", length); /* temporaire */
    fputs(line, stdout);                         /* temporaire */
    fputs("<-- fin temporaire\n", stdout);      /* temporaire */
    free(line);
    return (1);
}
```

Remplacer `solve_stream` par :

```c
static void solve_stream(FILE *stream)
{
    t_map map;

    if (!read_map(stream, &map))
    {
        fputs("map error\n", stderr);
        return;
    }
    free_map(&map);
}
```

## 4. Explication ligne par ligne

- `getline` appartient à POSIX. La macro `_POSIX_C_SOURCE 200809L`, placée
  avant les en-têtes, demande à la bibliothèque d’exposer sa déclaration.
- `<sys/types.h>` fournit notamment le type `ssize_t` dans cet environnement.
- `char *line` sera le pointeur vers le buffer contenant la ligne lue.
- `size_t capacity` est un entier non signé capable de représenter une taille
  en mémoire. `getline` y note la capacité actuelle du buffer.
- `ssize_t length` est une taille **signée**. Elle peut donc contenir une
  longueur positive ou la valeur spéciale `-1`.
- `line = NULL` et `capacity = 0` demandent à `getline` d’allouer elle-même un
  buffer assez grand.
- `&line` a le type `char **` : `getline` doit pouvoir modifier le pointeur
  `line` si elle alloue ou agrandit le buffer.
- `&capacity` lui permet également de mettre à jour la capacité.
- `stream` est le fichier ouvert ou `stdin` ; la fonction de lecture n’a pas
  besoin de connaître son origine.
- Si `getline` atteint la fin avant de lire le moindre octet, elle renvoie
  `-1`. Un fichier totalement vide passe donc dans le chemin d’erreur.
- Si un retour à la ligne a été lu, il est **inclus** dans `line` et compté
  dans `length`.
- Même en cas d’échec, `free(line)` est sûr : `line` vaut soit `NULL`, soit une
  adresse que `getline` a pu allouer.
- `%zd` est le format adapté à une valeur de type `ssize_t`.
- Les trois affichages sont des instruments temporaires pour voir la donnée
  brute. Ils disparaîtront à l’étape 5.
- `!read_map(...)` signifie « `read_map` a renvoyé zéro ». En C, `!0` vaut vrai
  et `!1` vaut faux.

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

Si le compilateur annonce une « implicit declaration of function `getline` »,
vérifier que `_POSIX_C_SOURCE` est réellement avant **tous** les `#include`.

## 6. Quelques tests très rapides

Lire un en-tête terminé par `\n` :

```bash
printf '1 . o x\n' | ./bsq
```

```text
Résultat attendu :
longueur=8
1 . o x
<-- fin temporaire
```

Lire une ligne qui ne se termine pas par `\n` :

```bash
printf '1 . o x' | ./bsq
```

```text
Résultat attendu : longueur=7, puis le marqueur est collé après le x.
Ce cas est lu, mais pas encore déclaré invalide.
```

Tester une entrée vide :

```bash
./bsq < /dev/null
```

```text
Résultat attendu sur stderr : map error
```

Tester que seule la première ligne est lue :

```bash
printf '2 . o x\n....\n....\n' | ./bsq
```

```text
Résultat attendu : seul l’en-tête apparaît dans le diagnostic temporaire.
Les deux lignes de carte ne sont pas encore consommées.
```

## 7. Résultat attendu

Un fichier vide est désormais détecté et une première ligne non vide est lue,
quelle que soit sa longueur. Le test sans `\n` montre volontairement la
différence entre « réussir une lecture » et « valider le format ».

## 8. Erreurs fréquentes

- Déclarer `char line[1000]` : le sujet ne fixe aucune largeur maximale.
- Passer `line` au lieu de `&line` à `getline`.
- Utiliser un `size_t` pour le résultat : ce type ne peut pas représenter `-1`.
- Croire que `getline` retire le `\n` ; elle le conserve lorsqu’il existe.
- Oublier `free(line)` : le buffer appartient au programme après l’appel.
- Placer `_POSIX_C_SOURCE` après un `#include`, trop tard pour agir.
- Utiliser la fonction interdite `gets` ou une taille arbitraire avec `fgets`.

## 9. Validation avant l’étape suivante

Ne continuer que si les longueurs `8` et `7` sont observées dans les deux
premiers tests et si l’entrée vide produit `map error`. Nous allons maintenant
valider seulement le nombre placé au début de l’en-tête.

---

# Étape 5 — Lire le nombre de lignes sans `atoi`

## 1. Ce qu’on cherche à faire

Transformer les chiffres placés au début de l’en-tête en un `int` strictement
positif, sans fonction interdite et sans débordement d’entier. Nous vérifierons
aussi que l’en-tête finit par un retour à la ligne.

## 2. Pourquoi on le fait maintenant

Le nombre de lignes détermine la taille du futur tableau de pointeurs. Il faut
donc le valider avant toute allocation. En isolant ce calcul, l’étape suivante
pourra se concentrer sur les trois symboles.

## 3. Le petit morceau de code à ajouter

Ajouter `limits.h`, qui fournit `INT_MAX` :

```c
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
```

Ajouter cette fonction avant `read_map` :

```c
static int parse_line_count(const char *line, ssize_t end,
    ssize_t *index, int *value)
{
    int number;
    int digit;

    *index = 0;
    if (*index >= end || line[*index] < '0' || line[*index] > '9')
        return (0);
    number = 0;
    while (*index < end && line[*index] >= '0' && line[*index] <= '9')
    {
        digit = line[*index] - '0';
        if (number > (INT_MAX - digit) / 10)
            return (0);
        number = number * 10 + digit;
        (*index)++;
    }
    if (number <= 0)
        return (0);
    *value = number;
    return (1);
}
```

Puis remplacer la version temporaire de `read_map` par :

```c
static int read_map(FILE *stream, t_map *map)
{
    char *line;
    size_t capacity;
    ssize_t length;
    ssize_t index;

    init_map(map);
    line = NULL;
    capacity = 0;
    length = getline(&line, &capacity, stream);
    if (length == -1 || length <= 0 || line[length - 1] != '\n'
        || !parse_line_count(line, length - 1, &index, &map->line_count))
    {
        free(line);
        free_map(map);
        return (0);
    }
    fprintf(stdout, "nombre=%d prochain_index=%zd\n",
        map->line_count, index); /* temporaire */
    free(line);
    return (1);
}
```

## 4. Explication ligne par ligne

- `const char *line` promet que `parse_line_count` ne modifiera pas la chaîne.
- `end` est l’index du `\n`, donc la première position à ne pas analyser comme
  un chiffre.
- `ssize_t *index` permet à la fonction de renvoyer la position située juste
  après le nombre. Le parseur des symboles reprendra à cet endroit.
- `int *value` permet de renvoyer le nombre validé.
- Le premier `if` exige au moins un chiffre. Il refuse notamment une ligne
  vide, un signe `-` ou un espace avant le nombre.
- `line[*index] - '0'` convertit le caractère `'7'` en l’entier `7`. Les codes
  des chiffres sont consécutifs dans l’encodage utilisé par C.
- La formule `(INT_MAX - digit) / 10` calcule la plus grande ancienne valeur
  encore sûre. Le test se fait **avant** `number * 10 + digit`, donc le
  débordement n’a jamais lieu.
- `(*index)++` incrémente la valeur pointée. Les parenthèses sont nécessaires :
  nous voulons avancer l’index, pas le pointeur `index` lui-même.
- `number <= 0` refuse `0`, `00` et toute autre écriture dont la valeur est
  nulle. Le sujet exige au moins une ligne.
- Dans `read_map`, `line[length - 1] != '\n'` refuse maintenant un en-tête sans
  retour final.
- `length - 1` désigne l’index de ce retour à la ligne.
- L’opérateur `||` signifie « ou ». Grâce à son évaluation de gauche à droite,
  `line[length - 1]` n’est évalué que si `length` est positif.
- L’affichage temporaire montre à la fois la valeur et l’endroit où l’analyse
  des symboles devra continuer.

À cette étape, le texte placé après le nombre n’est volontairement **pas**
encore validé. Par exemple `2 nimportequoi\n` permet seulement de confirmer que
le nombre `2` a été lu.

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

## 6. Quelques tests très rapides

```bash
printf '12 . o x\n' | ./bsq
```

```text
Résultat attendu : nombre=12 prochain_index=2
```

```bash
printf '0 . o x\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

```bash
printf -- '-2 . o x\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error, car le premier caractère n’est pas
un chiffre.
```

```bash
printf '2147483648 . o x\n' | ./bsq
```

```text
Résultat attendu sur une machine où INT_MAX vaut 2147483647 : map error,
sans comportement indéfini dû à un débordement.
```

```bash
printf '2 nimportequoi\n' | ./bsq
```

```text
Résultat attendu à ce checkpoint seulement : nombre=2 prochain_index=1.
Le reste sera refusé à l’étape suivante.
```

```bash
printf '2 . o x' | ./bsq
```

```text
Résultat attendu sur stderr : map error, car le \n final manque.
```

## 7. Résultat attendu

Le programme sait maintenant reconnaître un entier strictement positif et
refuser proprement les valeurs trop grandes. Aucune allocation proportionnelle
à un nombre non validé n’a encore lieu.

## 8. Erreurs fréquentes

- Utiliser `atoi`, qui n’est pas dans la liste autorisée et ne signale pas
  proprement un dépassement.
- Tester le dépassement après la multiplication : il est alors déjà trop tard.
- Accepter `0` alors qu’une carte doit contenir au moins une ligne.
- Autoriser `+3` ou `-3` sans que le format du sujet ne le prévoie.
- Oublier d’avancer `*index`, ce qui créerait une boucle infinie.
- Comparer `number * 10 + digit > INT_MAX` : le calcul peut déborder avant la
  comparaison.

## 9. Validation avant l’étape suivante

Ne poursuivre que si `12`, `0`, le nombre trop grand et l’en-tête sans `\n`
donnent chacun le résultat indiqué. Nous allons maintenant remplacer le
diagnostic par une validation complète des quatre champs de l’en-tête.

---

# Étape 6 — Valider entièrement l’en-tête

## 1. Ce qu’on cherche à faire

Récupérer les trois caractères `empty`, `obstacle` et `full`, puis vérifier :

- qu’ils sont présents ;
- qu’ils sont affichables ;
- qu’ils sont tous différents ;
- que la ligne ne contient aucune donnée supplémentaire ;
- que les quatre informations sont séparées conformément au format.

## 2. Pourquoi on le fait maintenant

Chaque case de la carte sera validée à partir de `empty` et `obstacle`, et le
résultat sera dessiné avec `full`. Ces valeurs doivent donc être fiables avant
de lire la moindre case.

Le sujet combine deux règles importantes : les champs sont séparés par un
espace, mais les symboles peuvent être **n’importe quels caractères
affichables**, y compris des nombres et l’espace lui-même. Pour rendre les deux
règles non ambiguës, ce guide utilise la disposition exacte suivante :

```text
nombre␠empty␠obstacle␠full\n
```

Chaque `␠` représenté comme séparateur occupe exactement un octet. Un symbole
qui vaut lui-même l’espace occupe son propre emplacement entre deux
séparateurs. Par exemple, avec l’espace comme caractère vide :

```text
1␠␠␠o␠x\n
```

Il y a visuellement trois espaces consécutifs après `1` : séparateur, symbole
vide, séparateur.

## 3. Le petit morceau de code à ajouter

Ajouter ces deux fonctions entre `parse_line_count` et `read_map` :

```c
static int is_printable_character(char character)
{
    return (character >= 32 && character <= 126);
}

static int parse_header(const char *line, ssize_t length, t_map *map)
{
    ssize_t index;
    int line_count;
    char empty;
    char obstacle;
    char full;

    if (length <= 0 || line[length - 1] != '\n')
        return (0);
    if (!parse_line_count(line, length - 1, &index, &line_count))
        return (0);
    if (length - index != 7)
        return (0);
    if (line[index] != ' ' || line[index + 2] != ' '
        || line[index + 4] != ' ')
        return (0);
    empty = line[index + 1];
    obstacle = line[index + 3];
    full = line[index + 5];
    if (!is_printable_character(empty)
        || !is_printable_character(obstacle)
        || !is_printable_character(full))
        return (0);
    if (empty == obstacle || empty == full || obstacle == full)
        return (0);
    map->line_count = line_count;
    map->empty = empty;
    map->obstacle = obstacle;
    map->full = full;
    return (1);
}
```

Remplacer encore une fois `read_map` par ce checkpoint « en-tête seulement » :

```c
static int read_map(FILE *stream, t_map *map)
{
    char *line;
    size_t capacity;
    ssize_t length;

    init_map(map);
    line = NULL;
    capacity = 0;
    length = getline(&line, &capacity, stream);
    if (length == -1 || !parse_header(line, length, map))
    {
        free(line);
        free_map(map);
        return (0);
    }
    fprintf(stdout, "lignes=%d vide=%d obstacle=%d plein=%d\n",
        map->line_count, (int)map->empty, (int)map->obstacle,
        (int)map->full); /* affichage temporaire */
    free(line);
    return (1);
}
```

## 4. Explication ligne par ligne

- Les caractères ASCII affichables vont de `32` (espace) à `126` (`~`) inclus.
  Le sujet n’autorise pas la fonction `isprint`, donc le test est écrit à la
  main.
- `parse_header` travaille d’abord dans des variables locales. La structure
  n’est remplie qu’après **toutes** les validations ; une erreur ne laisse donc
  pas un en-tête à moitié accepté.
- `parse_line_count(..., length - 1, ...)` lit les chiffres jusqu’avant le
  retour à la ligne et laisse `index` au premier séparateur.
- Après le nombre, il doit rester exactement sept octets : trois séparateurs,
  trois symboles et `\n`. C’est le sens de `length - index != 7`.
- Les positions `index`, `index + 2` et `index + 4` doivent être les trois
  espaces séparateurs.
- Les positions intermédiaires `+1`, `+3` et `+5` sont les symboles. Elles
  peuvent elles-mêmes contenir l’espace ASCII `32`.
- Le dernier octet est forcément le `\n` déjà vérifié, car `index + 6` vaut
  `length - 1`.
- Les trois appels à `is_printable_character` refusent notamment `\t`, `\n` et
  les caractères de contrôle.
- Les trois comparaisons d’égalité couvrent chaque paire possible.
- Les conversions `(int)map->empty` du diagnostic montrent le code numérique
  du caractère. C’est particulièrement utile lorsque le symbole vaut un
  espace, qui serait invisible entre des guillemets.

À ce checkpoint, `read_map` valide l’en-tête mais ne vérifie pas encore que les
lignes annoncées existent. Ce sera l’unique responsabilité de l’étape 7.

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

## 6. Quelques tests très rapides

En-tête habituel :

```bash
printf '1 . o x\n' | ./bsq
```

```text
Résultat attendu : lignes=1 vide=46 obstacle=111 plein=120
```

Symboles numériques :

```bash
printf '2 0 1 2\n' | ./bsq
```

```text
Résultat attendu : lignes=2 vide=48 obstacle=49 plein=50
```

L’espace comme caractère vide :

```bash
printf '1   o x\n' | ./bsq
```

```text
Résultat attendu : lignes=1 vide=32 obstacle=111 plein=120
```

Symbole manquant :

```bash
printf '1 . o\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Deux symboles identiques :

```bash
printf '1 . . x\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Donnée supplémentaire :

```bash
printf '1 . o x extra\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Caractère de contrôle utilisé comme symbole obstacle :

```bash
printf '1 . \t x\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

## 7. Résultat attendu

Les quatre informations de l’en-tête sont maintenant entièrement validées et
stockées. Les nombres et l’espace fonctionnent comme symboles, et aucun texte
superflu n’est accepté.

## 8. Erreurs fréquentes

- Utiliser `%s` ou `fscanf` pour un symbole qui peut être un espace : les
  conversions usuelles sautent les espaces et perdent l’information.
- Définir « affichable » comme `character > 32`, ce qui exclurait l’espace
  pourtant imprimable.
- Oublier de comparer une des trois paires de symboles.
- Accepter une information après `full`.
- Remplir `map` avant la fin des contrôles et laisser un état partiel en cas
  d’erreur.
- Confondre le code ASCII `48` avec le nombre de lignes : ici il représente le
  caractère `'0'`.
- Accepter plusieurs séparateurs indistinguables sans définir comment encoder
  un symbole espace.

## 9. Validation avant l’étape suivante

Ne continuer que si les sept tests donnent exactement les diagnostics annoncés.
Supprimer mentalement l’idée qu’un en-tête valide suffit : à ce stade, un
fichier ne contenant que `1 . o x\n` est encore accepté temporairement. La
prochaine étape corrigera cela et retirera le dernier diagnostic d’en-tête.

---

# Étape 7 — Lire, valider et stocker toute la carte

## 1. Ce qu’on cherche à faire

Après l’en-tête, lire exactement le nombre de lignes annoncé. Pour chaque
ligne, vérifier toutes les conditions du sujet, puis en conserver une copie en
mémoire. À la fin de ce checkpoint, une carte valide sera simplement
réaffichée sans être encore transformée.

Les contrôles à ajouter sont :

1. chaque ligne annoncée existe ;
2. chaque ligne finit par `\n` ;
3. la première ligne contient au moins une case ;
4. toutes les lignes ont la même largeur ;
5. chaque case vaut seulement `empty` ou `obstacle` ;
6. aucune ligne ni donnée ne suit les lignes annoncées.

## 2. Pourquoi on le fait maintenant

L’algorithme doit pouvoir supposer que la carte est un rectangle non vide. Si
la lecture et la recherche étaient mélangées, chaque accès devrait se demander
si une ligne est trop courte ou si un caractère est invalide. En terminant la
validation maintenant, l’étape 8 pourra se concentrer uniquement sur les
carrés.

## 3. Le petit morceau de code à ajouter

Ajouter cette fonction avant `read_map` :

```c
static int store_row(t_map *map, const char *line, ssize_t length, int row)
{
    int width;
    int column;

    if (length <= 1 || line[length - 1] != '\n')
        return (0);
    if (length - 1 > INT_MAX)
        return (0);
    width = (int)(length - 1);
    if (row == 0)
        map->width = width;
    else if (width != map->width)
        return (0);
    column = 0;
    while (column < map->width)
    {
        if (line[column] != map->empty
            && line[column] != map->obstacle)
            return (0);
        column++;
    }
    map->lines[row] = malloc((size_t)map->width + 1);
    if (map->lines[row] == NULL)
        return (0);
    column = 0;
    while (column < map->width)
    {
        map->lines[row][column] = line[column];
        column++;
    }
    map->lines[row][map->width] = '\0';
    return (1);
}
```

Remplacer la version incomplète de `read_map` par sa version définitive :

```c
static int read_map(FILE *stream, t_map *map)
{
    char *line;
    size_t capacity;
    ssize_t length;
    int row;

    init_map(map);
    line = NULL;
    capacity = 0;
    length = getline(&line, &capacity, stream);
    if (length == -1 || !parse_header(line, length, map))
        goto error;
    map->lines = calloc((size_t)map->line_count, sizeof(char *));
    if (map->lines == NULL)
        goto error;
    row = 0;
    while (row < map->line_count)
    {
        length = getline(&line, &capacity, stream);
        if (!store_row(map, line, length, row))
            goto error;
        row++;
    }
    if (getline(&line, &capacity, stream) != -1)
        goto error;
    free(line);
    return (1);
error:
    free(line);
    free_map(map);
    return (0);
}
```

Ajouter ensuite la fonction d’affichage, après `read_map` :

```c
static void print_map(const t_map *map)
{
    int row;

    row = 0;
    while (row < map->line_count)
    {
        fputs(map->lines[row], stdout);
        fputs("\n", stdout);
        row++;
    }
}
```

Enfin, remplacer `solve_stream` par ce checkpoint :

```c
static void solve_stream(FILE *stream)
{
    t_map map;

    if (!read_map(stream, &map))
    {
        fputs("map error\n", stderr);
        return;
    }
    print_map(&map); /* recopie temporaire, sans résolution */
    free_map(&map);
}
```

## 4. Explication ligne par ligne

### La validation et la copie d’une ligne

- `store_row` reçoit la structure, le buffer de `getline`, sa longueur et le
  numéro de la ligne en cours.
- `length <= 1` refuse à la fois `-1` (ligne manquante) et `1` (ligne composée
  uniquement de `\n`). C’est ainsi que la largeur zéro est interdite.
- Grâce au `||`, `line[length - 1]` n’est consulté que si `length > 1`. Un
  résultat `-1` ne provoque donc aucun index négatif.
- `line[length - 1] != '\n'` refuse notamment la dernière ligne si le fichier
  s’arrête juste après sa dernière case.
- La largeur vaut `length - 1`, car nous excluons le `\n`.
- `width` est stocké dans un `int`. Le test avec `INT_MAX` protège la conversion
  explicite `(int)(length - 1)`.
- La première ligne fixe `map->width`. Chaque ligne suivante doit avoir
  exactement la même valeur.
- L’opérateur `&&` signifie « et ». Une case est invalide seulement si elle
  n’est **ni** vide **ni** obstacle.
- Le caractère `full` est volontairement refusé dans l’entrée : le sujet dit
  que la carte d’origine est faite de cases vides et d’obstacles ; `full` sert
  à construire la sortie.
- `malloc((size_t)map->width + 1)` réserve une case de plus que la largeur.
  Cette case supplémentaire recevra `\0`.
- Le cast `(size_t)` transforme la largeur déjà validée en type de taille
  attendu par `malloc`.
- `malloc` ne remplit pas la mémoire. La seconde boucle copie donc chaque case
  une à une, sans employer `memcpy`, qui n’est pas autorisé.
- `map->lines[row][map->width] = '\0'` transforme la copie en chaîne C. Le
  retour `\n` d’origine n’est pas copié.

### L’allocation du tableau et la boucle de lecture

- `calloc(nombre, taille)` réserve un tableau et met tous ses octets à zéro.
  Ici, tous les futurs `char *` valent donc initialement `NULL`.
- Cette initialisation est essentielle en cas d’erreur partielle : les lignes
  étant remplies dans l’ordre, le premier pointeur `NULL` indique à `free_map`
  où s’arrêter. Les copies précédentes sont libérées, puis le tableau complet
  est libéré en une fois.
- La boucle appelle `getline` exactement `line_count` fois après l’en-tête.
  Une ligne manquante donne `-1`, que `store_row` refuse.
- `getline` réutilise le même buffer `line`. Elle peut le redimensionner et
  mettre à jour `capacity` si une ligne plus longue arrive.
- Après la boucle, un dernier appel à `getline` doit renvoyer `-1`. Toute autre
  valeur révèle une ligne, un retour à la ligne ou des octets supplémentaires.
- `goto error` saute directement au label `error:` de la même fonction. Il est
  utilisé ici pour réunir un unique chemin de nettoyage, pas pour créer une
  boucle cachée.
- Sur succès, le buffer temporaire de `getline` est libéré, mais les copies
  placées dans `map->lines` restent disponibles.
- Sur erreur, le buffer est libéré puis `free_map` détruit toutes les copies
  déjà réalisées et le tableau de pointeurs.

### L’affichage de contrôle

- `const t_map *map` promet que `print_map` ne modifie pas la carte.
- `fputs(map->lines[row], stdout)` s’arrête au `\0` ajouté par `store_row`.
- Un second `fputs` remet le `\n` qui n’a pas été copié. Toute carte affichée se
  termine donc bien par un retour à la ligne.
- Cet affichage n’est pas jetable : `print_map` sera aussi la fonction finale.
  Seule la recopie sans résolution est encore temporaire.

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

## 6. Quelques tests très rapides

Carte valide :

```bash
printf '2 . o x\n....\n.o..\n' | ./bsq
```

```text
Résultat attendu :
....
.o..

La carte est recopiée sans l’en-tête et sans encore remplacer de point.
```

Fichier vide :

```bash
./bsq < /dev/null
```

```text
Résultat attendu sur stderr : map error
```

En-tête valide, mais aucune ligne de carte :

```bash
printf '1 . o x\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Ligne sans aucune case :

```bash
printf '1 . o x\n\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Largeurs différentes :

```bash
printf '2 . o x\n....\n...\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Caractère non déclaré :

```bash
printf '1 . o x\n.a..\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Caractère plein déjà présent dans l’entrée :

```bash
printf '1 . o x\n.x..\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Pas assez de lignes :

```bash
printf '2 . o x\n....\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Une ligne en trop :

```bash
printf '1 . o x\n....\n....\n' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Dernière ligne sans retour final :

```bash
printf '1 . o x\n....' | ./bsq
```

```text
Résultat attendu sur stderr : map error
```

Symboles numériques :

```bash
printf '2 0 1 2\n0010\n0000\n' | ./bsq
```

```text
Résultat attendu :
0010
0000
```

L’espace comme case vide, contrôlé sous forme de codes décimaux :

```bash
printf '1   o x\n \n' | ./bsq | od -An -t u1
```

```text
Résultat attendu : 32 10, c’est-à-dire un espace puis un retour à la ligne.
```

## 7. Résultat attendu

Une entrée acceptée est maintenant garantie rectangulaire, non vide, terminée
par des retours à la ligne, composée exactement du nombre de lignes annoncé et
contenant seulement les deux symboles d’entrée. Elle est stockée dans des
chaînes terminées par `\0` puis recopiée à l’identique sur `stdout`.

## 8. Erreurs fréquentes

- Considérer `length` comme la largeur sans retirer le `\n`.
- Copier le `\n` dans la chaîne, puis en ajouter un second à l’affichage.
- Allouer seulement `width` octets et oublier la place du `\0`.
- Utiliser `malloc` pour le tableau de pointeurs sans initialiser les cases ; le
  nettoyage d’une lecture partielle lirait des adresses indéfinies.
- Vérifier seulement les lignes présentes et oublier le nombre annoncé.
- Ne pas faire l’appel supplémentaire à `getline`, ce qui accepterait des
  données en trop.
- Autoriser `full` dans la carte d’origine.
- Retourner directement à chaque erreur sans libérer le buffer et les lignes
  déjà allouées.
- Appeler `free_map` après succès avant `print_map` : l’affichage accéderait à
  de la mémoire libérée.

## 9. Validation avant l’étape suivante

Ne passer à l’algorithme que lorsque **tous** les tests invalides affichent une
seule ligne `map error` et que les trois cartes valides sont recopiées sans
modification. À partir de maintenant, une fonction recevant `t_map` peut se
fier à ses dimensions et à son contenu.

---

# Étape 8 — Calculer la position du plus grand carré

## 1. Ce qu’on cherche à faire

Parcourir la carte valide et mémoriser la taille ainsi que le coin inférieur
droit du plus grand carré vide. Nous ne modifierons pas encore la carte : un
diagnostic temporaire affichera les coordonnées trouvées.

Pour chaque case, nous calculerons :

> la taille du plus grand carré entièrement vide dont cette case est le coin
> inférieur droit.

## 2. Pourquoi on le fait maintenant

La lecture est complètement sécurisée : hauteur, largeur et caractères sont
connus. Nous pouvons donc appliquer l’algorithme sans mélanger recherche et
gestion des entrées invalides.

Une recherche naïve essaierait toutes les tailles depuis chaque case et
relirait souvent les mêmes zones. La programmation dynamique réutilise au
contraire trois résultats déjà calculés.

Pour une case vide, la règle est :

```text
obstacle                         -> valeur 0
vide sur ligne 0 ou colonne 0   -> valeur 1
autre case vide                 -> 1 + min(haut, gauche, diagonale)
```

Les voisins sont disposés ainsi :

```text
previous[column - 1] | previous[column]
       diagonale      |       haut
----------------------+-----------------
 current[column - 1] |   case actuelle
        gauche        |
```

## 3. Le petit morceau de code à ajouter

Ajouter ces fonctions après `read_map` et avant `print_map` :

```c
static int minimum_of_three(int first, int second, int third)
{
    int minimum;

    minimum = first;
    if (second < minimum)
        minimum = second;
    if (third < minimum)
        minimum = third;
    return (minimum);
}

static int find_biggest_square(const t_map *map, t_square *square)
{
    int *previous;
    int *current;
    int *temporary;
    int row;
    int column;

    previous = calloc((size_t)map->width, sizeof(int));
    current = calloc((size_t)map->width, sizeof(int));
    if (previous == NULL || current == NULL)
    {
        free(previous);
        free(current);
        return (0);
    }
    square->bottom_row = 0;
    square->right_column = 0;
    square->size = 0;
    row = 0;
    while (row < map->line_count)
    {
        column = 0;
        while (column < map->width)
        {
            if (map->lines[row][column] == map->obstacle)
                current[column] = 0;
            else if (row == 0 || column == 0)
                current[column] = 1;
            else
                current[column] = 1 + minimum_of_three(previous[column],
                        current[column - 1], previous[column - 1]);
            if (current[column] > square->size)
            {
                square->size = current[column];
                square->bottom_row = row;
                square->right_column = column;
            }
            column++;
        }
        temporary = previous;
        previous = current;
        current = temporary;
        row++;
    }
    free(previous);
    free(current);
    return (1);
}
```

Remplacer temporairement `solve_stream` par :

```c
static void solve_stream(FILE *stream)
{
    t_map map;
    t_square square;

    if (!read_map(stream, &map))
    {
        fputs("map error\n", stderr);
        return;
    }
    if (!find_biggest_square(&map, &square))
    {
        fputs("map error\n", stderr);
        free_map(&map);
        return;
    }
    fprintf(stdout, "taille=%d bas=%d droite=%d\n",
        square.size, square.bottom_row, square.right_column); /* temporaire */
    print_map(&map);
    free_map(&map);
}
```

## 4. Explication ligne par ligne

### Pourquoi le minimum des trois voisins ?

Pour agrandir un carré jusqu’à la case actuelle, il faut que les trois zones
voisines puissent toutes soutenir cet agrandissement. Si le haut autorise une
taille `3`, la gauche une taille `2` et la diagonale une taille `3`, la gauche
limite l’ensemble : la nouvelle valeur est `1 + min(3, 2, 3)`, donc `3`.

### Les tableaux de calcul

- `previous` représente les valeurs de la ligne précédente.
- `current` représente les valeurs de la ligne en cours de calcul.
- Chaque tableau contient `map->width` entiers. Il n’est pas nécessaire de
  conserver une matrice entière de `line_count × width` valeurs.
- `calloc` initialise les cases à zéro et peut renvoyer `NULL` si l’allocation
  échoue.
- Le test utilise `||` : si l’une des deux allocations échoue, les deux
  pointeurs sont passés à `free`. `free(NULL)` reste sûr.
- La fonction renvoie `0` pour signaler l’échec d’allocation à
  `solve_stream`, qui le traduit en `map error`.

### L’initialisation du meilleur carré

- La taille commence à `0`. C’est le bon résultat pour une carte faite
  uniquement d’obstacles.
- Les coordonnées commencent à `0` pour garder une structure définie même dans
  ce cas. `fill_square` ignorera les coordonnées lorsque la taille vaut zéro.
- Les indices de ligne et de colonne commencent à zéro : la première case est
  `(0, 0)`.

### La double boucle

- La boucle extérieure avance de haut en bas ; l’intérieure avance de gauche à
  droite.
- Un obstacle reçoit toujours la valeur `0` : aucun carré vide ne peut s’y
  terminer.
- Sur la première ligne ou la première colonne, une case vide vaut `1`. Il
  n’existe pas assez de voisins pour former un carré plus grand.
- Ailleurs, la formule lit le haut dans `previous[column]`, la gauche dans
  `current[column - 1]` et la diagonale dans `previous[column - 1]`.
- La comparaison est **strictement** `>` et non `>=`. Un carré de même taille
  trouvé plus tard ne remplace jamais le premier.
- Comme le parcours est ligne par ligne, le premier carré d’une taille donnée
  est le plus haut. Sur cette ligne, il est aussi le plus à gauche. Pour deux
  carrés de même taille, comparer les coins inférieurs droits revient bien à
  comparer les coins supérieurs gauches, car on soustrait la même taille.

### L’échange des pointeurs

- À la fin d’une ligne, `temporary = previous` sauvegarde le premier pointeur.
- `previous = current` fait de la ligne calculée la nouvelle ligne précédente.
- `current = temporary` récupère l’ancien tableau pour la ligne suivante.
- Il n’est pas nécessaire de remettre ce tableau à zéro : chaque
  `current[column]` est réécrit avant d’être utilisé, et la colonne zéro est
  toujours affectée avant les suivantes.
- Après la dernière ligne, les deux adresses existent toujours, simplement
  éventuellement échangées. Les deux appels à `free` libèrent chacune une
  fois.

### Petit calcul manuel

Pour cette carte :

```text
....
.o..
....
....
```

les valeurs deviennent :

```text
1 1 1 1
1 0 1 2
1 1 1 2
1 2 2 2
```

La première valeur maximale `2` apparaît en ligne `1`, colonne `3`. Les autres
`2` ne la remplacent pas : le carré correspondant est le plus haut.

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

## 6. Quelques tests très rapides

Une case vide :

```bash
printf '1 . o x\n.\n' | ./bsq
```

```text
Résultat attendu : taille=1 bas=0 droite=0, puis la ligne originale .
```

Uniquement des obstacles :

```bash
printf '2 . o x\nooo\nooo\n' | ./bsq
```

```text
Résultat attendu : taille=0 bas=0 droite=0, puis les deux lignes ooo.
```

Rectangle vide de trois lignes et quatre colonnes :

```bash
printf '3 . o x\n....\n....\n....\n' | ./bsq
```

```text
Résultat attendu : taille=3 bas=2 droite=2.
Deux carrés 3 × 3 existent ; celui des colonnes 0 à 2 est gardé.
```

Égalité gauche/droite :

```bash
printf '2 . o x\n..o..\n..o..\n' | ./bsq
```

```text
Résultat attendu : taille=2 bas=1 droite=1.
Le carré de gauche est mémorisé avant celui de droite.
```

Égalité entre un carré haut et des carrés plus bas :

```bash
printf '4 . o x\n....\n.o..\n....\n....\n' | ./bsq
```

```text
Résultat attendu : taille=2 bas=1 droite=3.
Le premier carré maximal, situé plus haut, reste sélectionné.
```

## 7. Résultat attendu

Le programme calcule maintenant correctement la taille et le coin inférieur
droit du carré choisi, y compris pour une carte sans aucune case vide et pour
les égalités. La carte affichée reste encore inchangée.

## 8. Erreurs fréquentes

- Prendre le maximum des trois voisins : un seul grand voisin ne garantit pas
  un carré complet.
- Confondre `previous[column]` (haut) et `previous[column - 1]` (diagonale).
- Accéder à `column - 1` lorsque `column == 0`. La branche de bord doit être
  testée avant la formule générale.
- Mettre à jour avec `>=`, ce qui choisirait un carré trouvé plus tard.
- Parcourir de bas en haut ou de droite à gauche sans adapter la règle
  d’égalité.
- Allouer une matrice d’entiers entière alors que deux lignes suffisent.
- Oublier de libérer un tableau lorsque l’autre allocation échoue.
- Effacer `current` au mauvais moment et détruire la valeur gauche déjà
  calculée.

## 9. Validation avant l’étape suivante

Ne continuer que si les cinq tailles et coordonnées sont exactes. Retenir la
signification d’une valeur dynamique : « plus grand carré vide qui **se
termine** ici ». L’étape suivante convertira ces coordonnées en zone à remplir.

---

# Étape 9 — Remplir le carré et afficher la transformation

## 1. Ce qu’on cherche à faire

Calculer le coin supérieur gauche à partir du coin inférieur droit, remplacer
toutes les cases du carré par `map->full`, puis afficher la carte transformée.

## 2. Pourquoi on le fait maintenant

La recherche et la modification restent ainsi deux responsabilités séparées.
Nous avons d’abord pu vérifier les coordonnées sans altérer l’entrée ; nous
pouvons maintenant tester uniquement la conversion de ces coordonnées en une
zone carrée.

## 3. Le petit morceau de code à ajouter

Ajouter cette fonction entre `find_biggest_square` et `print_map` :

```c
static void fill_square(t_map *map, const t_square *square)
{
    int first_row;
    int first_column;
    int row;
    int column;

    if (square->size == 0)
        return;
    first_row = square->bottom_row - square->size + 1;
    first_column = square->right_column - square->size + 1;
    row = first_row;
    while (row <= square->bottom_row)
    {
        column = first_column;
        while (column <= square->right_column)
        {
            map->lines[row][column] = map->full;
            column++;
        }
        row++;
    }
}
```

Remplacer `solve_stream` par ce dernier checkpoint avec diagnostic :

```c
static void solve_stream(FILE *stream)
{
    t_map map;
    t_square square;

    if (!read_map(stream, &map))
    {
        fputs("map error\n", stderr);
        return;
    }
    if (!find_biggest_square(&map, &square))
    {
        fputs("map error\n", stderr);
        free_map(&map);
        return;
    }
    fill_square(&map, &square);
    fprintf(stderr, "[debug] taille=%d\n", square.size); /* temporaire */
    print_map(&map);
    free_map(&map);
}
```

## 4. Explication ligne par ligne

- `t_map *map` n’est pas `const`, car les cases de la carte vont changer.
- `const t_square *square` indique au contraire que la description du résultat
  ne sera pas modifiée.
- Si `size == 0`, il n’existe aucune case vide. La fonction revient
  immédiatement et laisse la carte d’obstacles intacte.
- Pour un carré de taille `size`, son premier index vaut
  `dernier_index - size + 1`. Le `+ 1` vient du fait que les deux extrémités
  sont incluses.
- Exemple : un carré de taille `3` finissant à la ligne `4` commence à
  `4 - 3 + 1`, donc à la ligne `2`.
- La boucle extérieure parcourt de `first_row` à `bottom_row`, bornes incluses.
- À chaque ligne, la boucle intérieure repart de `first_column` et va jusqu’à
  `right_column`, bornes incluses.
- Chaque case appartenant au carré était vide par construction ; elle est
  remplacée par le caractère `full` déclaré dans l’en-tête.
- Aucun obstacle ni aucune case hors du carré n’est modifié.
- `print_map` ajoute ensuite un `\n` à chaque chaîne, y compris la dernière.
- Le diagnostic `[debug]` va sur `stderr` pour ne pas mélanger le contenu de la
  carte avec `stdout`. Il doit tout de même disparaître à l’étape 10.

## 5. Comment compiler à ce stade

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

## 6. Quelques tests très rapides

Carré de taille `2` :

```bash
printf '4 . o x\n....\n.o..\n....\n....\n' | ./bsq 2>/dev/null
```

```text
Résultat attendu sur stdout :
..xx
.oxx
....
....
```

Toute la carte est le plus grand carré :

```bash
printf '3 . o x\n...\n...\n...\n' | ./bsq 2>/dev/null
```

```text
Résultat attendu :
xxx
xxx
xxx
```

Rectangle vide plus large que haut :

```bash
printf '3 . o x\n....\n....\n....\n' | ./bsq 2>/dev/null
```

```text
Résultat attendu :
xxx.
xxx.
xxx.

Le carré de gauche gagne l’égalité.
```

Deux carrés séparés par des obstacles :

```bash
printf '2 . o x\n..o..\n..o..\n' | ./bsq 2>/dev/null
```

```text
Résultat attendu :
xxo..
xxo..
```

Carte sans case vide :

```bash
printf '2 . o x\nooo\nooo\n' | ./bsq 2>/dev/null
```

```text
Résultat attendu :
ooo
ooo
```

Symboles numériques :

```bash
printf '2 0 1 2\n0000\n0000\n' | ./bsq 2>/dev/null
```

```text
Résultat attendu :
2200
2200
```

Vérifier séparément le diagnostic encore présent :

```bash
printf '1 . o x\n.\n' | ./bsq >/dev/null
```

```text
Résultat attendu sur stderr à cette étape seulement : [debug] taille=1
```

## 7. Résultat attendu

La sortie normale est désormais la carte résolue. La taille, la position, les
obstacles, les symboles numériques et les égalités donnent les transformations
attendues. Il reste seulement à retirer le dernier diagnostic et à vérifier
l’enchaînement complet des erreurs.

## 8. Erreurs fréquentes

- Oublier le `+ 1` dans le calcul du coin supérieur gauche.
- Utiliser `<` au lieu de `<=` dans les boucles et remplir un carré trop petit.
- Ne pas remettre `column = first_column` au début de chaque ligne.
- Remplir tout le rectangle entre `(0, 0)` et le coin inférieur droit.
- Essayer de remplir un carré de taille zéro avec des coordonnées sans sens.
- Remplacer les obstacles : la recherche garantit que seuls les emplacements
  du carré sont vides.
- Afficher l’en-tête dans la sortie finale : seule la carte transformée doit
  être affichée.
- Oublier le `\n` de la dernière ligne.

## 9. Validation avant l’étape suivante

Ne continuer que si les six cartes produisent exactement les lignes annoncées.
Le seul texte supplémentaire encore autorisé à ce checkpoint est
`[debug] taille=...` sur `stderr`. L’étape 10 va le supprimer définitivement.

---

# Étape 10 — Assembler le traitement final et retirer le debug

## 1. Ce qu’on cherche à faire

Obtenir la version rendable de `solve_stream` : aucun diagnostic temporaire,
un nettoyage sur chaque chemin, le message exact en cas d’erreur et la carte
seule en cas de succès. Le `main` écrit à l’étape 2 est déjà adapté aux fichiers
multiples et n’a plus besoin de changer.

## 2. Pourquoi on le fait maintenant

Toutes les briques ont été testées séparément : ouverture, en-tête, lignes,
algorithme, remplissage et affichage. Il est maintenant possible de vérifier
l’enchaînement complet sans devoir chercher si une erreur vient d’une brique
encore inconnue.

## 3. Le petit morceau de code à ajouter

Remplacer la fonction `solve_stream` de l’étape 9 par sa version définitive :

```c
static void solve_stream(FILE *stream)
{
    t_map map;
    t_square square;

    if (!read_map(stream, &map))
    {
        fputs("map error\n", stderr);
        return;
    }
    if (!find_biggest_square(&map, &square))
    {
        fputs("map error\n", stderr);
        free_map(&map);
        return;
    }
    fill_square(&map, &square);
    print_map(&map);
    free_map(&map);
}
```

À ce moment, rechercher aussi dans `bsq.c` les marqueurs temporaires :

```bash
rg '\[flux ouvert\]|temporaire|\[debug\]|taille=' bsq.c
```

Cette commande ne doit produire aucune ligne.

## 4. Explication ligne par ligne

- `read_map` initialise toujours `map`. S’il renvoie `0`, il a déjà libéré son
  buffer et toute carte partielle. `solve_stream` n’a plus qu’à afficher
  l’erreur et revenir.
- Une lecture réussie transfère à `solve_stream` la responsabilité de libérer
  `map`.
- `find_biggest_square` renvoie `0` uniquement si un de ses deux tableaux n’a
  pas pu être alloué. Dans ce cas, elle a déjà libéré ces tableaux, mais la
  carte existe encore : `free_map(&map)` est donc nécessaire.
- Sur succès, `fill_square` modifie les copies en mémoire, `print_map` les
  écrit, puis `free_map` détruit toutes les allocations.
- Il n’existe aucun fichier de sortie à ouvrir ou fermer. `stdout` est le flux
  de sortie demandé par le sujet.
- Le `main` ferme chaque `FILE *` qu’il a ouvert, juste après le retour de
  `solve_stream`, que la carte soit valide ou non.
- Un échec n’arrête jamais la boucle de `main`. Le fichier suivant est traité
  dans une nouvelle structure locale indépendante.
- Chaque carte affichée se termine déjà par le `\n` ajouté par `print_map`.
  Chaque erreur se termine par le `\n` contenu dans `"map error\n"`. Pour
  plusieurs arguments, chaque solution ou erreur est donc bien suivie d’un
  retour à la ligne ; aucune ligne vide supplémentaire n’est nécessaire.

## 5. Comment compiler à ce stade

Compilation finale normale :

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

Compilation temporaire avec informations de débogage pour Valgrind :

```bash
cc -Wall -Wextra -Werror -std=c99 -g bsq.c -o bsq
```

## 6. Quelques tests très rapides

Lecture depuis `stdin` :

```bash
printf '1 . o x\n.\n' | ./bsq
```

```text
Résultat attendu : x, suivi d’un retour à la ligne, et aucun debug.
```

Si la carte est saisie à la main après avoir lancé simplement `./bsq`, il faut
entrer l’en-tête et toutes les lignes annoncées, puis envoyer la fin de fichier
avec `Ctrl-D` sous Unix. Le dernier contrôle de `read_map` attend cette fin de
fichier pour s’assurer qu’aucune donnée supplémentaire ne suit la carte.

Préparer deux cartes valides et une carte invalide :

```bash
printf '1 . o x\n.\n' > /tmp/bsq_valid_a
printf '2 . o x\n....\n...\n' > /tmp/bsq_invalid
printf '2 . o x\n..o..\n..o..\n' > /tmp/bsq_valid_b
```

Puis traiter succès, fichier absent, carte invalide et nouveau succès :

```bash
./bsq /tmp/bsq_valid_a /tmp/bsq_absent /tmp/bsq_invalid \
    /tmp/bsq_valid_b > /tmp/bsq_stdout 2> /tmp/bsq_stderr
```

Afficher séparément les deux flux :

```bash
sed -n '1,20p' /tmp/bsq_stdout
sed -n '1,20p' /tmp/bsq_stderr
```

```text
Résultat attendu dans /tmp/bsq_stdout :
x
xxo..
xxo..

Résultat attendu dans /tmp/bsq_stderr :
map error
map error
```

Si Valgrind est installé, tester un succès et une erreur partielle :

```bash
printf '4 . o x\n....\n.o..\n....\n....\n' \
    | valgrind --leak-check=full --track-origins=yes ./bsq >/dev/null
printf '2 . o x\n....\n...\n' \
    | valgrind --leak-check=full --track-origins=yes ./bsq >/dev/null
```

```text
Résultat attendu : aucun accès invalide et aucune allocation encore en vie à
la fin. Le second lancement affiche map error ; c’est le comportement normal
du programme, pas une erreur Valgrind.
```

## 7. Résultat attendu

Le programme est terminé : il produit uniquement une carte résolue sur
`stdout` ou `map error\n` sur `stderr`, libère sa mémoire et poursuit tous les
arguments dans l’ordre. Sans argument, la même chaîne de traitement s’applique
à `stdin`.

## 8. Erreurs fréquentes

- Laisser un `fprintf` de debug, même sur `stderr`.
- Libérer la carte deux fois après un échec de `read_map`, qui s’est déjà
  nettoyé.
- Oublier au contraire `free_map` après un échec de la recherche.
- Afficher à la fois une carte partielle et `map error`.
- Mélanger `stdout` et `stderr` dans les tests puis croire que leur ordre de
  buffering fait partie du format. Il faut les vérifier séparément.
- Ajouter un en-tête ou une ligne vide que le sujet ne demande pas.
- Fermer `stdin` ou oublier de fermer un fichier ouvert par `fopen`.
- Arrêter `main` au premier fichier invalide.

## 9. Validation avant l’étape suivante

Il n’y a plus de morceau fonctionnel à ajouter. Ne consulter le programme
complet ci-dessous qu’après avoir obtenu les sorties de cette étape. Chaque
fonction de la version finale a alors déjà été écrite, expliquée et testée au
moins une fois.

---

# Programme final

Voici maintenant, et seulement maintenant, le fichier complet. Son ordre final
va des petites briques vers `main`, ce qui permet aux fonctions d’être définies
avant leur premier appel. Il ne contient aucun prototype supplémentaire et
aucun affichage temporaire.

```c
#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

typedef struct s_map
{
    int line_count;
    int width;
    char empty;
    char obstacle;
    char full;
    char **lines;
} t_map;

typedef struct s_square
{
    int bottom_row;
    int right_column;
    int size;
} t_square;

static void init_map(t_map *map)
{
    map->line_count = 0;
    map->width = 0;
    map->empty = 0;
    map->obstacle = 0;
    map->full = 0;
    map->lines = NULL;
}

static void free_map(t_map *map)
{
    int row;

    if (map->lines != NULL)
    {
        row = 0;
        while (row < map->line_count && map->lines[row] != NULL)
        {
            free(map->lines[row]);
            row++;
        }
        free(map->lines);
    }
    init_map(map);
}

static int parse_line_count(const char *line, ssize_t end,
    ssize_t *index, int *value)
{
    int number;
    int digit;

    *index = 0;
    if (*index >= end || line[*index] < '0' || line[*index] > '9')
        return (0);
    number = 0;
    while (*index < end && line[*index] >= '0' && line[*index] <= '9')
    {
        digit = line[*index] - '0';
        if (number > (INT_MAX - digit) / 10)
            return (0);
        number = number * 10 + digit;
        (*index)++;
    }
    if (number <= 0)
        return (0);
    *value = number;
    return (1);
}

static int is_printable_character(char character)
{
    return (character >= 32 && character <= 126);
}

static int parse_header(const char *line, ssize_t length, t_map *map)
{
    ssize_t index;
    int line_count;
    char empty;
    char obstacle;
    char full;

    if (length <= 0 || line[length - 1] != '\n')
        return (0);
    if (!parse_line_count(line, length - 1, &index, &line_count))
        return (0);
    if (length - index != 7)
        return (0);
    if (line[index] != ' ' || line[index + 2] != ' '
        || line[index + 4] != ' ')
        return (0);
    empty = line[index + 1];
    obstacle = line[index + 3];
    full = line[index + 5];
    if (!is_printable_character(empty)
        || !is_printable_character(obstacle)
        || !is_printable_character(full))
        return (0);
    if (empty == obstacle || empty == full || obstacle == full)
        return (0);
    map->line_count = line_count;
    map->empty = empty;
    map->obstacle = obstacle;
    map->full = full;
    return (1);
}

static int store_row(t_map *map, const char *line, ssize_t length, int row)
{
    int width;
    int column;

    if (length <= 1 || line[length - 1] != '\n')
        return (0);
    if (length - 1 > INT_MAX)
        return (0);
    width = (int)(length - 1);
    if (row == 0)
        map->width = width;
    else if (width != map->width)
        return (0);
    column = 0;
    while (column < map->width)
    {
        if (line[column] != map->empty
            && line[column] != map->obstacle)
            return (0);
        column++;
    }
    map->lines[row] = malloc((size_t)map->width + 1);
    if (map->lines[row] == NULL)
        return (0);
    column = 0;
    while (column < map->width)
    {
        map->lines[row][column] = line[column];
        column++;
    }
    map->lines[row][map->width] = '\0';
    return (1);
}

static int read_map(FILE *stream, t_map *map)
{
    char *line;
    size_t capacity;
    ssize_t length;
    int row;

    init_map(map);
    line = NULL;
    capacity = 0;
    length = getline(&line, &capacity, stream);
    if (length == -1 || !parse_header(line, length, map))
        goto error;
    map->lines = calloc((size_t)map->line_count, sizeof(char *));
    if (map->lines == NULL)
        goto error;
    row = 0;
    while (row < map->line_count)
    {
        length = getline(&line, &capacity, stream);
        if (!store_row(map, line, length, row))
            goto error;
        row++;
    }
    if (getline(&line, &capacity, stream) != -1)
        goto error;
    free(line);
    return (1);
error:
    free(line);
    free_map(map);
    return (0);
}

static int minimum_of_three(int first, int second, int third)
{
    int minimum;

    minimum = first;
    if (second < minimum)
        minimum = second;
    if (third < minimum)
        minimum = third;
    return (minimum);
}

static int find_biggest_square(const t_map *map, t_square *square)
{
    int *previous;
    int *current;
    int *temporary;
    int row;
    int column;

    previous = calloc((size_t)map->width, sizeof(int));
    current = calloc((size_t)map->width, sizeof(int));
    if (previous == NULL || current == NULL)
    {
        free(previous);
        free(current);
        return (0);
    }
    square->bottom_row = 0;
    square->right_column = 0;
    square->size = 0;
    row = 0;
    while (row < map->line_count)
    {
        column = 0;
        while (column < map->width)
        {
            if (map->lines[row][column] == map->obstacle)
                current[column] = 0;
            else if (row == 0 || column == 0)
                current[column] = 1;
            else
                current[column] = 1 + minimum_of_three(previous[column],
                        current[column - 1], previous[column - 1]);
            if (current[column] > square->size)
            {
                square->size = current[column];
                square->bottom_row = row;
                square->right_column = column;
            }
            column++;
        }
        temporary = previous;
        previous = current;
        current = temporary;
        row++;
    }
    free(previous);
    free(current);
    return (1);
}

static void fill_square(t_map *map, const t_square *square)
{
    int first_row;
    int first_column;
    int row;
    int column;

    if (square->size == 0)
        return;
    first_row = square->bottom_row - square->size + 1;
    first_column = square->right_column - square->size + 1;
    row = first_row;
    while (row <= square->bottom_row)
    {
        column = first_column;
        while (column <= square->right_column)
        {
            map->lines[row][column] = map->full;
            column++;
        }
        row++;
    }
}

static void print_map(const t_map *map)
{
    int row;

    row = 0;
    while (row < map->line_count)
    {
        fputs(map->lines[row], stdout);
        fputs("\n", stdout);
        row++;
    }
}

static void solve_stream(FILE *stream)
{
    t_map map;
    t_square square;

    if (!read_map(stream, &map))
    {
        fputs("map error\n", stderr);
        return;
    }
    if (!find_biggest_square(&map, &square))
    {
        fputs("map error\n", stderr);
        free_map(&map);
        return;
    }
    fill_square(&map, &square);
    print_map(&map);
    free_map(&map);
}

int main(int argc, char **argv)
{
    FILE *stream;
    int index;

    if (argc == 1)
    {
        solve_stream(stdin);
        return (0);
    }
    index = 1;
    while (index < argc)
    {
        stream = fopen(argv[index], "r");
        if (stream == NULL)
            fputs("map error\n", stderr);
        else
        {
            solve_stream(stream);
            fclose(stream);
        }
        index++;
    }
    return (0);
}
```

## Ordre de lecture du programme final

| Bloc final | Étape où il a été construit |
|---|---:|
| macro POSIX et `#include` | étapes 1, 3, 4 et 5 |
| `t_map`, `t_square`, initialisation et libération | étape 3 |
| `parse_line_count` | étape 5 |
| validation complète de l’en-tête | étape 6 |
| validation, copie et lecture des lignes | étape 7 |
| minimum et recherche dynamique | étape 8 |
| remplissage et affichage | étapes 7 et 9 |
| orchestration sans debug | étape 10 |
| sélection de `stdin` ou des fichiers | étapes 1 et 2 |

---

# Tests finaux

Les petits tests des étapes servent à localiser les bugs. Cette dernière série
sert de régression : après une modification, les anciens comportements doivent
continuer à fonctionner.

## 1. Rejouer exactement l’exemple du sujet

Créer la carte :

```bash
printf '%s\n' \
    '9 . o x' \
    '...........................' \
    '....o......................' \
    '............o..............' \
    '...........................' \
    '....o......................' \
    '...............o...........' \
    '...........................' \
    '......o..............o.....' \
    '..o.......o................' > /tmp/bsq_subject_map
./bsq /tmp/bsq_subject_map
```

```text
Résultat attendu :
.....xxxxxxx...............
....oxxxxxxx...............
.....xxxxxxxo..............
.....xxxxxxx...............
....oxxxxxxx...............
.....xxxxxxx...o...........
.....xxxxxxx...............
......o..............o.....
..o.......o................
```

Le carré a une taille de `7`. L’en-tête n’est pas réaffiché.

## 2. Cas normaux minimaux

Une seule case vide :

```bash
printf '1 . o x\n.\n' | ./bsq
```

```text
Résultat attendu : x
```

Une seule case obstacle :

```bash
printf '1 . o x\no\n' | ./bsq
```

```text
Résultat attendu : o
```

Une carte plus haute que large :

```bash
printf '4 . o x\n..\n..\n..\n..\n' | ./bsq
```

```text
Résultat attendu :
xx
xx
..
..

Parmi les carrés 2 × 2, celui du haut est choisi.
```

Une carte plus large que haute :

```bash
printf '2 . o x\n.....\n.....\n' | ./bsq
```

```text
Résultat attendu :
xx...
xx...

Parmi les carrés 2 × 2, celui de gauche est choisi.
```

## 3. Tous les types de symboles affichables importants

Des chiffres pour les trois rôles :

```bash
printf '2 0 1 2\n000\n010\n' | ./bsq
```

```text
Résultat attendu :
200
010
```

L’obstacle central empêche tout carré 2 × 2. La première case vide, en haut à
gauche, est donc le carré maximal de taille 1.

L’espace comme caractère vide :

```bash
printf '1   o x\n \n' | ./bsq | od -An -t u1
```

```text
Résultat attendu : 120 10, les codes de x puis du retour à la ligne.
```

L’espace comme caractère obstacle :

```bash
printf '1 .   x\n \n' | ./bsq | od -An -t u1
```

```text
Résultat attendu : 32 10. L’obstacle espace reste inchangé.
```

L’espace comme caractère plein :

```bash
printf '1 . o  \n.\n' | ./bsq | od -An -t u1
```

```text
Résultat attendu : 32 10. La case vide est remplie par un espace.
```

`od` n’est qu’un outil de test du terminal. Il rend visibles les octets `32`
(espace), `10` (retour à la ligne) et `120` (`x`).

## 4. Une commande courte par famille de carte invalide

Chaque commande suivante doit écrire exactement `map error` sur `stderr` et ne
rien écrire sur `stdout`.

| Défaut volontaire | Commande |
|---|---|
| fichier vide | `./bsq < /dev/null` |
| nombre nul | `printf '0 . o x\n' \| ./bsq` |
| nombre trop grand | `printf '2147483648 . o x\n' \| ./bsq` |
| symbole manquant | `printf '1 . o\n.\n' \| ./bsq` |
| symboles identiques | `printf '1 . . x\n.\n' \| ./bsq` |
| donnée en trop dans l’en-tête | `printf '1 . o x extra\n.\n' \| ./bsq` |
| en-tête sans `\n` | `printf '1 . o x' \| ./bsq` |
| aucune case dans la ligne | `printf '1 . o x\n\n' \| ./bsq` |
| largeurs différentes | `printf '2 . o x\n....\n...\n' \| ./bsq` |
| case interdite | `printf '1 . o x\n.a.\n' \| ./bsq` |
| caractère `full` dans l’entrée | `printf '1 . o x\n.x.\n' \| ./bsq` |
| ligne manquante | `printf '2 . o x\n...\n' \| ./bsq` |
| ligne en trop | `printf '1 . o x\n...\n...\n' \| ./bsq` |
| dernière ligne sans `\n` | `printf '1 . o x\n...' \| ./bsq` |
| fichier inexistant | `./bsq /tmp/ce_fichier_n_existe_pas` |

Pour vérifier réellement les deux flux sur un cas, utiliser :

```bash
printf '2 . o x\n....\n...\n' | ./bsq > /tmp/out 2> /tmp/err
wc -c /tmp/out
sed -n '1,5p' /tmp/err
```

```text
Résultat attendu : /tmp/out contient 0 octet et /tmp/err contient une seule
ligne map error.
```

## 5. Plusieurs arguments et poursuite après erreur

```bash
printf '1 . o x\n.\n' > /tmp/bsq_ok_1
printf '1 . o x\na\n' > /tmp/bsq_bad
printf '1 . o x\no\n' > /tmp/bsq_ok_2
./bsq /tmp/bsq_ok_1 /tmp/introuvable /tmp/bsq_bad /tmp/bsq_ok_2 \
    > /tmp/out 2> /tmp/err
```

```text
Résultat attendu dans /tmp/out :
x
o

Résultat attendu dans /tmp/err :
map error
map error
```

Ce test prouve que la quatrième et dernière carte est encore traitée après
deux erreurs distinctes.

## 6. Vérifier les retours à la ligne exacts

```bash
printf '1 . o x\n.\n' | ./bsq | od -An -t u1
printf '1 . . x\n.\n' | ./bsq 2>&1 | od -An -t u1
```

```text
Résultat attendu pour la solution : 120 10, soit "x\n".
Résultat attendu pour l’erreur : 109 97 112 32 101 114 114 111 114 10,
soit "map error\n".
```

## 7. Vérifier la mémoire

Si Valgrind est disponible :

```bash
cc -Wall -Wextra -Werror -std=c99 -g bsq.c -o bsq
valgrind --leak-check=full --show-leak-kinds=all \
    ./bsq /tmp/bsq_subject_map >/dev/null
printf '3 . o x\n....\n...\n' \
    | valgrind --leak-check=full --show-leak-kinds=all ./bsq >/dev/null
```

```text
Résultat attendu : 0 erreur Valgrind et aucune fuite, sur le succès comme sur
l’erreur rencontrée au milieu de la lecture.
```

Recompiler ensuite sans oublier la version normale :

```bash
cc -Wall -Wextra -Werror -std=c99 bsq.c -o bsq
```

---

# Mémoire et complexité

Pour une carte de `H` lignes et `W` colonnes :

- la validation visite chaque case une fois : `O(H × W)` ;
- la recherche visite chaque case une fois : `O(H × W)` ;
- le remplissage et l’affichage restent au plus en `O(H × W)` ;
- la complexité totale en temps est donc `O(H × W)` ;
- les copies de la carte occupent `O(H × W)` caractères ;
- les tableaux `previous` et `current` ajoutent seulement `O(W)` entiers.

Le cycle de vie des allocations est :

| Allocation | Création | Libération |
|---|---|---|
| buffer de `getline` | premier `getline` | fin ou label `error` de `read_map` |
| tableau `map->lines` | `calloc` dans `read_map` | `free_map` |
| chaque ligne copiée | `malloc` dans `store_row` | `free_map` |
| `previous` et `current` | `calloc` dans la recherche | avant chaque retour de la recherche |
| flux de fichier | `fopen` dans `main` | `fclose` après `solve_stream` |

`stdin`, `stdout` et `stderr` ne sont pas ouverts par notre programme et ne
sont donc pas fermés par lui.

---

# Deuxième relecture : aucune transition sautée

Voici l’audit du parcours, refait après rédaction du guide :

```text
fichier vide
  -> main minimal
  -> distinction argc == 1 / argc > 1
  -> stdin ou fopen / fclose
  -> structures dans un état initialisable et libérable
  -> première ligne brute avec getline
  -> entier positif protégé contre le dépassement
  -> trois symboles affichables et distincts
  -> allocation du tableau de lignes
  -> lecture du nombre exact de lignes
  -> validation du \n, de la largeur et des caractères
  -> copie terminée par \0
  -> refus des données supplémentaires
  -> calcul dynamique du plus grand carré
  -> règle d’égalité haut puis gauche
  -> remplissage avec full
  -> affichage avec le \n final
  -> nettoyage succès et erreurs
  -> plusieurs fichiers et poursuite après map error
  -> programme final sans debug
```

Chaque flèche correspond à un morceau de code montré avant son utilisation
définitive. Aucun fichier de sortie n’apparaît dans la chaîne, parce que le
sujet demande d’écrire la réponse sur `stdout`.

---

# Checklist du sujet

À cocher seulement après avoir exécuté les tests correspondants :

```text
[ ] Le rendu contient seulement les fichiers C/H nécessaires (*.c, *.h).
[ ] Le programme compile avec -Wall -Wextra -Werror -std=c99.
[ ] Aucune fonction hors de la liste autorisée n’est appelée.
[ ] Aucun affichage temporaire ou message différent du sujet ne reste.

[ ] argc inclut argv[0] et aucun test argc != 2 ne rejette un mode valide.
[ ] Sans argument, une carte est lue depuis stdin.
[ ] Avec un argument, le fichier correspondant est ouvert en lecture.
[ ] Avec plusieurs arguments, chaque fichier est traité dans l’ordre.
[ ] Un échec de fopen affiche map error sur stderr.
[ ] Une erreur n’empêche jamais de passer à la carte suivante.
[ ] Chaque fichier ouvert avec fopen est fermé avec fclose.

[ ] L’en-tête se termine par un retour à la ligne.
[ ] L’en-tête contient le nombre de lignes, empty, obstacle et full.
[ ] Les quatre informations sont séparées conformément au format du sujet.
[ ] Le nombre de lignes contient seulement des chiffres.
[ ] Le nombre de lignes est strictement positif.
[ ] La conversion du nombre ne peut pas dépasser INT_MAX.
[ ] Les trois symboles sont présents et occupent chacun un caractère.
[ ] Les trois symboles sont des caractères ASCII affichables.
[ ] Les trois symboles sont tous différents.
[ ] Les symboles numériques fonctionnent.
[ ] Un symbole espace peut être représenté sans le confondre avec un séparateur.
[ ] Aucune donnée supplémentaire dans l’en-tête n’est acceptée.

[ ] La carte contient exactement le nombre de lignes annoncé.
[ ] La carte contient au moins une ligne.
[ ] Chaque ligne contient au moins une case.
[ ] Toutes les lignes ont exactement la même largeur.
[ ] Chaque ligne, y compris la dernière, se termine par un retour à la ligne.
[ ] Chaque case d’entrée vaut seulement empty ou obstacle.
[ ] Le caractère full n’est utilisé que pour construire la sortie.
[ ] Une ligne ou une donnée supplémentaire après la carte est refusée.
[ ] Une carte invalide produit exactement "map error\n" sur stderr.
[ ] Une carte invalide ne produit aucune carte partielle sur stdout.

[ ] Le plus grand carré ne contient aucun obstacle.
[ ] Toutes les cases du carré choisi sont remplacées par full.
[ ] Les obstacles et les cases hors du carré restent inchangés.
[ ] Une carte ne contenant que des obstacles reste inchangée.
[ ] En cas d’égalité, le carré le plus haut est choisi.
[ ] S’il reste une égalité, le carré le plus à gauche est choisi.
[ ] Seule la carte résolue est affichée : l’en-tête ne l’est pas.
[ ] Chaque ligne de sortie se termine par un retour à la ligne.
[ ] Avec plusieurs arguments, chaque solution ou map error finit par un \n.

[ ] Le buffer de getline est libéré sur succès et sur erreur.
[ ] Toutes les lignes copiées et le tableau de lignes sont libérés.
[ ] Les deux tableaux de calcul sont libérés, même si une allocation échoue.
[ ] Valgrind ne signale ni accès invalide ni fuite sur succès et sur erreur.
[ ] L’exemple officiel et tous les petits tests du guide donnent le résultat attendu.
```
