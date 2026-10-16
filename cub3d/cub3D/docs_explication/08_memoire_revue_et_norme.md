# 8 — Mémoire, nettoyage, revue technique et Norme 42

[← Sommaire](../README_EXPLICATION.md)

## 8.1 Principe de propriété

`t_game` centralise presque toute la propriété. Le zéro initial de `main` est la clé : `free(NULL)` est autorisé et chaque ressource MLX est gardée par un test. Un seul `free_game` convient donc après parsing partiel, initialisation partielle ou exécution complète.

| Mémoire/ressource | Allocation/création | Propriétaire | Libération | Risque principal |
|---|---|---|---|---|
| ligne GNL courante | `get_next_line` | fonction qui la reçoit | `free(line)` | oublier une ligne lors d’un retour anticipé |
| stash statique GNL | `get_next_line` | GNL | EOF via `drain_fd` | survivre si on ferme avant EOF |
| chemin texture | `ft_substr` dans `extract_path` | `cfg.tex_path[i]` | `free_config` | aucun évident grâce au zéro initial |
| morceaux RGB | `ft_split` + `ft_substr` | `parse_rgb` | `free_split` | toutes les branches observées libèrent |
| ligne de carte | `strip_newline`/`ft_substr` | `map.grid` | `free_split(map.grid)` | allocation répétée coûteuse |
| tableau `grid` | `malloc` dans `add_row` | `map.grid` | ancien tableau à chaque croissance, final dans `free_game` | O(n²), mais pas une fuite |
| contexte MLX | `mlx_init` | `game.mlx` | `mlx_destroy_display` + `free` | séquence spécifique Linux |
| fenêtre | `mlx_new_window` | `game.win` | `mlx_destroy_window` | gardée par test |
| framebuffer | `mlx_new_image` | `game.frame.ptr` | `mlx_destroy_image` | `addr` non vérifiée dans `init_frame` |
| textures | `mlx_xpm_file_to_image` | `game.tex[i]` | `mlx_destroy_image` | format pixel supposé 32 bpp |

## 8.2 Pourquoi `drain_fd`

Cette implémentation de `get_next_line` conserve `static char *stash[OPEN_MAX]`. Après lecture d’une ligne, il peut rester des octets déjà lus dans `stash[fd]`. Fermer immédiatement le fd sur erreur ne demande pas à GNL de libérer ce reste.

`drain_fd` continue donc à appeler GNL et à libérer chaque ligne jusqu’à `NULL`. Le stash arrive à EOF et est libéré. Ensuite seulement `parse_scene` fait `close(fd)`.

Le fd est fermé dans toutes les branches après un `open` réussi : après erreur d’élément, élément/carte manquant, erreur de carte, et succès. `validate_map`/`find_player` sont appelés après le `close`, donc leurs erreurs n’ont plus de fd ouvert.

## 8.3 `free`, destructeurs MLX et doubles libérations

`free` convient aux blocs obtenus par `malloc/calloc` : chemins, lignes, tableaux. Une image MLX contient des ressources internes : il faut `mlx_destroy_image`. Détruire la fenêtre ne détruit pas automatiquement les chaînes du parsing. Chaque famille a donc son traitement.

`free_config` met chaque chemin à `NULL`, et `free_game` met `map.grid` à `NULL`. Les pointeurs MLX ne sont pas remis à `NULL`, mais `free_game` n’est appelé qu’une fois avant `exit` dans les chemins actuels. Un second appel programmatique serait dangereux : la fonction n’est pas entièrement idempotente.

## 8.4 Revue technique classée

### Erreurs certaines

1. **Compilation avec la toolchain actuelle** — `srcs/main.c` et `srcs_bonus/main_bonus.c`.

   Vérifié avec `cc -Wall -Wextra -Werror -fsyntax-only`: la copie de `minilibx/mlx.h` déclare `mlx_hook` et `mlx_loop_hook` avec `int (*)(void)`, tandis que les callbacks ont des paramètres. GCC signale `-Wincompatible-pointer-types`, promu en erreur par `-Werror`. Une piste est d’utiliser les casts de callback attendus par cette vieille API, d’ajuster proprement le prototype MLX selon les contraintes autorisées, ou d’employer une version compatible. Il faut tester `make` sur la machine d’évaluation.

2. **Validation RGB trop permissive** — `parse_color.c:parse_rgb` et bonus.

   `ft_split` supprime les champs vides ; `F ,1,2,3`, `F 1,,2,3` et `F 1,2,3,` peuvent être acceptés. Ajouter une validation lexicale des virgules avant le split.

3. **Porte bonus pouvant ouvrir la frontière puis provoquer un accès hors limites** — `parse_validate_bonus.c`, `doors_bonus.c`, `draw_bonus.c`.

   Le validateur autorise `D` à fermer une carte. `toggle_door` peut ouvrir ce `D` en `d`. Un rayon traverse alors la porte, peut finir hors carte car `is_wall` traite le hors-limites comme mur, puis `pick_texture` lit directement `grid[r->mapy][r->mapx]` pour savoir si l’impact est une porte. Cet accès peut être hors limites. Une carte bonus valide mais mal conçue peut donc rendre le bug atteignable. Interdire une porte comme bordure, empêcher son ouverture si l’autre côté est du vide, ou sécuriser `pick_texture`.

### Risques potentiels

1. `init_frame` ne teste pas le retour de `mlx_get_data_addr`. Un `NULL` exceptionnel mènerait à une écriture dans `put_pixel`. Ajouter le même contrôle que dans `load_one`.
2. `put_pixel`/`tex_pixel` castent vers `unsigned int *` quelle que soit la valeur de `bpp` et ignorent `endian`. Correct sur la configuration Linux MLX habituelle, fragile ailleurs.
3. `free_game` n’annule pas les handles MLX : un appel double serait un double destroy/free. Les chemins actuels appellent ensuite `exit`, donc ce n’est pas déclenché aujourd’hui.
4. Les divisions `1.0 / raydir*` peuvent produire l’infini. Le DDA fonctionne ainsi sous IEEE-754, mais une gestion explicite (`DBL_MAX` si composante nulle) serait plus claire et portable.
5. Collision ponctuelle sans rayon : clipping visuel aux coins et caméra extrêmement proche du mur.
6. `lineheight` est un `int`. La distance est bornée à `1e-6`, donnant au plus 720 000 000, encore inférieur à `INT_MAX` courant ; une autre résolution ou borne pourrait déborder.
7. Le bonus ne valide pas qu’une porte relie deux zones de sol ni son orientation. Une porte isolée ou placée contre un mur est acceptée.

### Améliorations de lisibilité

- Les commentaires disent parfois « cinq textures » alors que le bonus charge `TEX_COUNT == 6` (`DO` et `OD`).
- Les noms compactés `camerax`, `sidedistx` sont cohérents mais moins pédagogiques que `camera_x`, `side_dist_x`.
- Les messages d’erreur regroupent plusieurs causes ; retourner une erreur précise aiderait le diagnostic.
- L’obligatoire redessine dans `on_key_press` alors qu’un loop hook redessine déjà continuellement.

### Améliorations d’architecture

- Beaucoup de sources bonus dupliquent l’obligatoire. Une base commune paramétrée réduirait le risque de corriger un côté sans l’autre, mais peut compliquer la Norme 42.
- `add_row` réalloue à chaque ligne. Une liste temporaire, une capacité doublée, ou une lecture en deux passes serait plus efficace.
- Le parsing appelle directement `error_exit` depuis `parse_scene`, mélangeant analyse et terminaison du processus. Des codes d’erreur remontés jusqu’à `main` seraient plus testables.
- Le rendu tourne sans limite même si l’état ne change pas. Un modèle par état sale ou un contrôle du framerate économiserait du CPU.
- Entrées et mouvement sont couplés aux KeyPress. Un tableau de touches pressées + delta time donnerait un déplacement continu indépendant de l’auto-répétition.

## 8.5 Accès hors limites examinés

Les accès principaux obligatoires sont protégés : `validate_map` utilise la longueur réelle des voisins ; `is_wall` vérifie Y puis X ; `put_pixel`/`tex_pixel` bornent leurs coordonnées. `pick_texture` obligatoire n’accède pas à la grille. La faille la plus nette est donc propre au bonus et au changement runtime `D → d` décrit plus haut.

## 8.6 Norme 42

La commande réellement exécutée `norminette srcs srcs_bonus includes` a annoncé tous les fichiers `OK`. Cela couvre forme des fonctions, déclarations, indentation, noms et en-têtes selon la version installée.

Points structurels favorables : fonctions courtes, helpers `static`, peu de paramètres, aucune variable globale applicative, nettoyage centralisé. Points à surveiller indépendamment de Norminette : duplication obligatoire/bonus, responsabilités parsing+exit, anciens prototypes MLX et robustesse fonctionnelle.

> **À retenir** — « Norminette OK » signifie conformité de style, pas compilation garantie, absence de fuite, ni correction du parsing.

## 8.7 Vérifications conseillées sans modifier le code

```sh
make norm
make
make bonus
./cub3D maps/test.cub
./cub3D maps/bad/open_map.cub
./cub3D maps/bad/color_oob.cub
valgrind --leak-check=full --track-fds=yes ./cub3D maps/test.cub
```

Ajouter des scènes ciblées : couleur avec virgule finale, ligne irrégulière valide, espace touchant un `0`, zéro joueur, texture non-XPM, et en bonus porte utilisée comme frontière. Une session graphique/Valgrind n’a pas été lancée pendant cette analyse.

