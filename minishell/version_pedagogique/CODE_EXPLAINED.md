# Minishell - Explication detaillee du projet

Ce document est une fiche de comprehension pour apprendre le projet.
Ce n'est pas forcement le README final de rendu.

Le but est de pouvoir relire le code et comprendre :

- pourquoi chaque fichier existe ;
- comment une ligne tapee par l'utilisateur devient une commande executee ;
- comment lexer, parser, expander et executor travaillent ensemble ;
- comment les pipes, redirections, heredocs, builtins et signaux sont geres ;
- quels exemples tester pour verifier que tu as compris.

---

## 1. Ce que le sujet demande

Le projet `minishell` demande de reproduire une petite partie de `bash`.

Tu dois avoir un programme appele :

```txt
./minishell
```

Il doit afficher un prompt, lire des commandes, les executer, puis revenir au
prompt.

Exemple :

```sh
minishell$ echo hello
hello
minishell$ pwd
/home/krimi/Documents/minishell
minishell$
```

Le sujet demande notamment :

- un prompt interactif ;
- un historique avec `readline` ;
- l'execution de commandes trouvees dans `PATH` ;
- les chemins relatifs et absolus, comme `./a.out` ou `/bin/ls` ;
- les quotes simples `'...'` ;
- les quotes doubles `"..."` ;
- les variables d'environnement comme `$HOME` ;
- le code de retour `$?` ;
- les redirections `<`, `>`, `>>`, `<<` ;
- les pipes `|` ;
- les signaux Ctrl-C, Ctrl-D, Ctrl-\ ;
- les builtins obligatoires :
  - `echo` avec `-n`
  - `cd`
  - `pwd`
  - `export`
  - `unset`
  - `env`
  - `exit`

Le sujet demande aussi de compiler avec :

```sh
cc -Wall -Wextra -Werror
```

Dans ton `Makefile`, c'est bien present :

```make
CFLAGS = -Wall -Wextra -Werror -I includes -I src/libft
```

---

## 2. La grande idee du minishell

Quand l'utilisateur tape :

```sh
echo "$HOME" | wc -c
```

Le shell ne peut pas executer ca directement.
Il doit transformer cette ligne par etapes.

Dans ton projet, le chemin complet est :

```txt
ligne brute
   |
   v
main.c
   |
   v
lexer()
   |
   v
tokens
   |
   v
parser()
   |
   v
t_cmd
   |
   v
expander
   |
   v
executor
   |
   v
fork / execve / builtin
```

Exemple avec :

```sh
echo "$HOME" | wc -c
```

### Ligne brute

```txt
echo "$HOME" | wc -c
```

### Apres lexer

Le lexer decoupe en tokens :

```txt
[WORD: echo]
[WORD: "$HOME"]
[PIPE: |]
[WORD: wc]
[WORD: -c]
```

Le lexer ne retire pas les quotes.
Il garde `"$HOME"` tel quel.

### Apres parser

Le parser transforme les tokens en liste de commandes :

```txt
cmd1:
  args = ["echo", "\"$HOME\"", NULL]
  redirs = NULL
  next = cmd2

cmd2:
  args = ["wc", "-c", NULL]
  redirs = NULL
  next = NULL
```

### Apres expander

L'expander remplace `$HOME` et retire les quotes syntaxiques :

```txt
cmd1:
  args = ["echo", "/home/krimi", NULL]

cmd2:
  args = ["wc", "-c", NULL]
```

Attention :

Les guillemets dans `["echo", "/home/krimi", NULL]` ne sont pas les quotes
du shell. Ils servent seulement a montrer que chaque case du tableau est une
string en C.

Apres l'expansion, l'argument reel ne contient plus les quotes tapees par
l'utilisateur. Le contenu reel de `cmd1->args[1]` est :

```txt
/home/krimi
```

pas :

```txt
"/home/krimi"
```

### Apres executor

`execute_pipes()` fait :

```txt
pipe()
fork echo
fork wc
dup2() pour connecter echo -> wc
waitpid() pour attendre les enfants
```

---

## 3. Les structures principales

Toutes les grosses structures sont dans `includes/minishell.h`.

### t_shell

```c
typedef struct s_shell
{
    char    **env;
    int     exit_code;
} t_shell;
```

Cette structure garde l'etat global utile du minishell.

`env` est une copie de l'environnement.

Exemple :

```txt
shell.env[0] = "PATH=/usr/bin:/bin"
shell.env[1] = "HOME=/home/krimi"
shell.env[2] = NULL
```

Pourquoi copier `envp` ?

Parce que les builtins `export` et `unset` doivent modifier l'environnement du
minishell.

Si l'utilisateur fait :

```sh
export TEST=hello
unset HOME
```

On veut modifier `shell.env`, pas le tableau original recu par `main`.

`exit_code` correspond a `$?`.

Exemple :

```sh
minishell$ false
minishell$ echo $?
1
```

Dans ce cas, `shell.exit_code = 1`.

---

### t_token

```c
typedef struct s_token
{
    t_token_type    type;
    char            *value;
    struct s_token  *next;
} t_token;
```

Un token est un morceau de la ligne.

Exemple :

```sh
echo hi > out
```

Devient :

```txt
[TK_WORD: "echo"]
[TK_WORD: "hi"]
[TK_REDIR_OUT: ">"]
[TK_WORD: "out"]
```

Pourquoi une liste chainee ?

Le lexer lit la ligne de gauche a droite et ne sait pas a l'avance combien de
tokens il va creer.

Une liste chainee permet de faire :

```txt
ajouter un token
ajouter un token
ajouter un token
...
```

sans connaitre la taille finale au depart.

---

### t_cmd

```c
typedef struct s_cmd
{
    char            **args;
    t_redir         *redirs;
    struct s_cmd    *next;
} t_cmd;
```

Une `t_cmd` represente une commande entre deux pipes.

Exemple :

```sh
ls -la | grep src | wc -l
```

Devient :

```txt
cmd1:
  args = ["ls", "-la", NULL]
  next = cmd2

cmd2:
  args = ["grep", "src", NULL]
  next = cmd3

cmd3:
  args = ["wc", "-l", NULL]
  next = NULL
```

`args` ressemble a `argv`.

C'est important parce que `execve()` attend exactement un tableau de strings
termine par `NULL`.

---

### t_redir

```c
typedef struct s_redir
{
    t_redir_type    type;
    char            *file;
    int             ambiguous;
    int             heredoc_fd;
    int             heredoc_expand;
    struct s_redir  *next;
} t_redir;
```

Une redirection est stockee dans une liste.

Exemple :

```sh
echo hi > a > b
```

Devient :

```txt
redirs:
  [R_OUT, "a"] -> [R_OUT, "b"] -> NULL
```

Pourquoi garder l'ordre ?

Parce que l'ordre des redirections change le resultat.

Exemple :

```sh
echo hi > a > b
```

Le shell ouvre `a`, puis ouvre `b`.
Au final, `stdout` pointe vers `b`.

Donc :

- `a` est cree ou vide ;
- `b` recoit `hi`.

---

## 4. main.c - La boucle principale

`main.c` est le chef d'orchestre.

Il fait :

```txt
initialiser shell
installer les signaux
while (1):
    readline()
    verifier Ctrl-C
    verifier Ctrl-D
    verifier les quotes non fermees
    lexer()
    parser()
    execute() ou execute_pipes()
    free()
```

### Initialisation

```c
shell.env = ft_copy_env(envp);
shell.exit_code = 0;
setup_signals();
```

`ft_copy_env(envp)` copie l'environnement.

Exemple :

```txt
envp:
  PATH=/usr/bin:/bin
  HOME=/home/krimi

shell.env:
  PATH=/usr/bin:/bin
  HOME=/home/krimi
```

Mais les strings de `shell.env` sont des copies malloc.
Donc `export` et `unset` peuvent les modifier.

### readline

```c
line = readline("minishell$ ");
```

`readline` affiche le prompt et attend une ligne.

Si l'utilisateur tape :

```sh
echo hello
```

`line` contient :

```txt
echo hello
```

Si l'utilisateur fait Ctrl-D, `readline` retourne `NULL`.
Ton `main` sort alors de la boucle.

### Gestion de Ctrl-C au prompt

Ton handler met :

```c
g_signal = SIGINT;
```

Puis dans la boucle :

```c
if (g_signal == SIGINT)
{
    shell.exit_code = 130;
    g_signal = 0;
}
```

Pourquoi `130` ?

En shell, quand une commande est interrompue par `SIGINT`, le code est :

```txt
128 + numero_du_signal
```

`SIGINT = 2`, donc :

```txt
128 + 2 = 130
```

### Verification des quotes non fermees

Avant lexer/parser, tu appelles :

```c
has_unclosed_quotes(line)
```

Le sujet dit qu'on ne doit pas interpreter les quotes non fermees.

Exemple invalide :

```sh
echo "hello
```

Ton shell affiche :

```txt
minishell: syntax error: unclosed quote
```

et met `$? = 2`.

---

## 5. lexer.c - Transformer la ligne en tokens

Le lexer fait un decoupage simple.

Il ne cherche pas encore a executer.
Il ne sait pas encore ce qui est une commande ou un argument.
Il classe seulement les morceaux.

Exemple :

```sh
cat < input | grep hello >> out
```

Devient :

```txt
WORD("cat")
REDIR_IN("<")
WORD("input")
PIPE("|")
WORD("grep")
WORD("hello")
APPEND(">>")
WORD("out")
```

### new_token

`new_token()` alloue un maillon :

```txt
type = TK_WORD
value = "echo"
next = NULL
```

### add_token

`add_token()` ajoute le nouveau token a la fin de la liste.

Exemple :

Avant :

```txt
[echo] -> [hello] -> NULL
```

On ajoute `>` :

```txt
[echo] -> [hello] -> [>] -> NULL
```

### Les quotes dans le lexer

Le lexer ne retire pas les quotes.

Exemple :

```sh
echo "hello world"
```

Le lexer doit produire :

```txt
WORD("echo")
WORD("\"hello world\"")
```

Il garde les quotes pour l'expander.

Pourquoi ?

Parce que les quotes ont un effet sur l'expansion.

Exemple :

```sh
echo "$HOME"
echo '$HOME'
```

Dans le premier cas, `$HOME` doit etre remplace.
Dans le deuxieme cas, `$HOME` doit rester literal.

Donc il faut encore savoir ou etaient les quotes au moment de l'expansion.

---

## 6. utils.c - Fonctions utiles

### word_len

`word_len()` calcule la taille du prochain mot pour le lexer.

Il s'arrete sur :

- espace ;
- tab ;
- `|` ;
- `<` ;
- `>`.

Mais seulement si ces caracteres sont hors quotes.

Exemple :

```sh
echo "hello world" | cat
```

Quand `word_len` commence sur `"`, il doit inclure l'espace entre `hello` et
`world`.

Donc le mot complet est :

```txt
"hello world"
```

et pas :

```txt
"hello
world"
```

### ft_copy_env

Copie `envp`.

Pseudo-code :

```txt
compter envp
malloc nouveau tableau
ft_strdup chaque entree
mettre NULL a la fin
```

### safe_strjoin

`safe_strjoin(s1, s2)` fait :

```txt
res = ft_strjoin(s1, s2)
free(s1)
return res
```

C'est tres utile dans l'expander.

Exemple :

```txt
result = ""
append 'h' -> "h"
append 'e' -> "he"
append 'l' -> "hel"
```

A chaque ajout, une nouvelle string est malloc.
L'ancienne doit etre free.

---

## 7. parser.c - Transformer les tokens en commandes

Le parser donne du sens aux tokens.

Le lexer dit :

```txt
WORD("echo")
WORD("hi")
REDIR_OUT(">")
WORD("out")
```

Le parser comprend :

```txt
commande:
  args = ["echo", "hi", NULL]
  redirs = [R_OUT, "out"]
```

### new_cmd

Cree une commande vide :

```txt
args = NULL
redirs = NULL
next = NULL
```

### add_arg

Ajoute un argument dans `cmd->args`.

Exemple :

Avant :

```txt
args = ["echo", NULL]
```

Apres `add_arg(cmd, "hello")` :

```txt
args = ["echo", "hello", NULL]
```

La fonction :

1. compte les arguments existants ;
2. malloc un tableau plus grand ;
3. copie les pointeurs ;
4. ajoute le nouvel argument ;
5. met `NULL` a la fin ;
6. free l'ancien tableau.

Important :

Elle copie les pointeurs des anciennes strings, pas les strings elles-memes.
C'est normal, car les strings appartiennent toujours a la commande.

### check_redir_target

Une redirection doit toujours avoir une cible.

Invalides :

```sh
echo >
echo <
cat <<
echo > | cat
```

Valides :

```sh
echo > out
cat < input
cat << EOF
echo >> log
```

Donc apres `<`, `>`, `>>`, `<<`, le token suivant doit etre `TK_WORD`.

### check_pipe_syntax

Un pipe connecte deux commandes.

Invalides :

```sh
|
echo |
echo | |
echo | > | cat
```

Valides :

```sh
echo hi | cat
echo hi | > out
> out | cat
```

Le cas :

```sh
echo hi | > out
```

peut surprendre.
Mais c'est valide pour bash.

La partie droite du pipe n'a pas de programme, mais elle a une redirection.
Donc elle cree ou vide le fichier `out`, puis termine.

Important :

`echo hi | > out` n'ecrit pas `hi` dans `out`.
Pourquoi ?

Parce que la commande de droite est vide.
Le `echo hi` ecrit dans le pipe.
Mais personne ne lit vraiment le pipe pour l'ecrire dans `out`.
La redirection `> out` appartient a la commande vide de droite.

### add_redir

Ajoute une redirection en fin de liste.

Exemple :

```sh
cat < a < b
```

Liste :

```txt
[R_IN, "a"] -> [R_IN, "b"]
```

Pendant l'execution, stdin finit sur `b`, car `b` est la derniere redirection
d'entree.

---

## 8. expander.c - Variables, quotes et redirections

L'expander est une des parties les plus importantes.

Il transforme :

```txt
"$HOME"
```

en :

```txt
/home/krimi
```

Il gere :

- retirer les quotes syntaxiques ;
- remplacer `$VAR` ;
- remplacer `$?` ;
- ne pas expand dans les single quotes ;
- expand dans les double quotes ;
- supprimer les mots vides non quotes ;
- garder les mots vides quotes ;
- expand les fichiers de redirection ;
- traiter les heredocs specialement.

---

### is_var_start et is_var_char

Pour `$HOME`, apres `$`, le `H` doit etre un debut valide.

Un nom de variable peut commencer par :

- une lettre ;
- `_`.

Ensuite il peut contenir :

- lettres ;
- chiffres ;
- `_`.

Exemples :

```txt
$HOME      -> valide
$_TMP      -> valide
$USER42    -> valide
$1         -> pas gere comme variable normale ici
$-         -> pas une variable normale
```

---

### get_env_value

Cherche une variable dans `shell->env`.

Exemple :

```txt
name = "HOME"
shell.env contient "HOME=/home/krimi"
```

La fonction retourne un pointeur vers :

```txt
/home/krimi
```

La ligne importante :

```c
return (shell->env[i] + len + 1);
```

Si `shell->env[i]` vaut :

```txt
HOME=/home/krimi
```

Alors :

```txt
index 0: H
index 1: O
index 2: M
index 3: E
index 4: =
index 5: /
```

`len = 4`.

`len + 1 = 5`.

Donc `shell->env[i] + len + 1` pointe sur le premier caractere apres `=`.

Attention :

Cette fonction ne retourne pas une nouvelle string malloc.
Elle retourne un pointeur vers l'interieur de `shell->env`.
Donc il ne faut pas `free(value)`.

---

### append_exit_code

Gere `$?`.

Exemple :

```sh
false
echo $?
```

Apres `false`, `shell.exit_code = 1`.

Quand l'expander voit `$?`, il ajoute `"1"` au resultat.

Exemple interne :

```txt
arg    = "status=$?"
result = "status="
code   = "1"
result final = "status=1"
```

---

### append_env_var

Gere `$HOME`, `$USER`, `$PATH`, etc.

Exemple :

```txt
arg = "hello_$USER!"
```

Si `USER=krimi`, la fonction fait :

```txt
start = index de U
avance jusqu'a la fin de USER
name = "USER"
value = "krimi"
result devient "hello_krimi"
i pointe sur !
```

---

### update_quote

Cette fonction garde l'etat des quotes.

Il y a trois etats :

```txt
Q_NONE   -> aucune quote ouverte
Q_SINGLE -> on est entre '...'
Q_DOUBLE -> on est entre "..."
```

Exemple :

```sh
echo "$HOME"
```

Deroule :

```txt
" ouvre Q_DOUBLE, mais n'est pas copie
$HOME est expanse
" ferme Q_DOUBLE, mais n'est pas copie
```

Resultat :

```txt
/home/krimi
```

Exemple :

```sh
echo '$HOME'
```

Deroule :

```txt
' ouvre Q_SINGLE
$HOME est garde literal
' ferme Q_SINGLE
```

Resultat :

```txt
$HOME
```

Exemple subtil :

```sh
echo "'$HOME'"
```

La quote simple est dans une zone double quote.
Donc elle n'ouvre pas `Q_SINGLE`.
Elle est copiee comme un caractere normal.

---

### expand_arg

C'est la fonction centrale pour un argument.

Exemple :

```txt
arg = "\"hello $USER\""
```

Si `USER=krimi`, elle produit :

```txt
hello krimi
```

Etapes :

```txt
i = 0
quote = Q_NONE
result = ""

voit ":
  quote = Q_DOUBLE
  copy = 0

voit hello:
  copie chaque caractere

voit $:
  quote != Q_SINGLE
  handle_dollar()
  ajoute valeur de USER

voit ":
  quote = Q_NONE
  copy = 0
```

Important :

Quand `handle_dollar()` est appelee, elle avance `i` elle-meme.
Pour les autres caracteres, c'est le `else` de `expand_arg()` qui fait `i++`.

---

### Mots vides : `$EMPTY` contre `"$EMPTY"`

Bash fait une difference importante :

```sh
echo $EMPTY
```

Si `EMPTY` n'existe pas, le mot disparait.

Mais :

```sh
echo "$EMPTY"
```

Le mot reste, mais il devient une string vide.

Ton code gere ca avec :

- `arg_has_quotes(old)` ;
- `remove_arg_at(cmd, i)`.

Exemple :

```txt
args avant = ["echo", "$EMPTY", "ok", NULL]
```

Si `$EMPTY` devient `""` et que le mot n'etait pas quote :

```txt
args apres = ["echo", "ok", NULL]
```

Mais :

```txt
args avant = ["echo", "\"$EMPTY\"", "ok", NULL]
```

devient :

```txt
args apres = ["echo", "", "ok", NULL]
```

---

### expand_redirs

Les redirections ont aussi besoin d'expansion.

Exemple :

```sh
export FILE=out
echo hi > $FILE
```

Le parser stocke :

```txt
redir->file = "$FILE"
```

Avant `open()`, il faut transformer en :

```txt
redir->file = "out"
```

Sinon le shell creerait un fichier qui s'appelle litteralement `$FILE`.

### Redirection ambigue

Exemple :

```sh
unset EMPTY
echo hi > $EMPTY
```

`$EMPTY` devient vide.
Bash refuse :

```txt
ambiguous redirect
```

Ton code met :

```txt
redir->ambiguous = 1
```

Puis `apply_redirections_child()` affiche :

```txt
minishell: ambiguous redirect
```

---

### Heredoc et expansion

Un heredoc est special.

Exemple :

```sh
cat << EOF
$HOME
EOF
```

Si le delimiter n'est pas quote, le contenu est expanse.

Resultat :

```txt
/home/krimi
```

Mais :

```sh
cat << 'EOF'
$HOME
EOF
```

Ici le delimiter est quote.
Le contenu n'est pas expanse.

Resultat :

```txt
$HOME
```

Ton parser memorise ca dans :

```c
redir->heredoc_expand
```

Si le delimiter contenait une quote :

```txt
heredoc_expand = 0
```

Sinon :

```txt
heredoc_expand = 1
```

Important :

Le delimiter lui-meme ne doit pas etre expanse.

Exemple :

```sh
cat << "$DELIM"
```

On retire les quotes, mais on ne remplace pas `$DELIM`.

Donc le delimiter devient :

```txt
$DELIM
```

pas la valeur de la variable `DELIM`.

---

## 9. executor.c - Executer une commande

L'executor est la partie qui parle vraiment au systeme.

Il utilise :

- `fork()` ;
- `execve()` ;
- `pipe()` ;
- `dup2()` ;
- `open()` ;
- `waitpid()`.

---

### find_path

Quand l'utilisateur tape :

```sh
ls
```

Il ne tape pas :

```sh
/usr/bin/ls
```

Le shell doit chercher `ls` dans `PATH`.

Si :

```txt
PATH=/usr/local/bin:/usr/bin:/bin
```

`find_path("ls")` teste :

```txt
/usr/local/bin/ls
/usr/bin/ls
/bin/ls
```

Le premier executable trouve est retourne.

### Commande avec slash

Si la commande contient `/`, on ne cherche pas dans `PATH`.

Exemples :

```sh
./minishell
/bin/ls
../a.out
```

Dans ce cas, c'est deja un chemin.

### Codes 126 et 127

`127` signifie generalement :

```txt
commande introuvable
```

Exemple :

```sh
blablacommande
```

`126` signifie :

```txt
commande trouvee mais impossible a executer
```

Exemple :

```sh
touch noexec
chmod 644 noexec
./noexec
```

Le fichier existe, mais il n'est pas executable.

---

### execute pour une commande simple

`execute()` gere une commande sans pipe.

Exemple :

```sh
echo hi > out
```

Etapes :

```txt
1. expand args
2. expand redirs
3. prepare heredocs
4. si pas de args, appliquer juste les redirections
5. si builtin, executer dans le parent
6. sinon, trouver path, fork, execve, waitpid
```

### Pourquoi les builtins simples sont dans le parent ?

Exemple :

```sh
cd ..
```

Si tu fais `fork()` puis `cd` dans l'enfant, seul l'enfant change de dossier.
Le parent reste au meme endroit.
Quand l'enfant meurt, le changement est perdu.

Donc `cd`, `export`, `unset`, `exit` doivent agir sur le parent quand il n'y a
pas de pipe.

### Pourquoi sauvegarder stdout pour un builtin ?

Exemple :

```sh
echo hi > out
```

`echo` est un builtin.
Il tourne dans le parent.

Donc pour ne pas casser le prompt suivant, il faut :

```txt
sauver stdin/stdout
appliquer > out
executer echo
restaurer stdin/stdout
```

Sinon, apres `echo hi > out`, le prompt pourrait lui aussi s'ecrire dans `out`.

---

## 10. Redirections

Les redirections sont appliquees dans `executor3.c`.

### Redirection d'entree `<`

```sh
cat < input
```

Le shell fait :

```txt
open("input", O_RDONLY)
dup2(fd, 0)
close(fd)
```

Apres `dup2(fd, 0)`, le stdin de la commande vient du fichier.

### Redirection de sortie `>`

```sh
echo hi > out
```

Le shell fait :

```txt
open("out", O_WRONLY | O_CREAT | O_TRUNC, 0644)
dup2(fd, 1)
close(fd)
```

`O_TRUNC` vide le fichier s'il existe deja.

### Redirection append `>>`

```sh
echo hi >> out
```

Le shell fait :

```txt
open("out", O_WRONLY | O_CREAT | O_APPEND, 0644)
dup2(fd, 1)
close(fd)
```

`O_APPEND` ecrit a la fin du fichier.

### Redirections multiples

```sh
echo hi > a > b
```

Ordre :

```txt
ouvrir a
stdout devient a
ouvrir b
stdout devient b
executer echo
```

Resultat :

```txt
a existe mais vide
b contient hi
```

---

## 11. Heredoc

Le heredoc est gere en deux temps.

### Pourquoi preparer les heredocs avant les forks ?

Exemple :

```sh
echo pipe | cat << EOF
manual
EOF
```

Si tu lis le heredoc dans le child de `cat` apres avoir branche les pipes, le
stdin de `cat` vient deja du pipe de `echo`.

Donc le heredoc risquerait de lire depuis le mauvais endroit.

Ton code fait mieux :

```txt
1. parent prepare tous les heredocs avant les forks du pipeline
2. chaque heredoc est stocke dans un pipe interne
3. redir->heredoc_fd garde le cote lecture
4. plus tard, le child fait dup2(heredoc_fd, 0)
```

### Pourquoi un child pour lire le heredoc ?

Ctrl-C dans un heredoc doit interrompre le heredoc, mais ne doit pas tuer le
minishell parent.

Donc `handle_heredoc()` fait :

```txt
pipe()
fork()
child:
    readline("> ")
    ecrit les lignes dans fd[1]
parent:
    waitpid(child)
    garde fd[0]
```

Si Ctrl-C arrive pendant le heredoc :

```txt
child meurt avec SIGINT
parent voit SIGINT dans waitpid
parent met g_signal = SIGINT
execute met $? = 130
```

---

## 12. Pipes

Un pipeline comme :

```sh
echo hello | grep h | wc -c
```

est une liste de trois commandes.

Ton `execute_pipes()` parcourt cette liste.

### Pour la premiere commande

```txt
current = echo
current->next existe donc pipe()
fork()
child echo:
    dup2(fd[1], 1)
    exec echo
parent:
    ferme fd[1]
    garde fd[0] dans prev_fd
```

### Pour la commande du milieu

```txt
current = grep
prev_fd existe donc stdin vient du pipe precedent
current->next existe donc stdout va vers nouveau pipe
```

Donc :

```txt
dup2(prev_fd, 0)
dup2(fd[1], 1)
```

### Pour la derniere commande

```txt
current = wc
prev_fd existe donc stdin vient de grep
pas de current->next donc pas de nouveau pipe
stdout reste le terminal
```

### Exit status d'un pipeline

En shell, `$?` apres un pipeline est le status de la derniere commande.

Exemple :

```sh
false | true
echo $?
```

Donne :

```txt
0
```

Mais :

```sh
true | false
echo $?
```

Donne :

```txt
1
```

Ton code garde `last_pid`, puis met `shell->exit_code` seulement quand
`waitpid()` retourne le PID de la derniere commande.

---

## 13. executor2.c - Dispatch des builtins

### is_builtin

Cette fonction repond :

```txt
est-ce que ce nom est un builtin ?
```

Exemples :

```txt
is_builtin("echo") -> 1
is_builtin("cd")   -> 1
is_builtin("ls")   -> 0
```

### execute_builtin

Cette fonction appelle le bon builtin :

```txt
pwd    -> ft_pwd
cd     -> ft_cd
exit   -> ft_exit
unset  -> ft_unset
export -> ft_export ou ft_export_print
env    -> ft_env
echo   -> ft_echo
```

Elle met aussi `shell->exit_code`.

Exemple :

```sh
unset 1BAD GOOD
```

Si `1BAD` est invalide mais `GOOD` est valide, le shell doit :

- afficher une erreur pour `1BAD` ;
- continuer avec `GOOD` ;
- finir avec `$? = 1`.

---

## 14. builtins.c - Les builtins

### pwd

`pwd` affiche le dossier courant.

```sh
minishell$ pwd
/home/krimi/Documents/minishell
```

Ton code utilise :

```c
getcwd(NULL, 0)
```

Cette forme demande a `getcwd` d'allouer une string assez grande.
Il faut donc `free(cwd)`.

### env

`env` affiche les variables qui ont un `=`.

Exemple :

```txt
HOME=/home/krimi
PATH=/usr/bin:/bin
```

Si tu fais :

```sh
export ONLYNAME
env
```

`ONLYNAME` ne doit pas apparaitre dans `env`, car il n'a pas de valeur.

Mais il doit apparaitre dans :

```sh
export
```

### echo

`echo` affiche ses arguments separes par des espaces.

Exemples :

```sh
echo hello world
```

Affiche :

```txt
hello world
```

Avec `-n` :

```sh
echo -n hello
```

Affiche `hello` sans retour a la ligne final.

Bash accepte aussi :

```sh
echo -nnnn hello
```

Ton `is_echo_n_option()` verifie que l'argument commence par `-` puis contient
uniquement des `n`.

Valides :

```txt
-n
-nn
-nnnn
```

Invalides :

```txt
-
-na
n
```

### cd

`cd` change le repertoire courant du parent.

Exemple :

```sh
cd /tmp
pwd
```

Doit afficher :

```txt
/tmp
```

`cd` met aussi a jour :

```txt
OLDPWD = ancien dossier
PWD    = nouveau dossier
```

Exemple :

```txt
avant:
  PWD=/home/krimi/Documents/minishell

commande:
  cd /tmp

apres:
  OLDPWD=/home/krimi/Documents/minishell
  PWD=/tmp
```

Dans ton implementation actuelle, `cd` sans argument est une erreur.
Le sujet demande `cd` avec chemin relatif ou absolu, donc c'est acceptable dans
ce cadre.

### export

`export` sert a ajouter ou modifier une variable dans `shell.env`.

Exemples :

```sh
export TEST=hello
echo $TEST
```

Affiche :

```txt
hello
```

Si la variable existe deja :

```sh
export TEST=one
export TEST=two
echo $TEST
```

Affiche :

```txt
two
```

Si pas de `=` :

```sh
export ONLYNAME
```

La variable est exportee sans valeur.
Elle apparait dans `export`, mais pas dans `env`.

### export sans argument

Bash affiche au format :

```txt
declare -x HOME="/home/krimi"
declare -x PATH="/usr/bin:/bin"
declare -x ONLYNAME
```

Ton code :

1. copie les pointeurs de `shell.env` dans un tableau temporaire ;
2. trie ce tableau ;
3. affiche chaque entree au format `declare -x` ;
4. free seulement le tableau temporaire.

Pourquoi copier les pointeurs au lieu de `ft_strdup` ?

Parce qu'on ne modifie pas les strings.
On veut seulement afficher dans un autre ordre.

Donc c'est plus simple et plus leger :

```txt
sorted[0] pointe vers shell.env[3]
sorted[1] pointe vers shell.env[1]
...
```

On trie `sorted`, pas `shell.env`.

### unset

`unset` supprime une variable.

Exemple :

```sh
export TEST=hello
unset TEST
echo $TEST
```

`$TEST` devient vide.

Ton `unset` fait :

```txt
chercher le nom exact
free l'entree
decaler les entrees suivantes
mettre NULL a la fin
```

Important :

Il ne doit pas confondre `TEST` et `TEST2`.

Donc on compare :

```txt
TEST=hello -> match avec TEST
TEST       -> match avec TEST
TEST2=hey  -> pas match avec TEST
```

### exit

`exit` quitte le shell.

Cas :

```sh
exit
```

Quitte avec le dernier `shell.exit_code`.

```sh
exit 42
```

Quitte avec 42.

```sh
exit abc
```

Affiche :

```txt
minishell: exit: abc: numeric argument required
```

et quitte avec 2.

```sh
exit 1 2
```

Affiche :

```txt
minishell: exit: too many arguments
```

ne quitte pas, et met `$? = 1`.

### ft_is_valid_long

Cette fonction verifie que l'argument de `exit` rentre dans un `long`.

Elle accepte :

```txt
9223372036854775807
-9223372036854775808
```

Elle refuse :

```txt
9223372036854775808
-9223372036854775809
abc
+
-
```

Pourquoi la limite negative est speciale ?

`LLONG_MAX` vaut :

```txt
9223372036854775807
```

Mais `LLONG_MIN` vaut :

```txt
-9223372036854775808
```

La valeur absolue de `LLONG_MIN` est donc 1 plus grande que `LLONG_MAX`.

C'est pour ca que ton code fait :

```c
limit = (unsigned long long)LLONG_MAX + 1;
```

pour le cas negatif.

---

## 15. signals.c - Ctrl-C, Ctrl-D, Ctrl-\

### Ctrl-C au prompt

Quand l'utilisateur fait Ctrl-C au prompt :

```txt
minishell$ abc^C
minishell$
```

Le shell doit :

- afficher une nouvelle ligne ;
- vider la ligne en cours ;
- reafficher le prompt ;
- mettre `$? = 130`.

Ton handler fait :

```c
write(STDOUT_FILENO, "\n", 1);
rl_on_new_line();
rl_replace_line("", 0);
rl_redisplay();
g_signal = sigint;
```

Pourquoi `write` et pas `printf` ?

Dans un signal handler, certaines fonctions sont dangereuses.
`write` est autorisee et plus sure.

### Ctrl-\ au prompt

Au prompt, Ctrl-\ doit etre ignore.

Ton code utilise :

```c
SIG_IGN
```

`SIG_IGN` veut dire :

```txt
ignore ce signal
```

Donc Ctrl-\ ne fait rien au prompt.

### Pendant une commande

Exemple :

```sh
sleep 10
```

Pendant que le parent attend le child, il ne doit pas reagir comme readline.
Sinon Ctrl-C afficherait un prompt au mauvais moment.

Donc le parent fait :

```c
setup_parent_wait_signals();
```

Cela ignore SIGINT et SIGQUIT dans le parent pendant `waitpid`.

Mais le child fait :

```c
setup_child_signals();
```

Donc le child retrouve les comportements normaux :

- Ctrl-C tue la commande ;
- Ctrl-\ envoie SIGQUIT a la commande.

Apres `waitpid`, le parent refait :

```c
setup_signals();
```

Il redevient un shell interactif.

### Ctrl-D

Ctrl-D n'est pas un signal.
`readline` retourne simplement `NULL`.

Ton `main` fait :

```c
if (!line)
    break;
```

Puis il retourne `shell.exit_code`.

Donc :

```sh
false
Ctrl-D
```

Le programme sort avec le code `1`.

---

## 16. free.c - Liberation memoire

Le shell alloue beaucoup de petites structures :

- tokens ;
- commandes ;
- args ;
- redirections ;
- strings d'environnement ;
- strings d'expansion.

Il faut tout liberer au bon moment.

### free_tokens

Libere la liste de tokens.

Important :

Dans ton lexer, seuls les `TK_WORD` ont une `value` malloc.

Les operateurs comme `"|"`, `">"`, `"<"` sont des strings litterales.
Il ne faut pas les `free`.

Donc :

```c
if (current->type == TK_WORD)
    free(current->value);
```

### free_cmds

Pour chaque commande :

```txt
free args[i]
free args
free redirs
free cmd
```

### free_redirs

Pour chaque redirection :

```txt
free redir->file
close heredoc_fd si encore ouvert
free redir
```

Pourquoi fermer `heredoc_fd` ici ?

Si une erreur arrive avant que le child consomme le heredoc, le fd peut encore
etre ouvert dans la structure.

`free_redirs` evite une fuite de file descriptor.

---

## 17. Exemples complets de parcours

### Exemple 1 : echo avec variable

Commande :

```sh
echo "hello $USER"
```

Lexer :

```txt
WORD echo
WORD "hello $USER"
```

Parser :

```txt
args = ["echo", "\"hello $USER\"", NULL]
```

Expander :

```txt
" ouvre Q_DOUBLE
hello copie
$USER remplace par krimi
" ferme Q_DOUBLE
```

Resultat :

```txt
args = ["echo", "hello krimi", NULL]
```

Executor :

```txt
echo est builtin
sauvegarde stdin/stdout
execute ft_echo
restaure stdin/stdout
```

---

### Exemple 2 : single quotes

Commande :

```sh
echo '$HOME'
```

Expander :

```txt
' ouvre Q_SINGLE
$ est garde literal car quote == Q_SINGLE
' ferme Q_SINGLE
```

Resultat :

```txt
$HOME
```

---

### Exemple 3 : redirections multiples

Commande :

```sh
echo hi > a > b
```

Parser :

```txt
args = ["echo", "hi", NULL]
redirs = [R_OUT, "a"] -> [R_OUT, "b"]
```

Executor :

```txt
sauvegarde stdout
open a avec O_TRUNC
dup2(a, 1)
open b avec O_TRUNC
dup2(b, 1)
ft_echo ecrit hi
restaure stdout
```

Resultat :

```txt
a existe, vide
b contient hi
```

---

### Exemple 4 : pipeline

Commande :

```sh
echo hello | wc -c
```

Parser :

```txt
cmd1 args = ["echo", "hello", NULL]
cmd2 args = ["wc", "-c", NULL]
```

Executor :

```txt
pipe fd
fork echo
  stdout -> fd[1]
fork wc
  stdin -> fd[0]
parent ferme les fd inutiles
parent attend les enfants
exit_code = status de wc
```

---

### Exemple 5 : heredoc avec expansion

Commande :

```sh
cat << EOF
$HOME
EOF
```

Parser :

```txt
redirs = [R_HEREDOC, "EOF"]
heredoc_expand = 1
```

Preparation heredoc :

```txt
child lit les lignes avec readline("> ")
voit "$HOME"
expand_heredoc_line remplace par /home/krimi
ecrit dans pipe heredoc
```

Execution :

```txt
cat stdin -> heredoc_fd
cat affiche le contenu
```

---

### Exemple 6 : heredoc sans expansion

Commande :

```sh
cat << 'EOF'
$HOME
EOF
```

Parser :

```txt
delimiter brut = "'EOF'"
has_quote_char = 1
heredoc_expand = 0
```

Expander redirection :

```txt
remove_quotes_arg("'EOF'") -> "EOF"
```

Contenu :

```txt
$HOME reste $HOME
```

---

### Exemple 7 : commande introuvable

Commande :

```sh
abc
```

Executor :

```txt
find_path("abc") cherche dans PATH
rien trouve
print_command_not_found
exit_code = 127
```

Affichage :

```txt
minishell: abc: command not found
```

---

### Exemple 8 : chemin inexistant

Commande :

```sh
./doesnotexist
```

Comme il y a un `/`, le shell ne cherche pas dans PATH.

Affichage :

```txt
minishell: ./doesnotexist: No such file or directory
```

Code :

```txt
127
```

---

### Exemple 9 : permission denied

Commande :

```sh
touch noexec
chmod 644 noexec
./noexec
```

Le fichier existe, donc `find_path` retourne le chemin.
Mais `execve` echoue.

Code :

```txt
126
```

---

## 18. Tests a garder sous la main

### Compilation

```sh
make fclean
make
```

### Commandes simples

```sh
echo hello
pwd
ls
/bin/ls
./minishell
```

### Quotes et expansion

```sh
echo "$HOME"
echo '$HOME'
echo "'$HOME'"
echo '"$HOME"'
echo $?
```

### Mots vides

```sh
unset EMPTY
echo a$EMPTY b
echo "$EMPTY"
echo $EMPTY
```

### Redirections

```sh
echo hi > out
cat < out
echo again >> out
echo hi > a > b
echo hi > $EMPTY
```

### Pipes

```sh
echo hello | cat
echo hello | wc -c
echo hello | grep h | wc -l
false | true
true | false
echo $?
```

### Heredoc

```sh
cat << EOF
hello
EOF
```

```sh
cat << EOF
$HOME
EOF
```

```sh
cat << 'EOF'
$HOME
EOF
```

### Builtins

```sh
echo -n hello
echo -nnn hello
cd ..
pwd
export TEST=hello
echo $TEST
export
unset TEST
env
exit 42
exit abc
exit 1 2
```

### Signaux a tester a la main

```sh
Ctrl-C au prompt
sleep 10 puis Ctrl-C
sleep 10 puis Ctrl-\
cat << EOF puis Ctrl-C
cat << EOF puis Ctrl-D
```

Resultats attendus :

```txt
Ctrl-C au prompt       -> nouveau prompt, $? = 130
Ctrl-C sur sleep       -> nouvelle ligne, $? = 130
Ctrl-\ sur sleep       -> Quit (core dumped), $? = 131
Ctrl-C dans heredoc    -> annule heredoc, $? = 130
Ctrl-D dans heredoc    -> warning, retour prompt
```

---

## 19. Questions d'oral possibles

### Pourquoi `fork()` avant `execve()` ?

Parce que `execve()` remplace le processus courant.
Si le parent appelait `execve()` directement, le minishell disparaitrait et
deviendrait `ls`, `cat`, etc.

Avec `fork()` :

```txt
parent = minishell, attend
child  = commande, remplace par execve
```

### Pourquoi les builtins ne sont pas toujours fork ?

Parce que certains changent l'etat du shell.

Exemples :

```txt
cd      change le repertoire du parent
export  modifie shell.env
unset   modifie shell.env
exit    quitte le shell
```

Mais dans un pipeline, ils tournent dans un child.

Exemple :

```sh
cd /tmp | cat
```

Le `cd` est dans un enfant, donc il ne change pas le dossier du minishell
parent.
C'est normal.

### Pourquoi `dup2(fd, 1)` ?

`1` est stdout.

Donc :

```c
dup2(fd, 1);
```

signifie :

```txt
maintenant, tout ce qui est ecrit sur stdout part dans fd
```

Si `fd` est un fichier, stdout part dans le fichier.
Si `fd` est le cote ecriture d'un pipe, stdout part dans le pipe.

### Pourquoi fermer les fd apres `dup2()` ?

Apres :

```c
dup2(fd, 1);
```

`stdout` pointe deja vers la meme chose que `fd`.
On n'a plus besoin de garder `fd` ouvert.

Donc :

```c
close(fd);
```

evite les fuites de file descriptors.

### Pourquoi fermer les pipes dans le parent ?

Si le parent garde un cote ecriture ouvert, le lecteur peut ne jamais recevoir
EOF.

Exemple :

```sh
echo hello | cat
```

`cat` s'arrete quand il voit EOF.
Si le parent garde le pipe ouvert en ecriture, `cat` peut attendre pour rien.

### Pourquoi `$? = 128 + signal` ?

C'est la convention shell.

Exemples :

```txt
SIGINT  = 2  -> 128 + 2 = 130
SIGQUIT = 3  -> 128 + 3 = 131
```

### Pourquoi une seule globale ?

Le sujet autorise seulement une variable globale pour indiquer le signal recu.

Ton projet utilise :

```c
int g_signal;
```

Elle stocke le dernier signal recu, surtout `SIGINT`.

Elle ne contient pas une grosse structure du shell, donc elle respecte l'esprit
du sujet.

---

## 20. Points a surveiller avant rendu

Cette section est une petite checklist.

### Makefile

Verifier :

```txt
NAME
all
clean
fclean
re
-Wall -Wextra -Werror
libft compilee
readline linkee
```

### README du sujet

Le sujet demande aussi un README en anglais avec :

- une premiere ligne en italique ;
- une section `Description` ;
- une section `Instructions` ;
- une section `Resources` ;
- mentionner explicitement les outils IA utilises.

Ce document-ci peut aider, mais il n'est pas automatiquement le README final.

### Norminette

Avant rendu :

```sh
norminette
```

Les commentaires ligne par ligne sont utiles pour apprendre, mais il faudra
probablement les nettoyer ou les adapter si la norminette se plaint.

### Leaks

Tester hors leaks readline.
Le sujet dit que readline peut leak, mais pas ton code.

Commandes utiles :

```sh
valgrind --leak-check=full --show-leak-kinds=all ./minishell
```

Selon la machine, readline peut afficher ses propres leaks.
Il faut distinguer les leaks readline des leaks de tes structures.

---

## 21. Resume mental ultra court

Si tu dois expliquer le projet en 30 secondes :

```txt
main lit une ligne avec readline.
lexer la decoupe en tokens.
parser transforme les tokens en une liste de commandes.
expander retire les quotes et remplace les variables.
executor prepare les heredocs, applique les redirections, gere les pipes,
puis lance les builtins ou les commandes externes.
les signaux changent selon le contexte : prompt, parent qui attend, child.
free.c nettoie les structures apres chaque ligne.
```

Et si on te demande l'ordre exact :

```txt
readline
has_unclosed_quotes
lexer
parser
expand args/redirs
prepare heredocs
execute builtins ou fork/execve
waitpid
set exit_code
free tokens/cmds/line
```
