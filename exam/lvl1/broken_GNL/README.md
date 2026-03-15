# broken_GNL

Ce `README` suit le meme esprit que ceux de `filter` et `scanf`.

Le but n'est pas seulement d'avoir un `get_next_line` qui passe.
Le but est surtout de comprendre :

- ce que le sujet demande vraiment
- a quoi sert le `static`
- comment decouper proprement la logique
- comment eviter les fuites memoire
- comment reconstruire la solution le jour de l'examen

Le code explique ici est celui de [get_next_line.c](/home/krimi/Documents/42github/exam/lvl1/broken_GNL/get_next_line.c).

## 1. Ce que demande le sujet

On doit ecrire :

```c
char *get_next_line(int fd);
```

Cette fonction doit lire l'entree du `fd` et retourner :

- une ligne complete si possible
- la ligne doit contenir `\n` si ce `\n` fait partie de ce qui a ete lu
- la derniere ligne meme sans `\n`
- `NULL` quand il n'y a plus rien a lire
- `NULL` aussi en cas d'erreur

Le sujet impose aussi :

- `BUFFER_SIZE` est fixe a la compilation
- on ne peut utiliser que `read`, `malloc`, `free`
- il ne doit pas y avoir de fuite memoire
- a la fin, il ne doit pas rester de memoire allouee a l'interieur de la fonction

## 2. Le vrai coeur du sujet

Le point central, c'est qu'un seul `read()` ne correspond pas forcement a une ligne.

Exemple :

```text
BUFFER_SIZE = 4
fichier     = "bonjour\nsalut\n"
```

Les `read()` peuvent renvoyer :

```text
"bonj"
"our\n"
"salu"
"t\n"
```

Donc :

- on ne peut pas retourner une ligne juste apres un seul `read()`
- on doit accumuler les morceaux lus
- on doit garder ce qui depasse pour l'appel suivant

C'est exactement le role du `stash` statique.

## 3. Idee generale de la solution

Le programme suit toujours la meme strategie :

1. garder dans un `stash` ce qu'il reste de l'appel precedent
2. faire des `read()` tant qu'on n'a pas encore de `\n`
3. construire la ligne a retourner
4. conserver dans le `stash` seulement ce qui vient apres cette ligne

Exemple :

```text
stash avant lecture  = "com"
read()               = "ment\nca va\n"
stash apres lecture  = "comment\nca va\n"
ligne retournee      = "comment\n"
stash final          = "ca va\n"
```

Au prochain appel, on recommence directement avec `stash = "ca va\n"`.

## 4. Pourquoi le `static` est indispensable

Si `stash` etait une variable locale normale, elle disparaitrait a la fin de chaque appel.

On perdrait alors tout ce qui a ete lu en trop.

Exemple :

```text
stash = "bonjour\nreste"
```

On retourne :

```text
"bonjour\n"
```

Mais il faut garder :

```text
"reste"
```

pour l'appel suivant.

Sans `static`, impossible.

## 5. Vue d'ensemble des fonctions

Le fichier contient les fonctions suivantes :

- `ft_strlen`
- `ft_strchr`
- `append_buffer`
- `fill_stash`
- `extract_line`
- `update_stash`
- `get_next_line`

Leur role global est :

- `fill_stash` lit et accumule
- `extract_line` fabrique la ligne retournee
- `update_stash` prepare l'appel suivant
- les autres fonctions sont des aides techniques

## 6. Explication detaillee de chaque fonction

## 6.1 `ft_strlen`

Reference : [get_next_line.c](/home/krimi/Documents/42github/exam/lvl1/broken_GNL/get_next_line.c#L17)

Fonction classique :

- compte le nombre de caracteres avant `\0`

Ici elle est utile pour :

- savoir combien de memoire allouer
- connaitre la taille du `stash`
- calculer combien il reste apres une ligne

## 6.2 `ft_strchr`

Reference : [get_next_line.c](/home/krimi/Documents/42github/exam/lvl1/broken_GNL/get_next_line.c#L27)

Elle cherche un caractere dans une chaine.

Dans cet exercice, on l'utilise surtout pour une seule question :

```text
est-ce qu'on a deja un '\n' dans le stash ?
```

Si oui, inutile de continuer les `read()`.

## 6.3 `append_buffer`

Reference : [get_next_line.c](/home/krimi/Documents/42github/exam/lvl1/broken_GNL/get_next_line.c#L54)

Cette fonction ajoute le buffer lu a la fin du `stash`.

Exemple :

```text
stash  = "bon"
buffer = "jour\n"
```

Apres appel :

```text
stash = "bonjour\n"
```

Elle est importante pour deux raisons :

- elle centralise l'allocation dynamique
- elle gere proprement le remplacement de l'ancien `stash`

## 6.4 `fill_stash`

Reference : [get_next_line.c](/home/krimi/Documents/42github/exam/lvl1/broken_GNL/get_next_line.c#L94)

C'est la boucle de lecture.

Elle continue tant qu'on n'a pas encore trouve de `\n` dans le `stash`.

Elle s'arrete si :

- on trouve une ligne complete
- `read()` renvoie `0` donc `EOF`
- `read()` echoue

En cas d'erreur, elle libere le `stash` pour eviter toute fuite.

## 6.5 `extract_line`

Reference : [get_next_line.c](/home/krimi/Documents/42github/exam/lvl1/broken_GNL/get_next_line.c#L124)

Cette fonction construit la chaine a retourner.

Elle copie :

- soit jusqu'au `\n` inclus
- soit jusqu'a la fin si aucun `\n` n'existe

Exemple :

```text
stash = "salut\nreste"
line  = "salut\n"
```

## 6.6 `update_stash`

Reference : [get_next_line.c](/home/krimi/Documents/42github/exam/lvl1/broken_GNL/get_next_line.c#L162)

Une fois la ligne retournee, il faut garder seulement ce qui n'a pas encore ete rendu.

Exemple :

```text
stash avant = "salut\nreste"
stash apres = "reste"
```

S'il ne reste plus rien :

- on `free`
- on remet `stash` a `NULL`

C'est tres important pour respecter le sujet :

- pas de fuite
- pas de memoire gardee inutilement apres `EOF`

## 6.7 `get_next_line`

Reference : [get_next_line.c](/home/krimi/Documents/42github/exam/lvl1/broken_GNL/get_next_line.c#L205)

C'est la fonction publique.

Elle fait l'orchestration complete :

1. verifier les cas invalides
2. remplir le `stash`
3. verifier s'il y a encore quelque chose a retourner
4. extraire la ligne
5. mettre a jour le `stash`

## 7. Les pieges classiques

Voici les erreurs les plus frequentes dans cet exercice :

## 7.1 Oublier de garder le reste apres le `\n`

Si tu lis :

```text
"bonjour\nreste"
```

et que tu retournes `bonjour\n` sans conserver `reste`,
ton appel suivant est deja faux.

## 7.2 Fuir la memoire a `EOF`

Si le fichier est fini et que le `stash` est vide, il faut :

- `free`
- remettre a `NULL`

Sinon tu gardes de la memoire inutilement.

## 7.3 Retourner `NULL` trop tot

Si `read()` renvoie `0` mais que le `stash` contient encore :

```text
"derniere ligne"
```

il faut retourner cette derniere ligne.
Ce n'est qu'apres cela qu'on retournera `NULL`.

## 7.4 Oublier le `\n` dans la ligne retournee

Le sujet demande de rendre la ligne avec le `\n` si ce `\n` existe.

Donc :

```text
"bonjour\nreste"
```

doit donner :

```text
"bonjour\n"
```

et pas juste `"bonjour"`.

## 8. Ce qu'il faut retenir pour l'examen

Si tu dois le refaire vite, retiens cette recette :

1. un `static char *stash`
2. lire tant qu'il n'y a pas de `\n` dans `stash`
3. construire une ligne depuis le debut de `stash`
4. garder dans `stash` ce qu'il y a apres cette ligne
5. liberer proprement a `EOF` et en cas d'erreur

## 9. Pourquoi j'ai recode proprement au lieu de reparer le faux fichier

Le squelette casse du sujet contient beaucoup de fautes de type, de signatures et de gestion memoire.

Comme tu m'as demande de te montrer comment le refaire avec le meme schema, la version presente ici repart d'une base propre et pedagogique.

En pratique, c'est souvent la meilleure facon de reviser :

- comprendre la bonne architecture
- puis reconnaitre plus facilement les bugs dans une version cassée
