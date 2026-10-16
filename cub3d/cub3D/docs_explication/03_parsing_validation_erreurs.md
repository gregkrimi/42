# 3 — Parsing, validation de carte et erreurs

[← Sommaire](../README_EXPLICATION.md)

## 3.1 Format réellement attendu

L’obligatoire attend six éléments avant la carte :

```text
NO ./textures/north.xpm   texture de la face nord
SO ./textures/south.xpm   texture de la face sud
WE ./textures/west.xpm    texture de la face ouest
EA ./textures/east.xpm    texture de la face est

F 220,100,0              couleur du sol
C 30,30,80               couleur du plafond

111111
100001
10N001
111111
```

Les éléments peuvent être dans un autre ordre et séparés par des lignes blanches. La carte commence à la **première ligne non blanche qui n’est pas reconnue comme élément**. Après cela, toutes les lignes appartiennent à la carte : un élément placé après son début devient donc un caractère de carte invalide.

Signification des cases : `1` mur, `0` sol marchable, `N/S/E/W` unique départ et orientation, espace = vide extérieur. Les espaces ne sont ni supprimés ni transformés. Le bonus ajoute `D` fermé et les éléments `DO` et `OD`; un `d` ouvert n’est qu’un état interne et serait refusé dans un fichier initial.

## 3.2 Ouverture et lecture

`parse_scene`, dans `srcs/parse/parse.c`, appelle `open(path, O_RDONLY)`. Un descripteur négatif produit `cannot open scene file`. Le suffixe `.cub` a déjà été vérifié dans `main`.

`handle_elements` appelle `get_next_line(fd)` : chaque appel renvoie une nouvelle chaîne allouée, contenant le `\n` s’il existe. La fonction :

- libère une ligne blanche ;
- appelle `is_element_line`, puis `parse_element`, pour un élément ;
- renvoie la première autre ligne dans `*map_first` sans la libérer.

`map_first` est un double pointeur : l’écriture `*map_first = line` change la variable `first` de `parse_scene`.

`is_element_line` enlève mentalement espaces/tabulations initiaux via `skip_ws`, puis `match_id` exige l’identifiant **et un séparateur espace/tabulation**. Ainsi `NO ./x.xpm` est un élément, mais `N0111` ne l’est pas.

## 3.3 Textures

`parse_element` regarde le premier caractère utile : `F/C` va vers `parse_color`; tout autre élément reconnu va vers `parse_texture`.

Dans `parse_elements.c` :

1. `tex_index` convertit `NO/SO/WE/EA` en indice 0/1/2/3.
2. `cfg->tex_set[idx]` rejette un doublon.
3. `extract_path` saute identifiant et espaces, retire espaces/tabulations/newline à droite, puis appelle `ft_substr`.
4. Le pointeur alloué est rangé dans `cfg->tex_path[idx]`, et `tex_set[idx]` passe à 1.

Le parsing ne vérifie pas encore que le fichier existe ou est un XPM valide. Cette validation est déléguée plus tard à `mlx_xpm_file_to_image` dans `load_textures`.

> **Exemple concret** — Pour `NO ./textures/north.xpm\n`, `extract_path` alloue exactement `./textures/north.xpm\0`. `free_config` en devient le nettoyeur final.

## 3.4 Couleurs RGB

`parse_color` choisit `floor_color` si l’identifiant est `F`, sinon `ceil_color`, et rejette un drapeau déjà posé. `parse_rgb` découpe la suite sur `,` avec `ft_split`, exige trois morceaux, puis `byte_value` :

- accepte espaces, tabulations et newline autour des chiffres ;
- exige au moins un chiffre ;
- refuse signe, lettre ou reste non blanc ;
- arrête et refuse dès que la valeur dépasse 255.

Le paquet final est :

```c
color = (red << 16) | (green << 8) | blue;
```

Pour `(220,100,0)` : `220 << 16 = 0xDC0000`, `100 << 8 = 0x006400`, bleu `0x000000`; le OU donne `0xDC6400`.

### Limite certaine du parseur de couleur

`ft_split` ignore les champs vides. Par conséquent des formes normalement incorrectes comme `F ,220,100,0`, `F 220,,100,0` ou `F 220,100,0,` produisent quand même trois mots et sont acceptées. Il faudrait compter exactement deux virgules et interdire une virgule en début/fin ou deux virgules consécutives avant d’appeler `ft_split`.

## 3.5 Construction de la carte

`read_map` reçoit la première ligne déjà lue, puis continue avec `get_next_line` jusqu’à EOF.

`strip_newline` duplique la ligne sans son dernier `\n`, mais garde tous les espaces. `add_row` agrandit le tableau de pointeurs à chaque ligne :

```text
ancien grid [A B NULL]
       |
allocation de 4 pointeurs
       v
nouveau grid [A B nouvelle_ligne NULL]
       |
free(ancien tableau seulement)
```

Les chaînes A et B ne sont pas recopiées ; seuls leurs pointeurs le sont. La complexité est quadratique en nombre de lignes, car toutes les adresses précédentes sont recopiées à chaque ajout. Pour les petites cartes de cub3D, cela reste acceptable.

`finalize_map` libère les lignes blanches finales, calcule `height` et la longueur maximale `width`. Une ligne blanche au milieu reste présente et fera normalement échouer la fermeture si elle touche une zone marchable.

## 3.6 Validation sans flood fill

`validate_map` visite chaque caractère existant. `check_cell` refuse tout sauf `0`, `1`, espace, `N`, `S`, `E`, `W` (et `D` dans le bonus).

Pour chaque case marchable `0` ou joueur, il appelle `leaky` sur haut, bas, gauche, droite. `leaky` vaut vrai si le voisin :

- sort du tableau vertical ;
- dépasse la longueur réelle de sa ligne ;
- est un espace.

Une case marchable ayant un tel voisin rend la carte ouverte.

```text
       voisin haut
            |
gauche -- [0] -- droite
            |
        voisin bas
```

Ce n’est pas un flood fill. Un flood fill partirait du joueur ou de l’extérieur et marquerait récursivement/itérativement toutes les cases atteignables. Ici, une propriété locale est vérifiée pour **toutes** les cases marchables. Dans une grille où le vide est représenté par limites/espaces, cette vérification locale suffit à s’assurer qu’aucun sol ne touche directement le vide.

Elle ne demande pas que toutes les zones de sol soient accessibles depuis le joueur : une pièce fermée et isolée reste valide.

## 3.7 Joueur

`find_player` recompte les quatre symboles. Pour chaque symbole trouvé, `place_player` :

- pose `posx = colonne + 0.5`, `posy = ligne + 0.5` ;
- configure direction et plan dans `set_player_dir` ;
- remplace le symbole par `0`.

Après le parcours, seul `count == 1` est accepté. Avec deux joueurs, les deux cellules auront déjà été transformées, mais `error_exit` libère immédiatement toute la scène : cette mutation n’a pas d’effet observable.

| Départ | Direction | Plan caméra |
|---|---:|---:|
| `N` | `(0,-1)` | `(0.66,0)` |
| `S` | `(0,1)` | `(-0.66,0)` |
| `E` | `(1,0)` | `(0,0.66)` |
| `W` | `(-1,0)` | `(0,-0.66)` |

## 3.8 Exemples valides et invalides

Valide :

```text
111111
100001
10N001
111111
```

Chaque sol/joueur possède quatre voisins qui existent et ne sont pas des espaces. Il y a un seul joueur.

Ouverte à droite :

```text
111111
100001
10N000
111111
```

Le dernier `0` de la troisième ligne a un voisin droit hors de la chaîne ; `leaky` renvoie 1.

Caractère interdit :

```text
111111
10N0X1
111111
```

`check_cell` refuse `X` avant toute considération de fermeture.

Lignes irrégulières mais potentiellement valides :

```text
  1111
111001
100N01
111111
```

Les espaces extérieurs sont permis tant qu’aucun `0`/joueur ne les touche orthogonalement.

## 3.9 Tableau des erreurs réelles

| Situation | Fonction | Message/code | Nettoyage |
|---|---|---|---|
| nombre d’arguments | `main` | usage, `exit(1)` | structure vide via `free_game` |
| extension | `has_cub_ext`/`main` | suffixe `.cub` | idem |
| fichier absent | `parse_scene` | cannot open | config partielle libérée |
| élément invalide/doublon | `handle_elements` | invalid or duplicate | `drain_fd`, `close`, tout `t_game` |
| élément manquant/carte vide | `parse_scene` | missing element or empty map | ligne, stash GNL, fd, état |
| allocation pendant carte | `read_map` | could not read map | reste du fd + carte partielle |
| carte ouverte/caractère | `validate_map` | message générique | carte + chemins |
| 0 ou plusieurs joueurs | `find_player` | exactly one player | carte + chemins |
| fenêtre/frame MLX | `init_game` | mlx initialization failed | ressources créées jusque-là |
| texture absente/invalide | `load_textures` | could not load... | images déjà chargées incluses |

`error_exit` écrit toujours `Error\n`, puis le message sur stderr, appelle `free_game`, et termine avec le statut 1. `drain_fd` est important : il force `get_next_line` à atteindre EOF afin que son tampon statique soit libéré.

> **Limite de diagnostic** — Plusieurs causes distinctes partagent le même message. Une allocation ratée lors du parsing couleur est présentée comme élément invalide ; une allocation ratée lors de la carte comme lecture impossible. C’est sûr, mais peu précis.

