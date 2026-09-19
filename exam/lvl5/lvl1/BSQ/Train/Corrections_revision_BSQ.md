# Corrections des exercices — ton BSQ

Ces réponses correspondent aux exercices de la
[fiche de révision](./Fiche_revision_BSQ.md).

## 1. Structure et adresse

Les réponses sont `->`, `&`, puis `.` :

```c
static void changer(t_map *m)
{
    m->width = 7;
}

t_map map;
ft_init_map(&map);
changer(&map);
/* map.width vaut maintenant 7. */
```

`m` est un pointeur vers une structure : on utilise `->`.
`map` est la structure elle-même : on utilise `.`.
`&map` permet à `changer` de modifier cette structure.

## 2. Valeur pointée

`taille` vaut d'abord `2`, puis `3`, puis à nouveau **`2`**.
Le pointeur `p` conserve l'adresse de `taille`.

`*p--` se lit `*(p--)` : cette écriture diminue le pointeur, pas l'entier
pointé. Dans cet exemple, elle chercherait à déplacer le pointeur avant
l'objet `taille`, ce qui n'est pas une opération valide. Il faut conserver
`(*p)--` pour diminuer `taille`.

## 3. Lecture

```text
Indice       0    1    2    3    4     5      6
Caractère   '.'  '.'  'o'  '.'  '.'  '\n'   '\0'
```

- `length = 6` : cinq cases et un retour à la ligne.
- `width = 5` : seulement les cinq cases.
- Le `\n` est à l'indice `5`.
- Le `\0` est à l'indice `6` et ne compte pas dans `length`.
- Dans ton code, `ft_is_right_char` examine les **6** caractères lus,
  indices `0` à `5`. Elle autorise le `\n`.

`capacity = 120` décrit la place réservée. Cela ne signifie pas que
120 caractères de texte ont été lus.

## 4. Deux boucles

L'ordre est :

```text
(0, 0), (0, 1), (1, 0), (1, 1)
```

Après la première ligne, `j` vaut `2`.
Sans remise à zéro, le test `j < size` est déjà faux pour la deuxième ligne.
Les couples `(1, 0)` et `(1, 1)` ne seraient donc pas visités.

## 5. Redémarrage

Après `currentx = -1`, le `break` quitte seulement la boucle des colonnes.
Le `currentx++` qui suit cette boucle s'exécute et donne **`currentx = 0`**.

Au prochain tour extérieur, `currenty = 0` remet aussi la colonne au début.
La nouvelle taille est donc essayée depuis `(0, 0)`.

## 6. `continue`

Le code boucle indéfiniment.

Au premier tour, `i` vaut `0`, puis `i++` le fait passer à `1`.
Au tour suivant, `continue` saute la fin du corps de boucle, donc il saute
`i++`. `i` reste à `1` pour tous les tours suivants.

Un `while` n'incrémente pas son indice automatiquement.
Dans ce petit exemple sans autre opération utile, supprimer le `if` et le
`continue` suffit pour atteindre `i == 3` et terminer.

## 7. Validations

| Cas | Réponse | Explication |
|---|---|---|
| A : `".\n"` | Valide. | Une case vide et le retour à la ligne. |
| B : `"x\n"` | Invalide. | `x` est `full`, réservé à la sortie, pas une case vide ou un obstacle d'entrée. |
| C : `"\n"` | Invalide. | Aucune case dans cette ligne. |
| D : `".."` | Invalide. | Le retour à la ligne final manque. |
| E : `"o\n"` | Valide. | Une case obstacle est autorisée, même si aucun carré vide n'existe. |
| F : `"..\n..\n"` | Invalide. | Deux lignes sont présentes alors que l'en-tête en annonce une. |

Les guillemets et les écritures `\n` servent ici à montrer le contenu ;
ils ne sont pas des caractères à taper tels quels dans la carte.

## 8. Recherche

La taille finale est **`2`**, avec **`lastx = 0`** et **`lasty = 0`**.

Un carré de taille 1 est d'abord trouvé en `(0, 0)`.
Le carré de taille 2 au même départ est vide : il utilise les lignes `0`
et `1`, colonnes `0` et `1`.

Pour la taille 3, les seuls départs pouvant tenir sont `(0, 0)` et `(0, 1)`.
Tous deux incluent l'obstacle `(1, 2)`.
La recherche échoue donc partout pour la taille 3, puis diminue `size`
de `3` à `2`.

Il existe aussi un carré de taille 2 en `(1, 0)`. Celui de `(0, 0)` est
plus haut, donc il doit être retenu.

Sortie :

```text
xx..
xxo.
....
```

## 9. Mémoire

**Non, il ne faut pas libérer `line` immédiatement.** Le tableau conserve
le même pointeur. Il aurait alors une adresse vers un buffer déjà libéré.

Ton code exécute :

```c
map.lines[0] = line;
line = NULL;
capacity = 0;
```

Mettre `line` à `NULL` ne libère pas le buffer et ne change pas
`map.lines[0]`. Le prochain `getline` pourra allouer une nouvelle ligne.

Le buffer conservé sera libéré par `ft_free_map`, avec
`free(map->lines[0])`, après son utilisation ou lors d'une erreur ultérieure.

## 10. Aucun carré vide

À la fin :

```text
size  = 0
lastx = -1
lasty = -1
```

Aucun carré de taille 1 n'a réussi. La décrémentation finale transforme
donc `1` en `0`, et les coordonnées n'ont jamais été changées.

Dans `ft_remplace`, `i` commence à `0`. Le test `i < size` devient
`0 < 0`, ce qui est faux. Le corps de boucle n'est jamais exécuté : aucun
indice négatif n'est utilisé.

La carte est valide et s'affiche avec ses obstacles.

## 11. Limites et retour

Le carré tient :

```text
startx + size = 2 + 2 = 4, hauteur = 4
starty + size = 3 + 2 = 5, largeur = 5
```

Il utilise les lignes `2` et `3`, colonnes `3` et `4` : tous ces indices
sont autorisés. Le test avec `>` accepte le carré ; un test avec `>=`
le refuserait à tort.

Si un obstacle est rencontré, `return (error)` **quitte toute la fonction
`ft_square`** et renvoie `1` à `ft_bigest_square`.

La fonction de recherche continue ensuite avec un autre départ.
Le programme ne se termine pas et aucun `map error` n'est affiché pour
ce simple échec de candidat.
