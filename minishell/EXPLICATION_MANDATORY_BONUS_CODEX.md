# Explication detaillee du minishell: mandatory et bonus

Ce fichier est une fiche de comprehension. Le but n'est pas seulement de savoir
"ce que fait le code", mais de pouvoir l'expliquer a quelqu'un pendant une
correction.

Le projet contient deux versions:

- `srcs/` + `minishell.h`: partie mandatory.
- `srcs_bonus/` + `minishell_bonus.h`: partie bonus.

Le mandatory gere un shell classique avec commandes, pipes, redirections,
expansion, builtins, signaux et heredocs.

Le bonus reprend tout ca, puis ajoute:

- `&&`
- `||`
- parentheses `( ... )`
- wildcard `*`

## 1. Idee globale du mandatory

Un shell est une boucle:

```text
afficher un prompt
lire une ligne
transformer la ligne en structure exploitable
executer cette structure
recommencer
```

Dans ce projet, une ligne utilisateur suit ce chemin:

```text
line brute
   |
   v
lex
   |
   v
t_token list
   |
   v
parse
   |
   v
t_cmd list
   |
   v
expand
   |
   v
t_cmd list modifiee
   |
   v
execute
   |
   v
status final dans shell->last_status
```

La phrase a retenir:

```text
Le mandatory transforme une ligne en tokens, puis en commandes,
puis expand les mots, puis execute les commandes.
```

## 2. Les fichiers importants mandatory

```text
minishell.h
srcs/core/main.c
srcs/core/shell_loop.c
srcs/lexer/
srcs/parser/
srcs/expander/
srcs/executor/
srcs/builtins/
srcs/env/
srcs/signals/
srcs/error/
```

Le fichier `minishell.h` est la carte du projet. Il contient:

- les includes;
- les defines;
- les structures;
- les enums;
- les prototypes.

Quand tu dois comprendre une fonction, commence souvent par regarder son
prototype dans `minishell.h`.

## 3. Les structures mandatory

### t_shell

```c
typedef struct s_shell
{
	t_list	*env;
	int		last_status;
	int		should_exit;
}	t_shell;
```

Cette structure represente l'etat global du shell.

```text
env
    Liste chainee de variables d'environnement.

last_status
    Valeur du dernier status, donc ce que doit afficher `$?`.

should_exit
    Passe a 1 quand le builtin exit demande au shell de quitter.
```

Pourquoi elle est importante:

- elle est creee dans `main`;
- elle est passee a presque toutes les couches;
- elle permet aux builtins de modifier l'environnement;
- elle permet a l'expander de connaitre `$?`;
- elle permet au shell de quitter proprement.

### t_token

```c
typedef struct s_token
{
	t_tok_type		type;
	char			*value;
	struct s_token	*next;
}	t_token;
```

Un token est un morceau de la ligne utilisateur.

Exemple:

```sh
echo hello | wc -c
```

donne mentalement:

```text
WORD("echo")
WORD("hello")
PIPE
WORD("wc")
WORD("-c")
```

Les types mandatory:

```c
TOK_WORD
TOK_PIPE
TOK_REDIR_IN
TOK_REDIR_OUT
TOK_REDIR_APPEND
TOK_HEREDOC
```

### t_redir

```c
typedef struct s_redir
{
	t_tok_type		type;
	char			*target;
	int				quoted;
	int				fd;
	struct s_redir	*next;
}	t_redir;
```

Une redirection est liee a une commande.

Exemples:

```sh
cat < input.txt
echo hello > out.txt
echo hello >> out.txt
cat << EOF
```

Champs importants:

```text
type
    Type de redirection: <, >, >>, <<.

target
    Nom du fichier, ou delimiter pour heredoc.

quoted
    Sert surtout pour heredoc. Si le delimiter est quote,
    le contenu du heredoc ne doit pas expand les variables.

fd
    Sert pour heredoc. Le contenu du heredoc est prepare dans un pipe,
    puis le fd est applique comme entree standard.
```

### t_cmd

```c
typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	struct s_cmd	*next;
}	t_cmd;
```

Une `t_cmd` represente une commande dans un pipeline.

Exemple:

```sh
cat file.txt | grep hello > out.txt
```

devient:

```text
cmd1:
    argv = ["cat", "file.txt", NULL]
    redirs = NULL
    next = cmd2

cmd2:
    argv = ["grep", "hello", NULL]
    redirs = [TOK_REDIR_OUT, "out.txt"]
    next = NULL
```

Le champ `next` sert a enchainer les commandes d'un pipe.

## 4. Mandatory: main.c

Fichier:

```text
srcs/core/main.c
```

Role:

```text
initialiser le shell
lancer la boucle principale
nettoyer a la fin
retourner le dernier status
```

Flux simplifie:

```c
shell.env = env_init(envp);
shell.last_status = 0;
shell.should_exit = 0;
signals_setup_interactive();
shell_loop(&shell);
env_free(&shell.env);
rl_clear_history();
return (shell.last_status);
```

Ce qu'il faut savoir expliquer:

- `envp` vient de `main(int argc, char **argv, char **envp)`.
- Le shell copie l'environnement dans sa propre liste.
- `last_status` commence a 0.
- `should_exit` commence a 0.
- `shell_loop` recoit l'adresse de `shell` pour modifier son contenu.
- Le programme retourne `shell.last_status`, comme un vrai shell.

## 5. Mandatory: shell_loop.c

Fichier:

```text
srcs/core/shell_loop.c
```

C'est le coeur interactif.

La boucle fait:

```text
tant que should_exit == 0:
    installer les signaux interactifs
    lire une ligne avec readline
    gerer Ctrl-C
    gerer Ctrl-D
    si la ligne n'est pas vide:
        add_history
        dispatch_line
    free(line)
```

Le vrai pipeline mandatory est dans cette logique:

```c
err = lex(line, &tokens);
err = parse(tokens, &cmds);
expand_pipeline(shell, cmds);
shell->last_status = execute_pipeline(shell, cmds);
```

Ce qu'il faut savoir expliquer:

- `readline` alloue une chaine, donc il faut `free(line)`.
- Une ligne vide ne doit pas etre executee.
- `Ctrl-D` donne `line == NULL`, donc on sort de la boucle.
- `Ctrl-C` met le status a `130`.
- Les tokens sont liberes apres le parse.
- Les commandes sont liberees apres execution.

## 6. Mandatory: lexer

Fichiers:

```text
srcs/lexer/lexer.c
srcs/lexer/lexer_operators.c
srcs/lexer/lexer_word.c
srcs/lexer/token_utils.c
```

Role:

```text
transformer une chaine brute en liste de tokens
```

Exemple:

```sh
echo "hello $USER" > out.txt
```

devient:

```text
WORD("echo")
WORD("\"hello $USER\"")
REDIR_OUT
WORD("out.txt")
```

Le lexer ne fait pas:

- l'expansion de `$USER`;
- la suppression des quotes;
- la validation de syntaxe globale;
- l'execution.

Il fait seulement:

```text
lire caractere par caractere
detecter les mots
detecter les operateurs
creer des t_token
```

Important:

- `<<` doit etre reconnu avant `<`.
- `>>` doit etre reconnu avant `>`.
- Les quotes restent dans les mots, car l'expander en a besoin plus tard.

Exemple:

```sh
echo '$USER'
```

Le lexer garde `'$USER'`. Il ne sait pas encore que les simples quotes bloquent
l'expansion. C'est le role de l'expander.

## 7. Mandatory: parser

Fichiers:

```text
srcs/parser/parser.c
srcs/parser/parser_syntax.c
srcs/parser/parser_command.c
srcs/parser/parser_utils.c
```

Role:

```text
transformer les tokens en liste de t_cmd
```

Le parser comprend la structure d'une commande.

Exemple:

```sh
cat file.txt | grep hello > out.txt
```

Tokens:

```text
WORD(cat) WORD(file.txt) PIPE WORD(grep) WORD(hello) REDIR_OUT WORD(out.txt)
```

Commandes:

```text
cmd1:
    argv = ["cat", "file.txt", NULL]

cmd2:
    argv = ["grep", "hello", NULL]
    redirs = [> out.txt]
```

Le parser fait aussi une validation syntaxique.

Exemples invalides:

```sh
| ls
ls |
echo >
cat <
echo hello >>
```

Ce qu'il faut savoir expliquer:

- Une redirection doit etre suivie d'un `WORD`.
- Un pipe ne peut pas etre au debut ou a la fin.
- Deux pipes d'affilee sont invalides en mandatory.
- Le parser cree `argv`.
- Le parser cree la liste de redirections.
- Le parser ne fait pas l'expansion.

Pourquoi le parser compte les mots:

```text
Le sujet interdit realloc.
Donc il compte d'abord le nombre d'arguments,
puis alloue argv a la bonne taille.
```

## 8. Mandatory: expander

Fichiers:

```text
srcs/expander/expander.c
srcs/expander/expand_var.c
srcs/expander/expand_dollar.c
srcs/expander/expand_quotes.c
```

Role:

```text
modifier les argv et les targets de redirection
en remplacant les variables et en retirant les quotes
```

Deux etapes par string:

```text
1. expand_vars
    remplace $VAR et $?

2. strip_quotes
    retire les quotes devenues inutiles
```

Exemples:

```sh
echo "$USER"
```

Resultat:

```text
$USER est remplace
les doubles quotes disparaissent
```

```sh
echo '$USER'
```

Resultat:

```text
$USER reste literal
les simples quotes disparaissent
```

```sh
echo $?
```

Resultat:

```text
$? est remplace par shell->last_status
```

Ce qu'il faut savoir expliquer:

- Les simples quotes bloquent l'expansion.
- Les doubles quotes autorisent l'expansion.
- Les quotes ne sont plus utiles apres expansion.
- L'expander remplace les chaines dans `cmd->argv`.
- Il modifie aussi les targets des redirections.

Cas special heredoc:

```sh
cat << EOF
```

Pour un heredoc, il faut separer deux choses:

```text
1. le delimiter
2. le contenu du heredoc
```

Le delimiter ne se comporte pas comme un nom de fichier normal: on ne fait pas
l'expansion `$VAR` dessus. Le code fait surtout une suppression de quotes pour
obtenir le vrai mot de fin.

Exemples:

```sh
cat << EOF
cat << "EOF"
cat << 'EOF'
```

Dans les trois cas, le mot qui termine le heredoc est:

```text
EOF
```

Mais les quotes changent le comportement du contenu. Si le delimiter etait
quote dans la commande:

```sh
cat << "EOF"
```

alors le contenu du heredoc ne doit pas expand les variables.

Attention: ici, "quote" veut dire simple quote OU double quote.
C'est different d'un argument normal.

Argument normal:

```sh
echo "$USER"
```

`$USER` est expanse, car les doubles quotes autorisent l'expansion.

Delimiter de heredoc:

```sh
cat << "EOF"
```

Les doubles quotes ne veulent pas dire "expand". Elles servent a marquer le
delimiter comme quote, donc le contenu du heredoc devient literal.

Ces formes desactivent toutes l'expansion dans le contenu du heredoc:

```sh
cat << 'EOF'
cat << "EOF"
cat << EO"F"
cat << EO'F'
```

Donc:

```sh
cat << EOF
$USER
EOF
```

affiche la valeur de `$USER`.

Alors que:

```sh
cat << "EOF"
$USER
EOF
```

affiche litteralement `$USER`.

## 9. Mandatory: executor

Fichiers:

```text
srcs/executor/executor.c
srcs/executor/executor_dispatch.c
srcs/executor/executor_external.c
srcs/executor/executor_pipeline.c
srcs/executor/executor_redir.c
srcs/executor/executor_heredoc.c
srcs/executor/executor_path.c
```

Role:

```text
executer la t_cmd list et retourner un status
```

La fonction principale est:

```c
execute_pipeline(shell, cmds)
```

Elle decide quoi faire:

```text
pas de commande
    retourner 0

heredoc
    preparer les heredocs avant execution

plusieurs commandes
    lancer un pipeline

commande vide avec redirection
    appliquer seulement la redirection

builtin seul
    executer dans le parent

commande externe
    fork + execve
```

### Pourquoi les builtins sont speciaux

Certains builtins doivent modifier le shell lui-meme.

Exemple:

```sh
cd /tmp
```

Si `cd` etait execute dans un enfant, le parent ne changerait pas de dossier.
Donc un builtin seul doit etre execute dans le processus parent.

Builtins concernes:

```text
cd
export
unset
exit
```

Les autres comme `echo`, `pwd`, `env` pourraient etre dans un enfant, mais le
code garde une logique commune pour les builtins seuls.

### Pourquoi sauvegarder stdin/stdout pour les builtins

Exemple:

```sh
pwd > out.txt
```

Le builtin `pwd` s'execute dans le parent. Si on fait `dup2` vers `out.txt`
sans restaurer, le shell garderait sa sortie standard vers le fichier.

Donc:

```text
save_stdfds
apply_redirs
dispatch_builtin
restore_stdfds
```

### Commande externe

Exemple:

```sh
ls -l
```

Flux:

```text
fork
    enfant:
        appliquer redirections
        chercher le path
        execve

    parent:
        attendre avec waitpid
        convertir le status
```

### Pipeline

Exemple:

```sh
ls | wc -l
```

Flux mental:

```text
creer un pipe
fork pour ls
    stdout de ls -> pipe write

fork pour wc
    stdin de wc -> pipe read

parent ferme les fds inutiles
parent attend les enfants
status final = status de la derniere commande
```

## 10. Mandatory: environment

Fichiers:

```text
srcs/env/env_init.c
srcs/env/env_get.c
srcs/env/env_set.c
srcs/env/env_unset.c
srcs/env/env_to_array.c
```

Role:

```text
gerer l'environnement interne du minishell
```

Au lieu d'utiliser directement `char **envp`, le shell convertit
l'environnement en liste chainee:

```text
t_list -> t_env_entry
```

Chaque entree:

```c
typedef struct s_env_entry
{
	char	*key;
	char	*value;
}	t_env_entry;
```

Pourquoi une liste:

- `export` ajoute ou modifie;
- `unset` supprime;
- pas besoin de `realloc`;
- libft fournit deja les listes.

Fonctions importantes:

```text
env_init
    copie envp dans une liste.

env_get
    recupere une valeur.

env_set
    ajoute ou modifie une variable.

env_unset
    supprime une variable.

env_to_array
    reconstruit un char ** pour execve.
```

Pourquoi `env_to_array` existe:

```text
execve attend un char **envp.
Mais le shell stocke env en liste.
Donc avant execve, il faut reconstruire le format KEY=VALUE.
```

## 11. Mandatory: builtins

Fichiers:

```text
srcs/builtins/builtin_echo.c
srcs/builtins/builtin_pwd.c
srcs/builtins/builtin_env.c
srcs/builtins/builtin_cd.c
srcs/builtins/builtin_export.c
srcs/builtins/builtin_unset.c
srcs/builtins/builtin_exit.c
```

Tous les builtins ont une signature proche:

```c
int	builtin_xxx(t_shell *shell, char **args);
```

Ils retournent un status:

```text
0 = succes
non-zero = erreur
```

### echo

Gere:

```sh
echo hello
echo -n hello
echo -n -n hello
```

### pwd

Affiche le dossier courant avec `getcwd`.

### env

Affiche les variables avec une valeur.

### cd

Change le dossier courant.

Cas:

```sh
cd
cd path
cd a b
```

Met a jour:

```text
PWD
OLDPWD
```

### export

Ajoute ou modifie une variable.

Exemples:

```sh
export A=hello
export A
export A=
```

### unset

Supprime une variable.

```sh
unset A
```

### exit

Demande au shell de quitter.

Important:

```text
Le builtin exit ne doit pas appeler exit() directement dans le parent.
Il met shell->should_exit = 1.
La boucle principale sort proprement.
```

## 12. Mandatory: signals

Fichiers:

```text
srcs/signals/signals_interactive.c
srcs/signals/signals_heredoc.c
```

Le projet utilise une globale autorisee:

```c
extern volatile sig_atomic_t	g_signal;
```

Cette ligne se lit en plusieurs morceaux:

```text
extern
    La variable est declaree ici, mais elle est definie dans un fichier .c.
    Le .h dit seulement: "cette variable existe quelque part".

volatile
    Le compilateur ne doit pas supposer que cette variable reste stable.
    Elle peut changer a n'importe quel moment a cause d'un signal.

sig_atomic_t
    Type prevu pour une lecture/ecriture simple depuis un handler de signal.
    L'idee: une affectation comme `g_signal = SIGINT` ne sera pas coupee
    au milieu par un autre acces.
```

Dans le header:

```c
extern volatile sig_atomic_t	g_signal;
```

Dans un fichier `.c`, il doit y avoir la vraie definition:

```c
volatile sig_atomic_t	g_signal = 0;
```

Pourquoi:

```text
Un handler de signal doit faire le minimum.
Il pose une information dans g_signal.
Le programme principal lit cette information ensuite.
```

Exemple mental:

```text
Ctrl-C arrive
    |
    v
handler de signal: g_signal = SIGINT
    |
    v
shell_loop voit g_signal == SIGINT
    |
    v
shell->last_status = 130
```

Phrase d'oral:

```text
g_signal est la seule globale autorisee par le sujet. Le handler ecrit dedans
pour signaler qu'un signal est arrive, et la boucle principale la lit ensuite.
volatile evite les optimisations dangereuses, et sig_atomic_t est le type
adapte pour une variable modifiee dans un handler.
```

Attention:

```text
sig_atomic_t ne veut pas dire que tout est "thread-safe".
Il faut l'utiliser pour des operations tres simples:
    lire une valeur
    ecrire une valeur

Dans un handler, il ne faut pas faire de gros traitement, pas de malloc,
pas de printf, pas de free. On pose juste un drapeau, puis le vrai code
reagit plus tard dans la boucle principale.
```

Modes de signaux:

```text
interactive
    pendant readline.
    Ctrl-C affiche une nouvelle ligne et remet le prompt.
    Ctrl-\ est ignore.

waiting
    pendant que le parent attend un enfant.
    Le parent ignore certains signaux.
    L'enfant a ses signaux par defaut.

heredoc
    pendant la lecture d'un heredoc.
    Ctrl-C doit annuler proprement le heredoc.
```

Status important:

```text
Ctrl-C = 130
```

Car convention bash:

```text
128 + SIGINT(2) = 130
```

## 13. Mandatory: heredoc

Exemple:

```sh
cat << EOF
hello
EOF
```

Le heredoc est prepare avant l'execution de la commande.

Pourquoi avant:

```text
Si Ctrl-C annule le heredoc, aucune commande ne doit etre lancee.
```

Flux:

```text
parser cree une redirection TOK_HEREDOC
expander retire les quotes du delimiter
expander marque r->quoted si le delimiter etait quote
executor prepare le contenu
le contenu est mis dans un pipe
le fd de lecture est stocke dans t_redir
apply_redirs met ce fd sur stdin
```

Cas important:

```sh
cat << EOF
$USER
EOF
```

Variables expansees.

```sh
cat << "EOF"
$USER
EOF
```

Variables non expansees.

Important:

```text
EOF et "EOF" donnent le meme delimiter final: EOF.
La difference est uniquement sur l'expansion du contenu.
```

## 14. Mandatory: status

Le status final est tres important.

Regles principales:

```text
commande reussie
    0

erreur generale
    souvent 1

erreur syntaxe
    2

commande introuvable
    127

commande non executable
    126

Ctrl-C
    130

pipeline
    status de la derniere commande
```

Le status est stocke ici:

```c
shell->last_status
```

Et il est lu par:

```sh
echo $?
```

## 15. Idee globale du bonus

Le bonus reprend le mandatory, mais il change la structure apres le parse.

Mandatory:

```text
tokens -> t_cmd list -> execute_pipeline
```

Bonus:

```text
tokens -> t_node tree -> execute_node
```

Pourquoi un arbre:

```text
Parce que &&, || et parentheses creent une expression logique.
Une simple liste de commandes ne suffit plus.
```

Exemple:

```sh
echo A && echo B || echo C
```

Arbre mental:

```text
        OR
       /  \
     AND  echo C
    /   \
echo A  echo B
```

Les feuilles sont des pipelines classiques.

## 16. Bonus: nouveaux tokens

Dans `minishell_bonus.h`, les tokens mandatory restent presents, mais on ajoute:

```c
TOK_AND
TOK_OR
TOK_LPAREN
TOK_RPAREN
```

Ils correspondent a:

```text
&&
||
(
)
```

Le lexer bonus doit donc reconnaitre plus d'operateurs.

Exemples:

```sh
echo a && echo b
echo a || echo b
(echo a)
```

Un `&` seul est invalide, car le projet ne gere pas les processus en arriere-plan.

## 17. Bonus: t_node

Nouvelle structure:

```c
typedef enum e_node_type
{
	NODE_PIPELINE,
	NODE_AND,
	NODE_OR,
}	t_node_type;
```

```c
typedef struct s_node
{
	t_node_type		type;
	t_cmd			*pipeline;
	struct s_node	*left;
	struct s_node	*right;
}	t_node;
```

Signification:

```text
NODE_PIPELINE
    Feuille de l'arbre.
    Contient une t_cmd list classique.

NODE_AND
    Noeud interne pour &&.
    Contient left et right.

NODE_OR
    Noeud interne pour ||.
    Contient left et right.
```

Exemple:

```sh
cmd1 && cmd2
```

devient:

```text
NODE_AND
    left  = NODE_PIPELINE(cmd1)
    right = NODE_PIPELINE(cmd2)
```

## 18. Bonus: parser tree

Fichiers:

```text
srcs_bonus/parser/parser_bonus.c
srcs_bonus/parser/parser_tree_bonus.c
srcs_bonus/parser/parser_node_bonus.c
srcs_bonus/parser/parser_syntax_bonus.c
srcs_bonus/parser/parser_syntax_check_bonus.c
```

Grammaire simplifiee:

```text
expression := atom (op atom)*
atom       := pipeline | '(' expression ')'
pipeline   := command ('|' command)*
op         := && | ||
```

Ca veut dire:

```text
Une expression est une suite d'atomes separes par && ou ||.
Un atome peut etre un pipeline normal ou une expression entre parentheses.
```

### Precedence de && et ||

Dans ce projet, comme bash:

```text
&& et || ont la meme priorite
ils sont lus de gauche a droite
```

Donc:

```sh
a && b || c
```

veut dire:

```text
(a && b) || c
```

Pas:

```text
a && (b || c)
```

Le fichier important pour ca:

```text
srcs_bonus/parser/parser_tree_bonus.c
```

Il fait un fold de gauche a droite:

```text
left = parse_atom()
tant que prochain token est && ou ||:
    op = token
    right = parse_atom()
    left = node(op, left, right)
```

## 19. Bonus: parentheses

Les parentheses forcent un groupe.

Exemple:

```sh
false && echo no || echo yes
```

Lu comme:

```text
(false && echo no) || echo yes
```

Mais:

```sh
false && (echo no || echo yes)
```

Ici, la partie entre parentheses est un sous-arbre.

La fonction importante:

```c
parse_atom
```

Elle fait:

```text
si token == '(':
    consommer '('
    parse_expression
    attendre ')'
sinon:
    parse_pipeline
```

## 20. Bonus: execute_node

Fichier:

```text
srcs_bonus/executor/executor_node_bonus.c
```

Role:

```text
parcourir l'arbre et executer les noeuds selon leur type
```

Pseudo-code:

```text
execute_node(node):
    si node est NULL:
        return 0

    si node est NODE_PIPELINE:
        return execute_pipeline(node->pipeline)

    status = execute_node(node->left)

    si node est NODE_AND:
        si status == 0:
            return execute_node(node->right)
        sinon:
            return status

    si node est NODE_OR:
        si status != 0:
            return execute_node(node->right)
        sinon:
            return status
```

Exemple `&&`:

```sh
true && echo ok
```

```text
true retourne 0
donc echo ok est execute
```

```sh
false && echo ok
```

```text
false retourne 1
donc echo ok est saute
```

Exemple `||`:

```sh
true || echo fail
```

```text
true retourne 0
donc echo fail est saute
```

```sh
false || echo fail
```

```text
false retourne 1
donc echo fail est execute
```

## 21. Bonus: expand_tree

Fichier:

```text
srcs_bonus/expander/expander_tree_bonus.c
```

Mandatory:

```text
expand_pipeline(cmds)
```

Bonus:

```text
expand_tree(tree)
```

Pourquoi:

```text
Le parseur bonus ne retourne plus directement une t_cmd list.
Il retourne un t_node tree.
Donc il faut parcourir l'arbre et expand chaque feuille pipeline.
```

Logique:

```text
si node est NODE_PIPELINE:
    expand_pipeline(node->pipeline)

sinon:
    expand_tree(node->left)
    expand_tree(node->right)
```

Attention utile a savoir:

```text
Dans cette implementation, l'expansion de tout l'arbre arrive avant l'execution.
Donc `$?` dans une branche droite est expanse avec l'ancien status,
pas avec le status de la branche gauche.
```

Exemple subtil:

```sh
false && echo $?
```

La branche droite ne s'execute pas, donc pas visible.

Mais pour comprendre le code:

```text
L'expansion n'est pas lazy.
Elle n'est pas faite juste avant chaque feuille.
Elle est faite avant execute_node.
```

## 22. Bonus: wildcard

Fichiers:

```text
srcs_bonus/expander/expand_wildcard_bonus.c
srcs_bonus/expander/expand_wildcard_argv_bonus.c
```

Feature:

```text
support de *
```

Exemples:

```sh
echo *
echo *.c
echo minishell*
```

Regles:

```text
*
    match zero ou plusieurs caracteres.

*.c
    match les fichiers qui finissent par .c.

a*
    match les fichiers qui commencent par a.
```

Pas supporte:

```text
?
[]
**
dir/*.c
```

Le wildcard cherche seulement dans le dossier courant.

### Quoted wildcard

```sh
echo "*"
echo '*'
```

Le `*` quote doit rester literal.

Le code utilise:

```c
has_unquoted_star
```

pour savoir si le `*` est vraiment actif.

### Dotfiles

Comme bash par defaut:

```sh
echo *
```

ne doit pas matcher les fichiers qui commencent par `.`.

Pour matcher les fichiers caches:

```sh
echo .*
```

### No match

Si aucun fichier ne matche:

```sh
echo no_match_*.zz
```

le pattern reste literal:

```text
no_match_*.zz
```

C'est le comportement bash sans `nullglob` ni `failglob`.

### Pourquoi reconstruire argv

Exemple:

```sh
echo *.c
```

Si le dossier contient:

```text
a.c
b.c
c.c
```

Alors un seul argument `*.c` devient trois arguments:

```text
echo a.c b.c c.c
```

Comme le nombre d'arguments change, on ne peut pas modifier `argv` en place.
Le code reconstruit donc un nouveau `argv`.

## 23. Bonus: shell_loop_bonus

Fichier:

```text
srcs_bonus/core/shell_loop_bonus.c
```

Il ressemble beaucoup au mandatory.

Mandatory:

```c
t_cmd *cmds;
parse(tokens, &cmds);
expand_pipeline(shell, cmds);
execute_pipeline(shell, cmds);
cmd_free_list(cmds);
```

Bonus:

```c
t_node *tree;
parse(tokens, &tree);
expand_tree(shell, tree);
execute_node(shell, tree);
node_free(tree);
```

Donc la boucle reste la meme. C'est la structure intermediaire qui change.

## 24. Comparaison mandatory vs bonus

```text
Mandatory
---------
line
 -> tokens
 -> t_cmd list
 -> expand_pipeline
 -> execute_pipeline

Bonus
-----
line
 -> tokens
 -> t_node tree
 -> expand_tree
 -> execute_node
```

Mandatory comprend:

```text
commandes simples
pipes
redirections
heredocs
variables
quotes
builtins
signaux
status
```

Bonus ajoute:

```text
&&
||
parentheses
wildcards
AST / arbre syntaxique
execution avec short-circuit
```

## 25. Exemples a savoir tracer

### Mandatory simple

```sh
echo "$USER" > out.txt
```

Trace:

```text
lexer:
    WORD echo
    WORD "$USER"
    REDIR_OUT
    WORD out.txt

parser:
    argv = ["echo", "\"$USER\"", NULL]
    redir = > out.txt

expander:
    "$USER" -> valeur de USER

executor:
    builtin echo dans le parent
    stdout redirige vers out.txt
    stdout restaure apres
```

### Mandatory pipeline

```sh
cat file.txt | grep hello | wc -l
```

Trace:

```text
parser cree 3 t_cmd liees par next
executor detecte cmds->next != NULL
run_pipeline fork 3 enfants
les pipes connectent stdout -> stdin
status final = status de wc
```

### Bonus AND

```sh
make && ./minishell
```

Trace:

```text
parser cree NODE_AND
left = make
right = ./minishell
execute_node execute make
si status == 0, execute ./minishell
sinon, saute ./minishell
```

### Bonus OR

```sh
grep hello missing.txt || echo not found
```

Trace:

```text
grep echoue
NODE_OR voit status != 0
echo not found est execute
```

### Bonus parentheses

```sh
(false || echo ok) && echo done
```

Trace:

```text
parentheses creent un sous-arbre
false echoue
OR execute echo ok
le groupe retourne 0
AND execute echo done
```

### Bonus wildcard

```sh
echo *.c
```

Trace:

```text
lexer garde WORD("*.c")
parser cree argv avec "*.c"
expander detecte star non quote
glob_cwd cherche les fichiers qui matchent
argv est reconstruit avec les resultats
executor lance echo avec les nouveaux arguments
```

## 26. Questions typiques en correction

### Pourquoi les quotes restent apres le lexer ?

Parce que le lexer doit seulement decouper la ligne. L'expander a besoin des
quotes pour savoir si `$` doit etre expanse ou non.

### Pourquoi `cd` doit etre execute dans le parent ?

Parce que changer de dossier dans un enfant ne changerait pas le dossier du
shell principal.

### Pourquoi preparer les heredocs avant execution ?

Parce que si un heredoc est annule avec Ctrl-C, aucune commande ne doit etre
lancee.

### Pourquoi le bonus utilise un arbre ?

Parce que `&&`, `||` et les parentheses creent une expression logique. Une
simple liste ne suffit plus pour representer les priorites et les groupes.

### C'est quoi le short-circuit ?

```text
A && B
    B s'execute seulement si A reussit.

A || B
    B s'execute seulement si A echoue.
```

### Pourquoi reconstruire argv pour les wildcards ?

Parce qu'un seul argument peut devenir plusieurs fichiers. Exemple `*.c` peut
devenir `a.c b.c c.c`.

## 27. Ordre conseille pour apprendre le code

### Mandatory

```text
1. minishell.h
2. srcs/core/main.c
3. srcs/core/shell_loop.c
4. srcs/lexer/lexer.c
5. srcs/parser/parser.c
6. srcs/expander/expander.c
7. srcs/executor/executor.c
8. srcs/executor/executor_pipeline.c
9. srcs/executor/executor_external.c
10. srcs/executor/executor_redir.c
11. srcs/builtins/builtin_cd.c
12. srcs/env/env_init.c
13. srcs/signals/signals_interactive.c
```

### Bonus

```text
1. minishell_bonus.h
2. srcs_bonus/core/shell_loop_bonus.c
3. srcs_bonus/lexer/lexer_operators_bonus.c
4. srcs_bonus/parser/parser_bonus.c
5. srcs_bonus/parser/parser_tree_bonus.c
6. srcs_bonus/parser/parser_node_bonus.c
7. srcs_bonus/expander/expander_tree_bonus.c
8. srcs_bonus/executor/executor_node_bonus.c
9. srcs_bonus/expander/expand_wildcard_bonus.c
10. srcs_bonus/expander/expand_wildcard_argv_bonus.c
```

## 28. Resume ultra court

Mandatory:

```text
Le shell lit une ligne, la transforme en tokens, puis en commandes,
expand les variables et quotes, puis execute les commandes avec pipes,
redirections, builtins, heredocs et signaux.
```

Bonus:

```text
Le bonus ajoute une couche d'arbre syntaxique pour gerer &&, || et les
parentheses, puis ajoute l'expansion wildcard * dans les arguments.
```

Phrase d'oral:

```text
Dans le mandatory, parse retourne une liste de t_cmd.
Dans le bonus, parse retourne un arbre t_node.
Les feuilles de l'arbre sont des pipelines classiques, et les noeuds internes
sont les operateurs logiques AND/OR. L'execution parcourt cet arbre avec
short-circuit. Les wildcards sont traitees pendant l'expansion des argv.
```
