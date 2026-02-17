# so_long tester

Ce document explique le script `./tester`:
- ce qu'il verifie
- comment le lancer
- comment l'utiliser sur le projet d'un autre eleve

## But

`tester` automatise des checks utiles avant une evaluation `so_long`:
- build/Makefile
- parsing map
- messages d'erreur
- robustesse sur cas limites
- tests memoire avec `valgrind`

## Prerequis

- `bash`
- `make`
- `timeout` (optionnel mais recommande)
- `valgrind` (optionnel, sinon tests memoire skip)

## Utilisation rapide

Depuis la racine du projet:

```bash
./tester
```

Mode rapide (sans valgrind):

```bash
SO_LONG_TESTER_FAST=1 ./tester
```

## Lecture des resultats

- `[PASS]` test valide
- `[FAIL]` probleme detecte (le script sortira avec code `1`)
- `[WARN]` non bloquant (souvent environnement headless sans display MLX)
- `[SKIP]` test non execute (ex: `valgrind` absent)

Le resume final affiche:

```text
Summary: X pass, Y fail, Z warn, W skip
```

## Detail des tests

### 1) Makefile / build

- presence des cibles: `NAME`, `all`, `clean`, `fclean`, `re`
- `make` doit compiler et produire `./so_long`
- `no relink`: un deuxieme `make` ne doit pas relinker inutilement

### 2) Runtime / parsing

- usage sans argument
- rejet extension invalide (ex: `.txt`)
- fichier map inexistant

Maps invalides testees:
- map vide
- map avec seulement newline
- map non rectangulaire
- map non fermee par des murs
- caractere invalide
- pas de joueur
- pas de sortie
- pas de collectible
- 2 joueurs
- 2 sorties
- collectible inaccessible
- sortie inaccessible

Maps valides testees:
- map valide avec newline final
- map valide sans newline final

### 3) Memoire (valgrind)

Cas executes sous `valgrind`:
- usage sans argument
- extension invalide
- fichier inexistant
- map vide
- map non rectangulaire
- map non fermee
- caractere invalide
- path invalide
- map valide (en mode headless si besoin)

Le tester attend:
- `ERROR SUMMARY: 0 errors from 0 contexts`
- pas de leak `definitely/indirectly/possibly lost`

### 4) Gameplay (logique)

Le tester compile un mini test unitaire contre `player_controls.c` pour verifier:
- collision contre mur (pas de deplacement)
- deplacement libre (position + compteur de moves)
- pickup collectible (`nb_c` decremente + case remplacee par `0`)
- victoire sur `E` seulement quand tous les collectibles sont ramasses
- mapping clavier de base (`D` et `ESC`)

### 5) Valid map sans erreur (mode graphique)

- si `xvfb-run` est disponible, le tester lance une map valide dans un display virtuel
- objectif: verifier qu'une map valide ne sort pas d'erreur immediate
- selon les environnements sandbox/headless, MLX peut encore echouer: ce cas est marque en `[WARN]`

## Utiliser ce tester sur le projet d'un autre eleve

Le script doit etre dans la racine du projet cible (au meme niveau que `Makefile`).

### Option A (simple): copier le script

```bash
cp /chemin/vers/ton/so_long/tester /chemin/vers/projet_eleve/
cd /chemin/vers/projet_eleve
chmod +x tester
./tester
```

### Option B: version rapide (sans valgrind)

```bash
SO_LONG_TESTER_FAST=1 ./tester
```

## Notes importantes

- Le script cree un dossier temporaire `.tester_tmp` puis le supprime a la fin.
- En environnement sans display X11, les tests de map valide peuvent sortir en `[WARN]` avec `MLX init failed`.
- Ce tester ne remplace pas une evaluation 42 complete, mais il couvre les erreurs les plus frequentes et les regressions de base.
