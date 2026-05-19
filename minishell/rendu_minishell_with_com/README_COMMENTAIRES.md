# Version commentee par fonction

Ce dossier est une copie pedagogique de `rendu_minishell/`.

Les explications sont regroupees au-dessus des fonctions dans des blocs :

```c
/*
** LOGIQUE DE LA FONCTION ...
*/
```

Le but est de lire d'abord l'intention de la fonction, puis de lire le code
sans etre interrompu apres chaque ligne.

Ordre conseille :

1. `src/main.c`
2. `includes/minishell.h`
3. `src/lexer/lexer.c`
4. `src/parser/parser_core.c`
5. `src/expander/expander_arg.c`
6. `src/executor/executor_single.c`
7. `src/executor/executor_pipes.c`

Cette version sert a comprendre le projet. Pour le rendu final, garde
`rendu_minishell/`, qui reste la version plus propre.
