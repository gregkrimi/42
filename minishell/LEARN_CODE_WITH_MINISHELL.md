# Apprendre à lire du code avec le projet minishell

Ce projet est un très bon exemple pour apprendre à lire du code C parce
qu’il a un flux principal clair et des responsabilités bien séparées.

## 1. Commence par le point d’entrée

Ouvre `srcs/core/main.c`.
- C’est la fonction `main()` : le point d’entrée du programme.
- Elle initialise la structure `t_shell`, lance la boucle principale
  `shell_loop`, puis nettoie avant de retourner le code de sortie.
- Elle montre rapidement les données partagées entre les étapes :
  `shell.env`, `shell.last_status`, `shell.should_exit`.

## 2. Comprends la boucle principale

Ouvre `srcs/core/shell_loop.c`.
- C’est la boucle REPL : elle lit une ligne, la traite, puis recommence.
- Elle utilise `readline(PROMPT)` pour obtenir l’entrée utilisateur.
- Elle gère `Ctrl-C` et `Ctrl-D` pour faire le bon comportement.
- Elle appelle `dispatch_line(shell, line)` pour lancer la commande.

## 3. Suis le flux principal en quatre étapes

Le code suit un pipeline clair :

1. `srcs/lexer/` : transforme la chaîne de caractères brute en tokens.
   - Le lexer identifie les mots, les pipes, et les redirections.
   - Il conserve les quotes dans les tokens pour que l’expandeur puisse
     les traiter correctement.

2. `srcs/parser/` : transforme la liste de tokens en structures de
   commande (`t_cmd`, `t_redir`).
   - Le parser vérifie d’abord la syntaxe.
   - Puis il construit les commandes prêtes à être exécutées.

3. `srcs/expander/` : remplace les variables et enlève les quotes.
   - `$VAR` devient la valeur de la variable d’environnement.
   - `$?` devient le code de sortie de la dernière commande.
   - Les quotes sont ensuite supprimées quand elles ne sont plus utiles.

4. `srcs/executor/` : exécute la commande.
   - Si c’est un builtin, il peut être exécuté dans le parent.
   - Sinon, il fork() un enfant et exécute le programme.
   - Il gère les pipes et les redirections.

## 4. Lis les structures de données centrales

Ouvre `minishell.h`.
- Tu y trouveras les types principaux :
  - `t_shell`
  - `t_token`
  - `t_cmd`
  - `t_redir`
- Comprendre ces structures rend la lecture des fonctions beaucoup plus
  facile.

## 5. Pose-toi les bonnes questions

Pour chaque fichier que tu lis, demande-toi :
- Quelle est l’entrée de cette fonction ?
- Quelle est la sortie ou l’effet principal ?
- Qui alloue la mémoire et qui la libère ?
- Est-ce que cette fonction modifie l’état du shell ?

## 6. Lis un exemple concret

Commence avec un cas simple, par exemple `echo hello` :
- `main.c` → `shell_loop.c` → `lex` → `parse` → `expand` → `execute`
- Regardes comment chaque étape transforme la donnée.
- Si tu bloques, cherche la fonction `dispatch_line` et suis son appel.

## 7. Utilise les outils de l’éditeur

- `F12` ou `Go to Definition` pour aller à une fonction.
- `Alt + ←` ou `View: Navigate Back` pour revenir en arrière.
- `Shift + F12` ou `Find References` pour voir qui utilise une
  fonction.

## 8. Pratique petit à petit

- Lis d’abord `srcs/core/main.c` et `srcs/core/shell_loop.c`.
- Ensuite, ouvre `srcs/lexer/lexer.c` puis `srcs/parser/parser.c`.
- Puis lis `srcs/expander/expander.c` et enfin
  `srcs/executor/executor.c`.

## 9. Aller plus loin

- Exécute `./minishell` et teste des commandes simples.
- Ajoute un `printf` temporaire dans `shell_loop.c` ou `executor.c` pour
  voir ce qui se passe.
- Compile avec `-g` et utilise un debugger si tu veux suivre l’ordre des
  appels.

## Pourquoi ce projet est un bon exercice

- Il est structuré : chaque sous-dossier a une responsabilité.
- Il y a peu de globales : le flux passe par `t_shell *`.
- Il suit un pipeline lisible : lexer → parser → expandeur → exécuteur.
- Les commentaires existants aident à comprendre l’intention du code.
