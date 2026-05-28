# Cours complet sur la partie bonus de minishell

Ce fichier explique uniquement la partie bonus du projet.

Objectif: comprendre assez bien le bonus pour pouvoir l'expliquer en correction,
suivre le code, dessiner les structures, et repondre aux questions classiques.

La partie bonus se trouve ici:

```text
minishell_bonus.h
srcs_bonus/
```

La partie mandatory se trouve ici:

```text
minishell.h
srcs/
```

## 1. Ce que le bonus ajoute

Le mandatory gere deja:

```text
commandes simples
pipes |
redirections < > >> <<
heredocs
expansion $VAR et $?
quotes
builtins
signaux
status
```

Le bonus ajoute:

```text
&&
||
parentheses ( ... )
wildcard *
```

Exemples:

```sh
echo ok && echo suite
false || echo erreur
(echo a && echo b) || echo c
echo *.c
```

La grosse difference technique:

```text
Mandatory:
    parse retourne une liste de t_cmd

Bonus:
    parse retourne un arbre t_node
```

Pourquoi un arbre ?

Parce que `&&`, `||` et les parentheses creent une expression logique. Une
simple liste de commandes ne suffit plus pour representer les groupes et
l'ordre d'execution.

## 2. Le flux global bonus

Dans le mandatory, le flux est:

```text
line
 -> lex
 -> tokens
 -> parse
 -> t_cmd list
 -> expand_pipeline
 -> execute_pipeline
```

Dans le bonus, le flux devient:

```text
line
 -> lex
 -> tokens
 -> parse
 -> t_node tree
 -> expand_tree
 -> execute_node
```

Fichier important:

```text
srcs_bonus/core/shell_loop_bonus.c
```

La fonction importante:

```c
static int	lex_parse_expand_run(t_shell *shell, char *line)
```

Elle fait:

```c
err = lex(line, &tokens);
err = parse(tokens, &tree);
expand_tree(shell, tree);
shell->last_status = execute_node(shell, tree);
node_free(tree);
```

Phrase a retenir:

```text
Le bonus garde le meme debut que le mandatory, mais apres le parser on ne
manipule plus directement une t_cmd list: on manipule un arbre t_node.
```

## 3. Pourquoi le mandatory ne suffit plus

En mandatory, une commande comme:

```sh
echo a | wc -c
```

peut etre representee par une liste:

```text
cmd1 -> cmd2
```

Mais avec:

```sh
echo a && echo b || echo c
```

il faut representer:

```text
(echo a && echo b) || echo c
```

Donc il faut savoir:

```text
qui est a gauche de &&
qui est a droite de &&
qui est a gauche de ||
qui est a droite de ||
quels blocs sont groupes par parentheses
```

Une liste plate devient trop limitee.

On utilise donc un arbre:

```text
        OR
       /  \
     AND   echo c
    /   \
echo a  echo b
```

Dans cet arbre:

- les feuilles sont des pipelines classiques;
- les noeuds internes sont `AND` ou `OR`.

## 4. Les nouveaux tokens bonus

Dans `minishell_bonus.h`, l'enum des tokens contient les tokens mandatory:

```c
TOK_WORD,
TOK_PIPE,
TOK_REDIR_IN,
TOK_REDIR_OUT,
TOK_REDIR_APPEND,
TOK_HEREDOC,
```

Puis les tokens bonus:

```c
TOK_AND,
TOK_OR,
TOK_LPAREN,
TOK_RPAREN,
```

Correspondance:

```text
TOK_AND      &&
TOK_OR       ||
TOK_LPAREN   (
TOK_RPAREN   )
```

Le lexer bonus doit donc reconnaitre plus de caracteres comme operateurs.

Mandatory:

```text
| < > << >>
```

Bonus:

```text
| < > << >> && || ( )
```

## 5. Lexer bonus

Fichiers:

```text
srcs_bonus/lexer/lexer_bonus.c
srcs_bonus/lexer/lexer_operators_bonus.c
srcs_bonus/lexer/lexer_word_bonus.c
srcs_bonus/lexer/token_utils_bonus.c
```

### 5.1 Role du lexer bonus

Le lexer transforme une chaine brute en liste de tokens.

Exemple:

```sh
echo a && (echo b || echo c)
```

devient mentalement:

```text
WORD("echo")
WORD("a")
TOK_AND
TOK_LPAREN
WORD("echo")
WORD("b")
TOK_OR
WORD("echo")
WORD("c")
TOK_RPAREN
```

### 5.2 Difference avec le lexer mandatory

Dans `lexer_bonus.c`, la boucle reconnait plus de caracteres:

```c
input[i] == '|'
input[i] == '<'
input[i] == '>'
input[i] == '&'
input[i] == '('
input[i] == ')'
```

Donc:

```text
&
(
)
```

sont nouveaux par rapport au mandatory.

### 5.3 Pourquoi `&&` et `||` doivent etre detectes avant `&` et `|`

Dans `lexer_operators_bonus.c`, le code teste d'abord les operateurs a deux
caracteres:

```text
||
&&
<<
>>
```

Puis seulement les operateurs a un caractere:

```text
|
<
>
(
)
```

Pourquoi ?

Si on testait `|` avant `||`, alors:

```sh
cmd1 || cmd2
```

serait mal lu comme:a 

```text
TOK_PIPE TOK_PIPE
```

au lieu de:

```text
TOK_OR
```

Pareil pour `&&`: un `&` seul n'est pas supporte, donc il faut verifier que le
deuxieme `&` existe.

### 5.4 Le `&` seul

Le projet ne supporte pas les processus en arriere-plan.

Donc:

```sh
sleep 1 &
```

est invalide.

Dans le code, un `&` seul provoque une erreur de syntaxe.

### 5.5 Les parentheses dans le lexer

Les parentheses deviennent des tokens:

```text
( -> TOK_LPAREN
) -> TOK_RPAREN
```

Mais attention:

```sh
echo "(test)"
```

Ici les parentheses sont dans des quotes. Elles restent dans un `WORD`, elles
ne deviennent pas des tokens de syntaxe.

Le lexer respecte les quotes.

## 6. Word scanning bonus

Fichier:

```text
srcs_bonus/lexer/lexer_word_bonus.c
```

Le bonus change les caracteres qui terminent un mot.

Ici, "terminer un mot" ne veut pas dire supprimer le mot. Ca veut dire:

```text
Le lexer est en train de lire une WORD.
Il avance caractere par caractere.
Quand il tombe sur un caractere special hors quotes,
il s'arrete: la WORD est finie.
Le caractere special sera lu ensuite comme un operateur.
```

Exemple simple:

```sh
echo hello
```

Le lexer commence a lire `echo`. Il s'arrete quand il voit l'espace:

```text
WORD("echo")
WORD("hello")
```

L'espace est donc une frontiere entre deux mots.

Mandatory:

```text
fin de string, espace, tab, |, <, >
```

Bonus:

```text
fin de string, espace, tab, |, <, >, &, (, )
```

Pourquoi le bonus ajoute `&`, `(` et `)` ?

Parce que ces caracteres ont un sens syntaxique dans le bonus:

```text
&&    operateur AND
(     debut d'un groupe
)     fin d'un groupe
```

Pourquoi ?

Pour que:

```sh
foo&&bar
```

soit lu comme:

```text
WORD("foo")
TOK_AND
WORD("bar")
```

et pas comme:

```text
WORD("foo&&bar")
```

Mais dans les quotes:

```sh
echo "foo&&bar"
```

reste:

```text
WORD("\"foo&&bar\"")
```

Car les quotes disent au lexer: ce contenu est une seule word.

## 7. Syntaxe bonus

Fichiers:

```text
srcs_bonus/parser/parser_syntax_bonus.c
srcs_bonus/parser/parser_syntax_check_bonus.c
```

Avant de construire l'arbre, le parser verifie que les tokens sont coherents.

### 7.1 Premier token interdit

Une ligne ne peut pas commencer par:

```text
|
&&
||
)
```

Exemples invalides:

```sh
| echo a
&& echo a
|| echo a
) echo a
```

### 7.2 Operateur logique mal suivi

Un operateur logique ou un pipe doit etre suivi par quelque chose qui peut
commencer une commande:

```text
WORD
(
redir
```

Invalides:

```sh
echo a &&
echo a || ||
echo a | )
```

Valides:

```sh
echo a && echo b
echo a || (echo b)
echo a | grep a
```

### 7.3 Redirection mal suivie

Une redirection doit etre suivie par un `WORD`.

Invalides:

```sh
echo >
echo > |
echo > )
echo > (
```

Valide:

```sh
echo > out.txt
```

### 7.4 Parentheses vides ou mal placees

Invalides:

```sh
()
( && echo a )
( || echo a )
```

Le code interdit notamment:

```text
LPAREN suivi directement de RPAREN
LPAREN suivi directement de PIPE / AND / OR
```

### 7.5 Equilibre des parentheses

Le validateur garde une profondeur:

```text
depth++
    quand il voit (

depth--
    quand il voit )
```

Si `depth` devient negatif:

```sh
echo a )
```

il y a un `)` sans `(`.

Si a la fin `depth != 0`:

```sh
(echo a
```

il manque une parenthese fermante.

## 8. L'arbre t_node

Fichier:

```text
minishell_bonus.h
```

Nouveau type:

```c
typedef enum e_node_type
{
	NODE_PIPELINE,
	NODE_AND,
	NODE_OR,
}	t_node_type;
```

Structure:

```c
typedef struct s_node
{
	t_node_type		type;
	t_cmd			*pipeline;
	struct s_node	*left;
	struct s_node	*right;
}	t_node;
```

### 8.1 NODE_PIPELINE

Une feuille.

Elle contient:

```c
t_cmd *pipeline;
```

Exemple:

```sh
echo a | wc -c
```

devient une feuille:

```text
NODE_PIPELINE
    pipeline = cmd1 -> cmd2
```

### 8.2 NODE_AND

Noeud interne pour `&&`.

Exemple:

```sh
echo a && echo b
```

devient:

```text
NODE_AND
    left  = NODE_PIPELINE(echo a)
    right = NODE_PIPELINE(echo b)
```

### 8.3 NODE_OR

Noeud interne pour `||`.

Exemple:

```sh
false || echo fail
```

devient:

```text
NODE_OR
    left  = NODE_PIPELINE(false)
    right = NODE_PIPELINE(echo fail)
```

## 9. Cycle de vie des nodes

Fichier:

```text
srcs_bonus/parser/parser_node_bonus.c
```

Fonctions:

```c
t_node	*node_new_pipeline(t_cmd *pl);
t_node	*node_new_binop(t_node_type type, t_node *left, t_node *right);
void	node_free(t_node *node);
```

### 9.1 node_new_pipeline

Transforme une `t_cmd list` en feuille d'arbre.

```text
t_cmd list -> NODE_PIPELINE
```

### 9.2 node_new_binop

Cree un noeud `AND` ou `OR`.

```text
left + right -> NODE_AND / NODE_OR
```

### 9.3 node_free

Libere recursivement l'arbre.

Logique:

```text
si node == NULL:
    return

si node est NODE_PIPELINE:
    cmd_free_list(node->pipeline)
    free(node)

sinon:
    node_free(node->left)
    node_free(node->right)
    free(node)
```

Important:

```text
node_free libere tout l'arbre, y compris les pipelines dans les feuilles.
```

## 10. Grammaire du parser bonus

Le parser bonus suit cette idee:

```text
expression := atom (op atom)*
atom       := pipeline | '(' expression ')'
pipeline   := command ('|' command)*
op         := && | ||
```

Traduction:

```text
Une expression est un atom, puis zero ou plusieurs "&& atom" ou "|| atom".
Un atom est soit un pipeline normal, soit une expression entre parentheses.
Un pipeline est une ou plusieurs commandes separees par des pipes.
```

Fichiers:

```text
srcs_bonus/parser/parser_bonus.c
srcs_bonus/parser/parser_tree_bonus.c
```

## 11. parse_pipeline

Fichier:

```text
srcs_bonus/parser/parser_bonus.c
```

Fonction:

```c
int	parse_pipeline(t_token **cursor, t_cmd **out);
```

Role:

```text
Construire une t_cmd list comme en mandatory, mais s'arreter aussi devant
&&, || et ).
```

En mandatory, un pipeline s'arrete surtout a la fin de la ligne.

En bonus, un pipeline s'arrete quand on rencontre:

```text
fin des tokens
&&
||
)
```

Exemple:

```sh
echo a | cat && echo b
```

`parse_pipeline` lit:

```text
echo a | cat
```

puis s'arrete devant:

```text
&&
```

Parce que `&&` doit etre gere par `parse_expression`, pas par le parser de
pipeline.

Pourquoi ?

Parce qu'il y a deux niveaux differents:

```text
parse_pipeline
    comprend seulement les pipes |
    construit une liste de t_cmd

parse_expression
    comprend les operateurs logiques && et ||
    construit l'arbre t_node
```

Donc `parse_pipeline` ne doit pas manger le `&&`. Il doit s'arreter juste
avant et laisser `parse_expression` s'en occuper.

Trace avec les tokens:

```text
WORD(echo) WORD(a) PIPE WORD(cat) AND WORD(echo) WORD(b)
```

Au debut:

```text
cursor -> WORD(echo)
```

`parse_pipeline` lit la premiere commande:

```text
echo a
```

Puis il voit:

```text
PIPE
```

Comme `|` fait partie d'un pipeline, il continue et lit la deuxieme commande:

```text
cat
```

Maintenant le cursor arrive sur:

```text
TOK_AND
```

A ce moment-la, `parse_pipeline` s'arrete et rend:

```text
t_cmd list: echo a -> cat
```

Le cursor pointe encore sur:

```text
TOK_AND
```

Ensuite `parse_atom` emballe cette `t_cmd list` dans:

```text
NODE_PIPELINE(echo a | cat)
```

Puis `parse_expression` reprend la main. Lui voit le `TOK_AND`, donc il sait
qu'il doit construire:

```text
NODE_AND
```

Il consomme `&&`, appelle `parse_atom` pour lire la droite:

```text
echo b
```

et obtient l'arbre:

```text
        NODE_AND
       /        \
NODE_PIPELINE   NODE_PIPELINE
 echo a | cat     echo b
```

Si `parse_pipeline` consommait le `&&`, `parse_expression` ne le verrait plus.
Il ne pourrait donc pas construire le `NODE_AND`.

## 12. parse_atom

Fichier:

```text
srcs_bonus/parser/parser_tree_bonus.c
```

Fonction:

```c
int	parse_atom(t_token **cursor, t_node **out);
```

Role:

```text
Lire un bloc de base.
```

Un atom peut etre:

```text
1. une expression entre parentheses
2. un pipeline normal
```

### 12.1 Cas parentheses

Exemple:

```sh
(echo a && echo b)
```

Si `parse_atom` voit:

```text
TOK_LPAREN
```

il fait:

```text
consommer (
appeler parse_expression pour parser l'interieur
verifier qu'on est arrive sur )
consommer )
retourner le sous-arbre
```

Donc:

```sh
(echo a && echo b)
```

devient un sous-arbre:

```text
    AND
   /   \
echo a echo b
```

### 12.2 Cas pipeline

Si `parse_atom` ne voit pas `(`, il parse un pipeline:

```text
parse_pipeline
node_new_pipeline
```

Exemple:

```sh
echo a | wc -c
```

devient:

```text
NODE_PIPELINE
    pipeline = echo a -> wc -c
```

Phrase simple:

```text
parse_atom decide si le prochain bloc est un groupe entre parentheses
ou un pipeline normal.
```

## 13. parse_expression

Fichier:

```text
srcs_bonus/parser/parser_tree_bonus.c
```

Fonction:

```c
int	parse_expression(t_token **cursor, t_node **out);
```

Role:

```text
Relier les atoms avec && et ||.
```

Logique:

```text
left = parse_atom()

tant que le prochain token est && ou ||:
    lire l'operateur
    right = parse_atom()
    left = node(operateur, left, right)

out = left
```

Cette technique s'appelle un fold gauche.

## 14. Priorite et associativite

### 14.1 Parentheses

Les parentheses ont priorite parce qu'elles sont gerees dans `parse_atom`.

Quand `parse_expression` demande un atom et que l'atom commence par `(`,
`parse_atom` lit tout le groupe avant de revenir.

Exemple:

```sh
false && (echo no || echo yes)
```

Le parseur construit:

```text
        AND
       /   \
  false     OR
           /  \
      echo no echo yes
```

Le `OR` est entierement dans la branche droite du `AND`.

### 14.2 Priorite entre && et ||

Dans ce projet, comme dans bash:

```text
&& et || ont la meme priorite
```

Ils sont lus:

```text
de gauche a droite
```

Exemple:

```sh
a && b || c
```

devient:

```text
(a && b) || c
```

Arbre:

```text
        OR
       /  \
     AND   c
    /   \
   a     b
```

Pourquoi ?

Parce que `parse_expression` utilise une seule boucle pour `&&` et `||`:

```text
tant que prochain token est && ou ||:
    fold a gauche
```

Si `&&` avait une priorite plus forte que `||`, il faudrait deux niveaux de
fonctions de parsing differents. Ici ce n'est pas le cas.

## 15. fold_op

Fichier:

```text
srcs_bonus/parser/parser_tree_bonus.c
```

`fold_op` fait une etape de combinaison.

Exemple:

```sh
a && b
```

Avant `fold_op`:

```text
left = a
cursor = &&
```

`fold_op`:

```text
lit &&
parse right = b
cree NODE_AND(left, right)
remplace left par ce nouveau node
```

Apres:

```text
left = AND(a, b)
```

Sur:

```sh
a && b || c
```

Etapes:

```text
left = a

voit &&
left = AND(a, b)

voit ||
left = OR(AND(a, b), c)
```

## 16. Exemples d'arbres

### 16.1 Simple AND

Commande:

```sh
echo a && echo b
```

Arbre:

```text
        AND
       /   \
 echo a   echo b
```

### 16.2 Simple OR

Commande:

```sh
false || echo fail
```

Arbre:

```text
        OR
       /  \
  false   echo fail
```

### 16.3 AND puis OR

Commande:

```sh
echo a && echo b || echo c
```

Arbre:

```text
        OR
       /  \
     AND   echo c
    /   \
echo a  echo b
```

### 16.4 Parentheses

Commande:

```sh
echo a && (echo b || echo c)
```

Arbre:

```text
        AND
       /   \
 echo a     OR
           /  \
      echo b  echo c
```

### 16.5 Pipeline dans une feuille

Commande:

```sh
cat file | grep x && echo ok
```

Arbre:

```text
        AND
       /   \
 PIPELINE  echo ok
    |
 cat file -> grep x
```

Important:

```text
Le pipe ne devient pas un NODE_AND ou NODE_OR.
Le pipe reste dans une t_cmd list a l'interieur d'une feuille NODE_PIPELINE.
```

## 17. expand_tree

Fichier:

```text
srcs_bonus/expander/expander_tree_bonus.c
```

Fonction:

```c
int	expand_tree(t_shell *shell, t_node *node);
```

Mandatory:

```text
expand_pipeline(shell, cmds)
```

Bonus:

```text
expand_tree(shell, tree)
```

Pourquoi ?

Parce que le parser bonus retourne un arbre. Il faut donc parcourir l'arbre et
expand chaque feuille `NODE_PIPELINE`.

Logique:

```text
si node == NULL:
    return 0

si node est NODE_PIPELINE:
    expand_pipeline(node->pipeline)

sinon:
    expand_tree(node->left)
    expand_tree(node->right)
```

Important:

```text
L'expansion est faite sur tout l'arbre avant l'execution.
```

Donc meme une branche qui sera sautee par un short-circuit est expand avant.

Exemple:

```sh
false && echo "$USER"
```

`echo "$USER"` est expanse avant l'execution, meme si `echo` ne sera pas lance.

En pratique, l'expansion est censee etre sans effet de bord lourd: elle ne lance
pas de processus et ne fait pas d'I/O utilisateur.

## 18. execute_node

Fichier:

```text
srcs_bonus/executor/executor_node_bonus.c
```

Fonction:

```c
int	execute_node(t_shell *shell, t_node *node);
```

Role:

```text
Executer l'arbre en respectant && et ||.
```

Pseudo-code:

```text
si node == NULL:
    return 0

si node est NODE_PIPELINE:
    return execute_pipeline(shell, node->pipeline)

status = execute_node(shell, node->left)
shell->last_status = status

si node est NODE_AND et status == 0:
    return execute_node(shell, node->right)

si node est NODE_OR et status != 0:
    return execute_node(shell, node->right)

return status
```

## 19. Short-circuit

Le short-circuit est le comportement principal de `&&` et `||`.

### 19.1 AND

Commande:

```sh
A && B
```

Regle:

```text
Executer A.
Si A reussit, executer B.
Si A echoue, ne pas executer B.
```

En status:

```text
A retourne 0
    B est execute

A retourne non-zero
    B est saute
```

Exemples:

```sh
true && echo ok
```

affiche:

```text
ok
```

```sh
false && echo ok
```

n'affiche rien, car `echo ok` est saute.

### 19.2 OR

Commande:

```sh
A || B
```

Regle:

```text
Executer A.
Si A echoue, executer B.
Si A reussit, ne pas executer B.
```

En status:

```text
A retourne 0
    B est saute

A retourne non-zero
    B est execute
```

Exemples:

```sh
true || echo fail
```

n'affiche rien.

```sh
false || echo fail
```

affiche:

```text
fail
```

## 20. Status avec AND/OR

Le status d'un groupe logique est le status de la derniere branche executee.

Exemple:

```sh
true && false
```

`true` reussit, donc `false` est execute. Status final:

```text
1
```

Exemple:

```sh
false && true
```

`false` echoue, donc `true` est saute. Status final:

```text
1
```

Exemple:

```sh
false || true
```

`false` echoue, donc `true` est execute. Status final:

```text
0
```

Exemple:

```sh
true || false
```

`true` reussit, donc `false` est saute. Status final:

```text
0
```

Dans le code, apres avoir execute la branche gauche:

```c
shell->last_status = status;
```

Comme ca, le shell garde le status de ce qui vient d'etre execute.

## 21. Parentheses et execution

Les parentheses ne lancent pas un nouveau processus dans ce projet. Elles servent
surtout a grouper l'arbre syntaxique.

Exemple:

```sh
(false || echo ok) && echo done
```

Arbre:

```text
        AND
       /   \
      OR    echo done
     /  \
 false  echo ok
```

Execution:

```text
1. execute OR
2. false echoue
3. echo ok s'execute
4. le OR retourne 0
5. AND voit 0
6. echo done s'execute
```

Sortie:

```text
ok
done
```

## 22. Wildcard *

Fichiers:

```text
srcs_bonus/expander/expand_wildcard_bonus.c
srcs_bonus/expander/expand_wildcard_argv_bonus.c
srcs_bonus/expander/expander_bonus.c
```

Feature:

```text
* dans les arguments
```

Exemples:

```sh
echo *
echo *.c
echo minishell*
```

Le wildcard est gere pendant l'expansion des argv, pas pendant le lexer.

## 23. has_unquoted_star

Fonction:

```c
int	has_unquoted_star(const char *s);
```

Role:

```text
Savoir si un argument contenait un * non quote.
```

Exemples:

```sh
echo *
```

Ici `*` est actif.

```sh
echo "*"
```

Ici `*` est quote, donc literal.

```sh
echo '*'
```

Ici `*` est quote, donc literal.

La fonction suit un etat de quotes:

```text
state = 0
    hors quotes

state = 1
    dans simples quotes

state = 2
    dans doubles quotes
```

Elle retourne 1 seulement si elle voit `*` avec:

```text
state == 0
```

## 24. Pourquoi marquer les wildcards avant expand_vars

Dans `expander_bonus.c`, la fonction:

```c
mark_and_expand_argv
```

fait deux choses:

```text
1. flags[i] = has_unquoted_star(cmd->argv[i])
2. expand_argv_slot(&cmd->argv[i], shell)
```

Le point important:

```text
Le code decide si un argument doit etre globbe AVANT de modifier l'argument.
```

Donc cette implementation globbe seulement les `*` qui etaient presents
litteralement dans l'argument original et qui n'etaient pas quotes.

Exemple:

```sh
echo *.c
```

Le `*` est dans la source, donc il est marque.

Exemple:

```sh
export X="*.c"
echo $X
```

Dans cette implementation, le `*` vient de l'expansion de `$X`, donc il n'etait
pas dans l'argument original. Il ne sera pas marque par `has_unquoted_star`.

Attention:

```text
Bash peut appliquer le pathname expansion apres certaines expansions non
quotees. Ce projet fait un choix plus simple: il globbe les * presents dans
la source originale.
```

C'est important de savoir l'expliquer si quelqu'un teste ce cas.

## 25. wildcard_match

Fonction:

```c
int	wildcard_match(const char *pat, const char *name);
```

Role:

```text
Dire si un nom de fichier correspond a un pattern avec *.
```

Exemples:

```text
pattern: *.c
name:    main.c
match:   oui

pattern: *.c
name:    main.h
match:   non

pattern: a*
name:    abc
match:   oui

pattern: a*
name:    bbc
match:   non
```

Le `*` veut dire:

```text
zero ou plusieurs caracteres
```

Donc:

```text
a*c
```

matche:

```text
ac
abc
axyzc
```

mais pas:

```text
abx
```

## 26. Algorithme de wildcard_match

L'idee recursive:

```text
si le pattern est fini:
    match seulement si le nom est fini aussi

si le pattern commence par *:
    essayer deux possibilites:
        * vaut zero caractere
        * mange un caractere de name

sinon:
    les caracteres courants doivent etre egaux
    puis on continue sur le reste
```

Exemple:

```text
pattern = *.c
name    = main.c
```

Le `*` peut manger:

```text
main
```

puis il reste:

```text
.c
```

qui correspond a la fin de `main.c`.

## 27. glob_cwd

Fonction:

```c
char	**glob_cwd(const char *pattern);
```

Role:

```text
ouvrir le dossier courant
lire ses entrees avec readdir
tester chaque nom avec wildcard_match
retourner un tableau de matches tries
```

Le wildcard du projet cherche seulement dans:

```text
.
```

Donc il ne gere pas vraiment:

```sh
srcs/*.c
```

Le commentaire du code dit que le sujet limite le wildcard au dossier courant.

## 28. Dotfiles

Comme bash par defaut:

```sh
echo *
```

ne matche pas les fichiers caches qui commencent par:

```text
.
```

Exemple:

```text
.env
.gitignore
```

ne sont pas pris par:

```sh
echo *
```

Pour matcher des fichiers caches, le pattern doit commencer par `.`

```sh
echo .*
```

Dans le code:

```text
si entry commence par .
et pattern ne commence pas par .
    on skip
```

## 29. No match policy

Si aucun fichier ne correspond:

```sh
echo no_match_*.zz
```

alors le pattern reste literal:

```text
no_match_*.zz
```

Le code fait:

```text
glob_cwd retourne NULL si aucun match
process_slot duplique le slot original
```

Donc pas de match ne veut pas dire erreur.

## 30. Tri des wildcards

Les resultats sont tries alphabetiquement.

Exemple:

Si le dossier contient:

```text
b.c
a.c
c.c
```

Alors:

```sh
echo *.c
```

doit donner:

```text
a.c b.c c.c
```

Le code utilise un tri simple sur le tableau de strings.

## 31. Pourquoi reconstruire argv

Un argument peut devenir plusieurs arguments.

Exemple:

```sh
echo *.c
```

Avant wildcard:

```text
argv = ["echo", "*.c", NULL]
```

Si le dossier contient:

```text
main.c
lexer.c
parser.c
```

Apres wildcard:

```text
argv = ["echo", "lexer.c", "main.c", "parser.c", NULL]
```

Le nombre d'arguments change.

Comme le sujet interdit `realloc`, le code ne grossit pas `argv` en place.

Il fait:

```text
creer une liste temporaire
ajouter les strings finales dedans
compter la liste
allouer un nouveau char **
transferer les strings dans le nouveau argv
free l'ancien argv
installer le nouveau argv
```

Fichier:

```text
srcs_bonus/expander/expand_wildcard_argv_bonus.c
```

## 32. expand_wildcards_in_argv

Fonction:

```c
int	expand_wildcards_in_argv(t_cmd *cmd, int *flags);
```

Role:

```text
Remplacer les argv marques par leurs matches wildcard.
```

`flags[i]` signifie:

```text
1
    l'argument original avait un * non quote

0
    pas de wildcard actif
```

Exemple:

```sh
echo *.c "*.h" test
```

Avant expansion:

```text
argv[0] = echo
argv[1] = *.c      flags[1] = 1
argv[2] = "*.h"    flags[2] = 0
argv[3] = test     flags[3] = 0
```

Apres strip quotes et wildcard:

```text
argv[0] = echo
argv[1..n] = fichiers .c
argv[...] = *.h
argv[...] = test
```

Le `"*.h"` devient `*.h` sans quotes, mais il ne globbe pas parce qu'il etait
quote dans la source.

## 33. Limites du wildcard dans cette implementation

Supporte:

```text
*
*.c
a*
a*b
.*
```

Ne supporte pas:

```text
?
[]
{}
**
recherche recursive
dir/*.c
```

Autre limite:

```text
Le code alloue un tableau de 1024 matches.
Donc il garde au maximum 1023 matches.
```

C'est suffisant pour un projet 42, mais ce n'est pas un glob complet de shell
professionnel.

## 34. Comparaison execution mandatory / bonus

Mandatory:

```text
execute_pipeline(cmds)
```

Bonus:

```text
execute_node(tree)
```

Mais attention:

```text
execute_node finit toujours par appeler execute_pipeline sur les feuilles.
```

Donc tout le code mandatory d'execution reste utile:

```text
builtins
redirections
heredocs
fork
execve
pipes
waitpid
status
```

Le bonus ajoute seulement une couche au-dessus:

```text
est-ce que je dois executer cette pipeline ou la sauter ?
```

## 35. Exemple complet 1: true && echo ok

Commande:

```sh
true && echo ok
```

Tokens:

```text
WORD("true")
TOK_AND
WORD("echo")
WORD("ok")
```

Parse:

```text
parse_expression
    left = parse_atom -> NODE_PIPELINE(true)
    voit TOK_AND
    right = parse_atom -> NODE_PIPELINE(echo ok)
    left = NODE_AND(left, right)
```

Arbre:

```text
        AND
       /   \
   true   echo ok
```

Expansion:

```text
expand_tree sur true
expand_tree sur echo ok
```

Execution:

```text
execute true -> status 0
AND voit status 0
execute echo ok
```

Sortie:

```text
ok
```

## 36. Exemple complet 2: false && echo no || echo yes

Commande:

```sh
false && echo no || echo yes
```

Comme `&&` et `||` ont la meme priorite, lecture gauche vers droite:

```text
(false && echo no) || echo yes
```

Arbre:

```text
        OR
       /  \
     AND   echo yes
    /   \
false  echo no
```

Execution:

```text
execute false -> status 1
AND voit status != 0
AND saute echo no
AND retourne 1
OR voit status != 0
OR execute echo yes
```

Sortie:

```text
yes
```

Status final:

```text
0
```

## 37. Exemple complet 3: parentheses

Commande:

```sh
false && (echo no || echo yes)
```

Arbre:

```text
        AND
       /   \
  false     OR
           /  \
      echo no echo yes
```

Execution:

```text
execute false -> status 1
AND voit status != 0
AND saute toute la branche droite
```

Donc:

```text
echo no n'est pas execute
echo yes n'est pas execute
```

Sortie:

```text
rien
```

Status final:

```text
1
```

## 38. Exemple complet 4: wildcard

Commande:

```sh
echo *.c
```

Supposons que le dossier contient:

```text
main.c
lexer.c
README.md
```

Tokens:

```text
WORD("echo")
WORD("*.c")
```

Parse:

```text
NODE_PIPELINE
    argv = ["echo", "*.c", NULL]
```

Expansion:

```text
has_unquoted_star("*.c") -> 1
expand_vars / strip_quotes
glob_cwd("*.c")
matches = ["lexer.c", "main.c"]
argv reconstruit
```

Execution:

```text
echo lexer.c main.c
```

## 39. Exemple complet 5: wildcard quote

Commande:

```sh
echo "*.c"
```

Tokens:

```text
WORD("echo")
WORD("\"*.c\"")
```

Expansion:

```text
has_unquoted_star("\"*.c\"") -> 0
strip_quotes -> *.c
pas de glob
```

Execution:

```text
echo "*.c" sans les quotes syntaxiques
```

Sortie:

```text
*.c
```

## 40. Questions classiques de correction

### Pourquoi utiliser un arbre dans le bonus ?

Parce que `&&`, `||` et les parentheses creent une structure logique. Il faut
representer des branches gauche/droite et des sous-groupes.

### Les pipes sont-ils des nodes de l'arbre ?

Non. Les pipes restent dans une `t_cmd list` a l'interieur d'une feuille
`NODE_PIPELINE`.

### C'est quoi un leaf node ?

Une feuille de l'arbre. Ici, c'est un `NODE_PIPELINE`.

### C'est quoi un inner node ?

Un noeud interne. Ici, c'est `NODE_AND` ou `NODE_OR`.

### Comment les parentheses donnent la priorite ?

`parse_atom` voit `(`, appelle recursivement `parse_expression`, puis attend
`)`. Donc tout ce qui est entre parentheses devient un bloc complet avant que
le parseur continue.

### Quelle priorite entre && et || ?

Meme priorite, gauche vers droite.

### Comment marche le short-circuit ?

```text
A && B
    B s'execute seulement si A retourne 0.

A || B
    B s'execute seulement si A retourne non-zero.
```

### Quand les wildcards sont-ils traites ?

Pendant l'expansion des argv, apres avoir detecte les `*` non quotes dans les
arguments originaux.

### Pourquoi `*.c` peut devenir plusieurs arguments ?

Parce qu'un pattern peut matcher plusieurs fichiers. Donc il faut reconstruire
`argv`.

### Est-ce que `*` dans les quotes expand ?

Non.

```sh
echo "*"
echo '*'
```

affichent:

```text
*
```

### Est-ce que `*` matche les fichiers caches ?

Seulement si le pattern commence par `.`.

```sh
echo *
```

ne match pas `.env`.

```sh
echo .*
```

peut matcher `.env`.

## 41. Phrases d'oral pretes

Phrase 1:

```text
La partie bonus ajoute une couche d'arbre syntaxique au-dessus du pipeline
mandatory. Les feuilles de l'arbre sont des pipelines classiques et les noeuds
internes representent && ou ||.
```

Phrase 2:

```text
Le parser bonus utilise parse_expression pour relier les blocs avec && et ||,
et parse_atom pour gerer soit un pipeline, soit une expression entre
parentheses.
```

Phrase 3:

```text
Les parentheses ont priorite parce que parse_atom les parse recursivement comme
un bloc complet avant de rendre la main a parse_expression.
```

Phrase 4:

```text
&& et || ont la meme priorite dans ce projet: parse_expression les traite dans
une seule boucle, donc ils sont associes de gauche a droite.
```

Phrase 5:

```text
execute_node parcourt l'arbre. Pour une feuille, il appelle execute_pipeline.
Pour un AND, il execute la droite seulement si la gauche reussit. Pour un OR,
il execute la droite seulement si la gauche echoue.
```

Phrase 6:

```text
Les wildcards sont detectes avant l'expansion des variables, puis argv est
reconstruit si un argument marque correspond a plusieurs fichiers.
```

## 42. Ordre conseille pour lire le bonus

Lis dans cet ordre:

```text
1. minishell_bonus.h
2. srcs_bonus/core/shell_loop_bonus.c
3. srcs_bonus/lexer/lexer_bonus.c
4. srcs_bonus/lexer/lexer_operators_bonus.c
5. srcs_bonus/lexer/lexer_word_bonus.c
6. srcs_bonus/parser/parser_syntax_bonus.c
7. srcs_bonus/parser/parser_syntax_check_bonus.c
8. srcs_bonus/parser/parser_bonus.c
9. srcs_bonus/parser/parser_tree_bonus.c
10. srcs_bonus/parser/parser_node_bonus.c
11. srcs_bonus/expander/expander_tree_bonus.c
12. srcs_bonus/expander/expander_bonus.c
13. srcs_bonus/expander/expand_wildcard_bonus.c
14. srcs_bonus/expander/expand_wildcard_argv_bonus.c
15. srcs_bonus/executor/executor_node_bonus.c
```

Pourquoi cet ordre ?

```text
Tu vois d'abord les nouveaux types.
Puis le nouveau flux.
Puis les nouveaux tokens.
Puis la validation.
Puis la construction de l'arbre.
Puis l'expansion de l'arbre.
Puis l'execution de l'arbre.
Puis le wildcard.
```

## 43. Resume final

Le bonus ajoute deux grandes idees:

```text
1. AST / arbre syntaxique
    pour gerer &&, || et parentheses.

2. Wildcard expansion
    pour transformer * en noms de fichiers du dossier courant.
```

Le mandatory executait directement une liste de commandes:

```text
t_cmd list
```

Le bonus execute un arbre:

```text
t_node tree
```

Mais les feuilles de cet arbre restent des pipelines mandatory:

```text
NODE_PIPELINE -> t_cmd list -> execute_pipeline
```

Donc le bonus ne remplace pas le mandatory. Il ajoute une couche au-dessus.

La phrase la plus importante:

```text
Le bonus parse une expression logique en arbre, expand chaque pipeline feuille,
puis execute l'arbre avec short-circuit. Les wildcards sont traites pendant
l'expansion des argv en reconstruisant argv quand un * matche plusieurs fichiers.
```
