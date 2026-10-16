# 11 — Référence, glossaire, quiz et évaluation 42

[← Sommaire](../README_EXPLICATION.md)

## 11.1 Fiches des fichiers obligatoires

| Fichier | Rôle et fonctions principales | Structures/concepts | Difficulté |
|---|---|---|---|
| `srcs/main.c` | `has_cub_ext`, `main`; ordonne parsing, MLX, hooks | `t_game`, durée de vie | débutant |
| `includes/cub3d.h` | constantes, structures, prototypes | toute l’architecture publique | intermédiaire |
| `srcs/parse/parse.c` | `handle_elements`, `parse_scene`; chef d’orchestre du fichier | fd, double pointeur, erreurs | intermédiaire |
| `parse_elements.c` | texture → indice/chemin, dispatch, présence complète | `t_config`, allocation | intermédiaire |
| `parse_color.c` | validation composantes et empaquetage RGB | split, bits, tableau local | intermédiaire |
| `parse_map.c` | lignes → grille irrégulière | `char **`, réallocation | intermédiaire |
| `parse_validate.c` | caractères et fermeture par voisins | limites, `map[y][x]` | intermédiaire |
| `parse_player.c` | unique spawn, position, direction/plan | coordonnées, vecteurs | intermédiaire |
| `parse_utils.c` | blanc, identifiants, vidage de GNL | chaînes, fd, stash | intermédiaire |
| `init/init.c` | contexte, fenêtre, framebuffer | handles MLX, `t_img` | débutant |
| `init/textures.c` | quatre XPM → quatre `t_img` | images, tableaux | intermédiaire |
| `render/render.c` | pixel, fond, frame complète | buffer brut, boucles | intermédiaire |
| `render/raycast.c` | DDA, distance, hauteur | `t_ray`, projection | avancé |
| `render/draw.c` | face, coordonnées texture, bande | échantillonnage, `floor` | avancé |
| `events/events.c` | fermer, déplacer, tourner, clavier | trigonométrie, collision | intermédiaire |
| `cleanup/error.c` | `free_split`, sortie d’erreur | propriété, stderr | débutant |
| `cleanup/cleanup.c` | détruit carte/config/MLX | ordre des destructeurs | intermédiaire |

Tous incluent `cub3d.h`; les fonctions publiques sont liées selon les graphes du chapitre 10. Les helpers `static` ne sont visibles que dans leur fichier.

## 11.2 Fiches bonus

Les fichiers `parse_*_bonus.c`, `init_bonus.c`, `textures_bonus.c`, `cleanup_*_bonus.c` et `error_bonus.c` reprennent leurs homologues avec `TEX_COUNT=6` et `D`. Les fichiers réellement nouveaux :

| Fichier | Rôle | Fonctions | Concepts |
|---|---|---|---|
| `main_bonus.c` | branche quatre hooks | `hook_events`, `main` | callbacks |
| `events_bonus.c` | mouvement/rotation, porte | `on_key_press` | état sans rendu direct |
| `mouse_bonus.c` | transforme déplacement souris en angle | `on_mouse_move` | delta, recentrage |
| `doors_bonus.c` | bascule `D`/`d` devant le joueur | `toggle_door` | mutation de grille |
| `raycast_bonus.c` | DDA + mémorisation porte ouverte | `record_door` appelé dans DDA | transparence sans z-buffer |
| `draw_bonus.c` | texture mur ou porte fermée | `is_door`, `draw_column` | faces/textures |
| `door_bonus.c` | superpose texture ouverte sentinelle | `draw_door_overlay` | profondeur/compositing |
| `minimap_bonus.c` | grille locale et joueur | `draw_minimap` | changement de repère |
| `render_bonus.c` | fond, 3D, minimap, blit | `render_frame` | ordre de composition |
| `cub3d_bonus.h` | constantes/membres bonus | 6 textures, porte, souris | architecture |

## 11.3 Dépendances et ressources

- `Makefile` : sélectionne sources, compile libft/MLX, lie X11/Xext/math.
- `libft/` : le projet utilise surtout chaînes, mémoire, `get_next_line`, `ft_split`; les listes/printf ne participent pas au flux principal.
- `minilibx/` : API graphique Linux incluse ; cub3D utilise initialisation, fenêtre, image, XPM, hooks, boucle, blit et destruction.
- `maps/test.cub` : scène obligatoire de référence.
- `maps/bonus.cub`, `maze.cub`, `pillars.cub`, `rooms.cub` : scènes bonus avec six textures.
- `maps/bad/*` : caractère interdit, RGB hors plage, texture manquante, carte ouverte, deux joueurs.
- `textures/*.xpm` : données pixels, pas de logique C. `door_open.xpm` emploie le magenta sentinelle.

## 11.4 Glossaire simple

| Terme | Définition dans ce projet |
|---|---|
| Raycasting | création d’une vue pseudo-3D en mesurant un mur par colonne |
| Rayon | demi-droite virtuelle partant du joueur |
| Vecteur | paire de composantes représentant direction/longueur |
| Direction | vecteur `dir` pointant au centre du regard |
| Plan caméra | vecteur perpendiculaire `plane`, largeur du champ visible |
| Champ de vision | angle couvert entre rayons extrêmes, ≈66.85° ici |
| DDA | marche de frontière de grille en frontière de grille |
| Delta distance | distance entre deux frontières successives d’un axe |
| Side distance | distance jusqu’à la prochaine frontière sur un axe |
| Distance perpendiculaire | profondeur utilisée pour éviter le fish-eye |
| Fish-eye | murs plats visuellement courbés si distance oblique utilisée |
| Texture | image XPM échantillonnée sur une bande murale |
| Pixel | plus petite case couleur du framebuffer |
| Buffer d’image | zone mémoire `addr` contenant tous les pixels |
| Coordonnées | nombres localisant case, joueur, écran ou texel |
| Radians | unité d’angle attendue par `sin`/`cos` |
| Hook | association entre événement/boucle et callback |
| Callback | fonction appelée plus tard par MLX |
| Boucle de rendu | répétition de `render_frame` via `mlx_loop_hook` |
| Collision | refus d’entrer dans une case considérée mur |
| Parsing | transformation du texte `.cub` en structures |
| Flood fill | propagation depuis une case ; non utilisée ici |
| Segfault | arrêt causé par un accès mémoire invalide |
| Fuite mémoire | allocation devenue inaccessible sans avoir été libérée |
| Double pointeur | pointeur vers pointeur, par exemple `char **grid` |
| Structure | regroupement nommé de membres de types différents |
| Frame | image complète calculée avant un blit |
| Texel | pixel lu dans une texture |
| Ragged array | tableau dont les lignes ont des longueurs différentes |
| Descripteur de fichier | entier `fd` représentant le `.cub` ouvert |

## 11.5 Questions de vérification

### Niveau débutant

1. Pourquoi `game` est-il mis à zéro avant toute opération ?
2. Pourquoi la grille est-elle un `char **` ?
3. Que signifie `grid[y][x]` ?
4. Pourquoi la position du joueur contient-elle `.5` au départ ?
5. Quelle différence entre `frame.ptr` et `frame.addr` ?
6. Que font `F` et `C` ?
7. Quel hook ferme proprement le programme ?

### Niveau intermédiaire

8. Pourquoi X et Y sont-ils testés séparément dans `move_player` ?
9. Comment A/D sont-ils obtenus à partir de la direction ?
10. Pourquoi tourner aussi le plan caméra ?
11. Comment le code choisit-il NO/SO/WE/EA ?
12. Pourquoi `line_len` vaut-il mieux que `w × bpp/8` ?
13. Quelle différence entre la case `(int)posx` et `posx` ?
14. Cette version mémorise-t-elle l’état pressé/relâché des touches ?

### Niveau avancé

15. À quoi servent `delta_dist` et `side_dist` ?
16. Pourquoi DDA compare-t-il deux side distances ?
17. Pourquoi soustraire la dernière delta après impact ?
18. Pourquoi la distance obtenue évite-t-elle le fish-eye ?
19. Que représente `camera_x=0` ?
20. Pourquoi garder `lineheight` non bornée pour calculer `texy` ?
21. Comment le bonus montre-t-il le mur derrière une porte ouverte ?
22. Quel bug peut apparaître si une porte ferme la bordure extérieure ?

## 11.6 Réponses

1. Pour rendre pointeurs/drapeaux connus et le nettoyage partiel sûr.
2. Parce que c’est un tableau de pointeurs vers des lignes, potentiellement irrégulières.
3. Caractère colonne x de la ligne y.
4. Pour placer le joueur au centre de sa case.
5. `ptr` est le handle MLX ; `addr` le premier octet des pixels.
6. Définir les RGB du sol et du plafond.
7. `on_destroy`, branché sur événement 17 et appelé aussi par Échap.
8. Pour autoriser le glissement le long d’un mur si un seul axe est bloqué.
9. Par les perpendiculaires `(diry,-dirx)` et `(-diry,dirx)`.
10. Pour conserver perpendicularité et champ de vision pendant la rotation.
11. Avec `side` (axe de frontière) et le signe de la direction du rayon.
12. Parce qu’une ligne MLX peut contenir du padding.
13. Le premier est l’indice de case ; le second conserve la position fractionnaire.
14. Non, seulement KeyPress et auto-répétition X11.
15. Delta sépare deux frontières ; side localise la prochaine depuis le joueur.
16. Pour franchir la frontière géométriquement la plus proche.
17. La boucle a ajouté la delta en entrant dans la case mur ; on revient à la frontière frappée.
18. Le rayon `dir+plane×camera_x` fournit une profondeur relative au plan caméra, pas sa longueur oblique.
19. Le centre écran et donc le rayon exactement égal à `dir`.
20. Pour sauter la partie texture hors écran quand une bande proche est coupée.
21. Il dessine d’abord le mur, puis la texture porte ouverte en sautant les texels magenta.
22. Après ouverture le rayon peut sortir, puis `pick_texture` bonus peut indexer la grille hors limites.

## 11.7 Plan d’apprentissage conseillé

| Étape | Fichiers/fonctions | Concepts | Petit exercice |
|---:|---|---|---|
| 1 | `main.c`, en-tête, `t_game` | pile, pointeurs, structures | dessiner `t_game` comme un arbre |
| 2 | `parse.c`, `parse_utils.c` | fd, GNL, double pointeur | suivre qui possède chaque `line` |
| 3 | éléments/couleurs | chaînes, split, bits | calculer à la main trois RGB hexadécimaux |
| 4 | carte/validation/joueur | `char **`, limites | inventer 3 cartes irrégulières et prédire le résultat |
| 5 | `init.c`, `render.c` | MLX, buffer pixel | calculer l’offset de cinq pixels |
| 6 | `events.c` | vecteurs, cast, collision | simuler W/A sur trois directions |
| 7 | `rotate_player` | radians, sin/cos | tourner `(1,0)` de 30° à la main |
| 8 | `init_ray` | caméra, interpolation | calculer rayons x=0/640/1279 |
| 9 | `run_dda` | grille, distances | faire un tableau map/side à chaque itération |
| 10 | `cast_column` | projection, fish-eye | comparer hauteurs aux distances 1,2,4 |
| 11 | `draw.c` | texture, fraction, miroir | calculer `texx` pour wallx=3.75 |
| 12 | nettoyage/revue | propriété, destructeurs | faire la liste des ressources après chaque échec |
| 13 | bonus | état, overlay, repères | tracer le cycle D→d→D et une minimap 3×3 |

Ordre de lecture pratique : `main` → structures → parsing → validation → MLX/pixels → mouvements → rotations → raycasting → DDA → textures → nettoyage → bonus.

## 11.8 Comment présenter ce projet pendant une évaluation 42

### Présentation orale courte

> « Mon programme lit une scène `.cub` en deux phases : six éléments de configuration, puis une grille irrégulière. Il vérifie caractères, fermeture par les quatre voisins et joueur unique. Après initialisation MiniLibX, il construit chaque frame dans une image mémoire. Pour chaque colonne, il crée un rayon à partir de la direction et du plan caméra, avance de case en case avec DDA jusqu’au premier mur, calcule une distance perpendiculaire, transforme cette distance en hauteur, puis échantillonne la texture de la face touchée. Les mouvements mettent à jour une position flottante avec collision axe par axe. Toutes les ressources sont centralisées dans `t_game` et libérées par un nettoyage unique. »

### Ordre conseillé devant l’évaluateur

1. Montrer `cub3d.h` : `t_game`, `t_player`, `t_ray`.
2. Montrer `main` et la séparation parsing → MLX → boucle.
3. Ouvrir `parse_scene`, `validate_map`, `find_player`.
4. Montrer `render_frame`, puis `cast_column`/`run_dda`.
5. Expliquer `draw_column` et l’offset de pixel.
6. Montrer `move_player`, `rotate_player` et les hooks.
7. Terminer par `free_game` et, si demandé, bonus portes/minimap/souris.

### Fonctions essentielles à savoir expliquer sans notes

`main`, `parse_scene`, `check_cell`, `find_player`, `set_player_dir`, `put_pixel`, `render_frame`, `init_ray`, `run_dda`, `cast_column`, `wall_texx`, `draw_column`, `move_player`, `rotate_player`, `free_game`.

### Questions probables et réponses possibles

- **Pourquoi un rayon par colonne ?** Une colonne n’a besoin que d’une profondeur de mur ; sa hauteur représente la projection verticale.
- **Pourquoi `camera_x` entre -1 et 1 ?** Il interpole entre extrémité gauche et droite du plan caméra ; 0 est le regard central.
- **Pourquoi DDA ?** Il visite exactement les cases traversées sans petits pas coûteux.
- **Pourquoi pas de fish-eye ?** La distance paramétrique obtenue avec le modèle direction+plan mesure la profondeur perpendiculaire utilisée pour la projection.
- **Pourquoi `map[y][x]` ?** Le premier indice choisit la ligne, donc Y ; le second la colonne, donc X.
- **Pourquoi +0.5 au joueur ?** Pour ne pas démarrer sur une frontière de cases.
- **Pourquoi X/Y séparés en collision ?** Pour glisser le long des obstacles.
- **Comment choisissez-vous la face ?** Axe frappé (`side`) plus signe du rayon.
- **Qui libère un chemin texture ?** `t_game.cfg` en devient propriétaire, `free_config` le libère.
- **Flood fill ?** Ce projet n’en utilise pas ; il inspecte les quatre voisins de chaque cellule marchable.

### Faiblesses à connaître honnêtement

- incompatibilité de prototypes callbacks MLX avec `-Werror` sur la toolchain analysée ;
- virgules RGB vides parfois acceptées ;
- déplacement lié aux KeyPress et non au temps ;
- collision d’un point sans marge ;
- rendu continu, et obligatoire redondant après touche ;
- supposition du format pixel 32 bits/endian local ;
- bug bonus possible si une porte sert de bordure extérieure ;
- duplication importante entre obligatoire et bonus.

Présenter ces limites n’affaiblit pas l’explication : cela montre que tu sais distinguer l’algorithme, son implémentation réelle et ses compromis.

> **Dernier conseil** — Pendant l’évaluation, dessine une grille et fais deux itérations DDA avec des nombres. Une démonstration courte et exacte vaut mieux qu’une définition apprise par cœur.

