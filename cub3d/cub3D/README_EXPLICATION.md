# cub3D expliqué comme un livre

Ce guide décrit **ce dépôt précis**, pas un cub3D théorique. Le programme obligatoire est dans `srcs/`; le bonus, compilé séparément, est dans `srcs_bonus/`. La fenêtre mesure 1280 × 720, le plan caméra vaut `0.66`, le rendu est relancé par `mlx_loop_hook`, et la carte est validée par inspection des quatre voisins — **pas par flood fill**.

Le guide est découpé par thèmes pour pouvoir être étudié progressivement. Chaque chapitre possède un lien de retour vers ce sommaire.

> **À retenir** — Commence par les chapitres 1 à 3. Les mathématiques et le DDA deviennent beaucoup plus simples lorsque le chemin des données est déjà clair.

## Sommaire

1. [Vue d’ensemble, dépôt, `main` et ordre d’exécution](docs_explication/01_vue_ensemble_et_execution.md)
2. [C pour ce projet : pointeurs, structures et coordonnées](docs_explication/02_c_structures_et_coordonnees.md)
3. [Parsing du `.cub`, carte, validation et erreurs](docs_explication/03_parsing_validation_erreurs.md)
4. [MiniLibX, boucle, événements et pixels](docs_explication/04_minilibx_boucle_et_pixels.md)
5. [Mathématiques, joueur, mouvements et collisions](docs_explication/05_math_mouvements_collisions.md)
6. [Raycasting, caméra, DDA et projection](docs_explication/06_raycasting_dda_projection.md)
7. [Textures, sol, plafond et exemple complet d’une frame](docs_explication/07_textures_et_frame_complete.md)
8. [Mémoire, nettoyage, revue technique et Norme 42](docs_explication/08_memoire_revue_et_norme.md)
9. [Bonus : portes, mini-carte et souris](docs_explication/09_bonus.md)
10. [Fonctions essentielles presque ligne par ligne et graphes d’appels](docs_explication/10_fonctions_et_graphes.md)
11. [Fiches fichiers, glossaire, quiz, plan d’apprentissage et évaluation](docs_explication/11_reference_et_evaluation.md)

## Correspondance avec les 34 sujets demandés

| Sujets du brief | Chapitre principal |
|---|---|
| 1–5 : présentation, dépôt, `main`, structures, exécution | 1 et 2 |
| 6–7 : parsing et validation de carte | 3 |
| 8–9 : MiniLibX et boucle principale | 4 |
| 10–12 : mouvements, coordonnées, bases mathématiques | 2 et 5 |
| 13–17 : raycasting, caméra, DDA, fish-eye, projection | 6 |
| 18–20 : textures, couleurs, écriture d’un pixel | 7 et 4 |
| 21–22 : collisions, clavier et événements | 5 et 4 |
| 23–24 : erreurs et mémoire | 3 et 8 |
| 25–28 : fonctions, graphes et cas pratiques | 10, 7 et 5 |
| 29–30 : revue technique et Norme 42 | 8 |
| 31–34 : fiches, glossaire, questions et apprentissage | 11 |
| présentation pendant une évaluation 42 | fin du chapitre 11 |

## Fichiers analysés

L’analyse a porté directement sur :

- `Makefile`, `includes/cub3d.h`, `includes/cub3d_bonus.h` ;
- les 16 fichiers de `srcs/` et les 21 fichiers de `srcs_bonus/` ;
- toutes les scènes de `maps/` et `maps/bad/` ;
- les fonctions de `libft` réellement importantes pour ce projet : `get_next_line`, `ft_split`, `ft_substr`, `ft_calloc`, `ft_strdup`, ainsi que leurs utilitaires ;
- l’interface MiniLibX utilisée (`minilibx/mlx.h`) et ses fonctions de création, hooks, images et destruction ;
- les dix textures XPM, le Makefile de `libft`, le README existant et les documents `deep_dive/` afin de confronter la documentation au code.

Les archives ZIP, binaires de bibliothèque et fichiers générés ne contiennent pas de logique applicative à expliquer ligne par ligne. La MiniLibX et la libft sont des dépendances : le guide détaille leur rôle lorsqu’elles interviennent dans cub3D, sans transformer ce livre en documentation intégrale de chacune.

## Résultat de vérification au 13 juillet 2026

- `norminette srcs srcs_bonus includes` : tous les fichiers sont annoncés `OK`.
- Une vérification `cc -Wall -Wextra -Werror -fsyntax-only` échoue actuellement dans `main.c` et `main_bonus.c` : le prototype ancien de `mlx_hook`/`mlx_loop_hook` dans cette copie de `mlx.h` (`int (*)(void)`) est jugé incompatible avec les callbacks typés. Ce point est détaillé dans le chapitre 8.
- Aucun fichier source n’a été modifié pour rédiger ce guide.

## Convention de lecture

- `map.grid[y][x]` : ligne `y`, colonne `x`.
- `(posx, posy)` : position continue du joueur dans la même grille.
- `side == 0` : le rayon vient de franchir une frontière verticale, donc un changement de case sur X.
- `side == 1` : frontière horizontale, donc changement sur Y.
- « obligatoire » désigne `cub3D`; « bonus » désigne `cub3D_bonus`.
