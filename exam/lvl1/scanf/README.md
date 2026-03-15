# scanf

Ce `README` est une fiche de revision pour l'exercice `ft_scanf`.

L'idee est la meme que dans le dossier `filter` :

- avoir une solution qui marche
- comprendre les vrais pieges du sujet
- savoir expliquer chaque fonction simplement
- pouvoir reconstruire la logique le jour de l'examen

Le code explique ici est celui de [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c).

## 1. Ce que demande le sujet

On doit ecrire :

```c
int ft_scanf(const char *format, ...);
```

Cette fonction doit imiter `scanf`, mais seulement pour :

- `%c`
- `%d`
- `%s`

Le sujet precise aussi ce qu'on n'a pas a gerer :

- pas de largeur maximale
- pas de modificateurs de type (`h`, `l`, etc.)
- pas de `%n$`
- pas des options comme `*`, `m` ou `'`

Autrement dit :

Ce n'est pas un vrai `scanf` complet.
Mais il faut quand meme reproduire le comportement essentiel du parsing.

## 2. Les vrais pieges du sujet

Cet exercice a plusieurs subtilites qui font tomber beaucoup de monde.

## 2.1 `%c` ne saute pas les espaces

Avec `%d` et `%s`, `scanf` ignore d'abord les espaces en entree.

Avec `%c`, non.

Exemple :

```text
entree : "\nA"
format : "%c"
```

Le resultat doit etre :

- on lit `'\n'`
- pas `A`

C'est une difference fondamentale.

## 2.2 Un espace dans le format ne veut pas dire "un seul espace"

Dans `scanf`, un espace, une tabulation ou un `\n` dans le format signifient tous la meme chose :

```text
consomme tous les espaces de l'entree
```

Exemple :

```text
format : "   %d"
entree : "\n\t   42"
```

Il faut ignorer toute la partie blanche, puis laisser `42` a la conversion `%d`.

## 2.3 Il faut distinguer `matching failure` et `input failure`

C'est le point le plus important pour le `return`.

### `matching failure`

Le flux existe encore, mais ce qu'on lit ne correspond pas au format.

Exemple :

```text
entree : "abc"
format : "%d"
```

Ici :

- on ne peut pas lire un entier
- ce n'est pas une fin de fichier
- il faut retourner `0` si aucune conversion n'a reussi avant

### `input failure`

On ne peut plus lire parce qu'on est en `EOF` ou en erreur d'entree.

Exemple :

```text
entree : ""
format : "%d"
```

Ici il faut retourner `EOF` si aucune conversion n'a encore reussi.

Donc :

- mauvais caractere -> souvent `0`
- vraie fin d'entree avant de commencer -> `EOF`

## 2.4 `%d` doit accepter un signe, mais pas un signe tout seul

Ces cas doivent marcher :

```text
+42
-42
42
```

Mais ceci ne doit pas compter comme un entier valide :

```text
+
-
```

Si on lit seulement `+` ou `-` sans chiffre derriere, la conversion echoue.

Point subtil :

Le vrai `scanf` consomme quand meme le signe deja lu.
En revanche, il laisse disponible le premier caractere qui ne peut pas faire partie du nombre.

## 3. Idee generale de la solution

La solution est plus simple que `filter`, mais le raisonnement doit etre propre.

On parcourt le `format` caractere par caractere.

Pour chaque element du format :

- si c'est un espace, on saute tous les espaces de l'entree
- si c'est un caractere ordinaire, on doit retrouver exactement ce caractere dans l'entree
- si c'est `%c`, `%d` ou `%s`, on lance la bonne fonction de conversion

Ensuite on compte combien de conversions ont vraiment assigne une valeur.

Ce compteur est la valeur de retour normale.

## 4. Vue d'ensemble des fonctions

Le fichier contient les fonctions suivantes :

- `match_space`
- `match_char`
- `scan_char`
- `scan_int`
- `scan_string`
- `match_conv`
- `ft_vfscanf`
- `ft_scanf`

Leur role global est :

- `ft_scanf` prepare les arguments variables
- `ft_vfscanf` orchestre tout le parsing
- `match_space` gere les blancs du format
- `match_char` gere les caracteres litteraux
- `scan_char`, `scan_int` et `scan_string` gerent les trois conversions du sujet

## 5. Explication detaillee de chaque fonction

## 5.1 `match_space`

Reference : [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c#L35)

Cette fonction lit l'entree tant qu'elle voit des caracteres blancs.

Des qu'elle rencontre un caractere non blanc :

- elle le remet avec `ungetc`
- elle retourne un succes

Pourquoi remettre ce caractere ?

Parce qu'il appartient a l'etape suivante.
Par exemple, si le format est :

```text
" %d"
```

alors apres avoir saute les espaces, le premier chiffre doit encore etre disponible pour `%d`.

## 5.2 `match_char`

Reference : [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c#L66)

Cette fonction compare un caractere litteral du format avec l'entree.

Exemple :

```text
format : "ab%d"
entree : "ab42"
```

Les lettres `a` et `b` ne sont pas des conversions.
Elles doivent simplement etre retrouvees telles quelles.

Si le caractere ne correspond pas :

- on le remet avec `ungetc`
- on signale un `matching failure`

C'est important car `scanf` ne doit pas manger le mauvais caractere.

## 5.3 `scan_char`

Reference : [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c#L86)

Cette fonction implemente `%c`.

Elle lit exactement un caractere et l'ecrit dans le `char *` recu par `va_arg`.

Point cle :

- aucun saut d'espaces ici

Si le prochain caractere est `'\n'`, alors `%c` lit `'\n'`.

## 5.4 `scan_int`

Reference : [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c#L112)

Cette fonction implemente `%d`.

Elle suppose que les espaces ont deja ete sautes juste avant.

La logique est :

1. lire le premier caractere
2. accepter eventuellement `+` ou `-`
3. verifier qu'on a au moins un chiffre
4. accumuler les chiffres
5. remettre le premier caractere qui ne fait plus partie du nombre

Le detail important est le cas suivant :

```text
entree : "-"
format : "%d"
```

Ici on ne peut pas dire que la conversion a reussi.

Le comportement du vrai `scanf` est subtil :

- le signe deja lu reste consomme
- mais le premier caractere non valide est remis avec `ungetc`

Par exemple avec :

```text
entree : "+x"
format : "%d"
```

apres l'echec :

- `+` a deja ete mange
- `x` reste encore dans le flux

## 5.5 `scan_string`

Reference : [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c#L157)

Cette fonction implemente `%s`.

Elle lit :

- jusqu'au prochain espace
- ou jusqu'a `EOF`

Puis elle ajoute `'\0'` a la fin du buffer de destination.

Comme pour `%d`, les espaces de debut ont deja ete geres avant d'arriver ici.

## 5.6 `match_conv`

Reference : [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c#L196)

Cette fonction sert de dispatch :

- `%c` -> `scan_char`
- `%d` -> `match_space` puis `scan_int`
- `%s` -> `match_space` puis `scan_string`

Le code gere aussi `%%` comme un `%` litteral.

Ce n'est pas le coeur du sujet, mais ca reste coherent avec le vrai `scanf`.

## 5.7 `ft_vfscanf`

Reference : [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c#L233)

C'est la fonction centrale.

Elle parcourt tout le `format` et decide a chaque etape quoi faire :

- espace -> `match_space`
- caractere ordinaire -> `match_char`
- conversion -> `match_conv`

Elle maintient aussi `nconv`, c'est-a-dire :

```text
le nombre de conversions vraiment assignees
```

Et c'est la cle du `return`.

## 5.8 `ft_scanf`

Reference : [ft_scanf.c](/home/krimi/Documents/42github/exam/lvl1/scanf/ft_scanf.c#L277)

Cette fonction est juste le point d'entree public.

Elle fait :

- `va_start`
- appel a `ft_vfscanf(stdin, ...)`
- `va_end`

Autrement dit :

`ft_scanf` travaille sur `stdin`, alors que `ft_vfscanf` contient la vraie logique de parsing.

## 6. Comment raisonner sur les retours

Voici les cas a retenir :

### Cas 1 : une conversion reussit

Exemple :

```text
entree : "42"
format : "%d"
```

Retour :

```text
1
```

### Cas 2 : le format ne correspond pas

Exemple :

```text
entree : "abc"
format : "%d"
```

Retour :

```text
0
```

si aucune conversion precedente n'avait reussi.

### Cas 3 : on est en fin d'entree avant de pouvoir commencer

Exemple :

```text
entree : ""
format : "%d"
```

Retour :

```text
EOF
```

### Cas 4 : on a deja reussi des conversions puis on tombe sur EOF

Exemple :

```text
entree : "42"
format : "%d %d"
```

La premiere conversion reussit, la deuxieme echoue a cause de la fin d'entree.

Retour :

```text
1
```

Pas `EOF`, parce qu'on a deja assigne une conversion avant.

## 7. Ce qu'il faut retenir pour l'examen

Si tu dois reconstruire la solution rapidement, retiens surtout ceci :

1. espace dans le format = sauter tous les espaces de l'entree
2. `%c` ne saute pas les blancs
3. `%d` et `%s` sautent les blancs avant lecture
4. `%d` demande au moins un chiffre
5. il faut distinguer `0` et `EOF`
6. `ungetc` est essentiel pour ne pas consommer le caractere de trop

## 8. Petite commande de test

Le plus simple pour se verifier est de comparer avec le vrai `scanf`.

Par exemple avec un mini `main`, tu peux tester des cas comme :

```text
"%d"
"%s"
"%c"
"%d %s %c"
"abc%d"
```

Le bon reflexe est de verifier :

- la valeur de retour
- les variables remplies
- les cas limites comme `EOF`, `+`, `-`, ou les espaces
