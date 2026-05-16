# Guide complet du code Minishell

Ce document explique le projet `minishell` en detail.

Il est fait pour lire le code dans le bon ordre, comprendre la logique globale,
et pouvoir expliquer le projet a l'oral.

La version de code associee est :

```txt
rendu_minishell_ligne_par_ligne/
```

Cette version contient deja des commentaires au-dessus des fonctions. Ce guide
sert de carte plus large : il explique comment les fichiers travaillent
ensemble.

---

## 1. Idee generale

Un shell ne lance pas directement la ligne tapee par l'utilisateur.

Quand l'utilisateur tape :

```sh
echo "$USER" | wc -c
```

le programme doit transformer cette string en plusieurs etapes :

```txt
ligne brute
  |
  v
lexer
  |
  v
tokens
  |
  v
parser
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
builtins / fork / execve / pipes / redirections
```

Dans ton code, le chemin principal est :

```txt
src/main.c
  -> lexer()
  -> parser()
  -> execute() ou execute_pipes()
```

---

## 2. Les structures importantes

Les structures sont dans :

```txt
includes/minishell.h
```

### t_shell

```c
typedef struct s_shell
{
	char	**env;
	int		exit_code;
}	t_shell;
```

Cette structure garde l'etat du minishell.

`env` est une copie de l'environnement recu dans `main`.

Pourquoi copier `envp` ?

Parce que `export` et `unset` doivent modifier l'environnement du minishell.
Si on gardait directement `envp`, ce serait moins propre car on ne sait pas
comment il a ete alloue, et on veut pouvoir agrandir ou reduire le tableau.

`exit_code` correspond a `$?`.

Exemple :

```sh
false
echo $?
```

Apres `false`, `shell.exit_code` vaut `1`.

---

### t_token

```c
typedef struct s_token
{
	t_token_type	type;
	char			*value;
	struct s_token	*next;
}	t_token;
```

Un token est un morceau de la ligne brute.

Exemple :

```sh
echo hello > out
```

Donne :

```txt
TK_WORD       "echo"
TK_WORD       "hello"
TK_REDIR_OUT  ">"
TK_WORD       "out"
```

Le lexer cree une liste chainee de `t_token`.

---

### t_cmd

```c
typedef struct s_cmd
{
	char			**args;
	t_redir			*redirs;
	struct s_cmd	*next;
}	t_cmd;
```

Une `t_cmd` represente une commande entre deux pipes.

Exemple :

```sh
echo hello | wc -c
```

Donne :

```txt
cmd1:
  args = ["echo", "hello", NULL]
  redirs = NULL
  next = cmd2

cmd2:
  args = ["wc", "-c", NULL]
  redirs = NULL
  next = NULL
```

`args` ressemble a `argv`, donc il peut etre donne directement a `execve`.

---

### t_redir

```c
typedef struct s_redir
{
	t_redir_type	type;
	char			*file;
	int				ambiguous;
	int				heredoc_fd;
	int				heredoc_expand;
	struct s_redir	*next;
}	t_redir;
```

Une redirection est stockee separement des arguments.

Exemples :

```sh
echo hi > out
cat < infile
cat << EOF
echo hi >> log
```

Les types possibles sont :

```txt
R_IN       <
R_OUT      >
R_APPEND   >>
R_HEREDOC  <<
```

`file` contient le nom du fichier, ou le delimiter dans le cas d'un heredoc.

`ambiguous` sert pour les cas comme :

```sh
echo hi > $EMPTY
```

Si `EMPTY` n'existe pas ou vaut vide, bash affiche :

```txt
ambiguous redirect
```

`heredoc_fd` contient le fd de lecture du heredoc prepare.

`heredoc_expand` vaut `0` si le delimiter est quote :

```sh
cat << 'EOF'
```

Dans ce cas, `$USER` dans le heredoc ne doit pas etre expanse.

---

## 3. main.c

Fichier :

```txt
src/main.c
```

`main.c` est le point d'entree.

Il fait quatre choses :

1. initialiser le shell ;
2. afficher le prompt ;
3. lire une ligne ;
4. executer cette ligne si elle n'est pas vide.

La boucle principale est :

```c
while (1)
{
	line = readline("minishell$ ");
	update_prompt_signal(&shell);
	if (!line)
		break ;
	if (*line)
		run_line(line, &shell);
	free(line);
}
```

### readline

`readline` affiche le prompt et retourne une ligne malloc.

Si l'utilisateur fait Ctrl-D, `readline` retourne `NULL`.

Donc :

```c
if (!line)
	break ;
```

veut dire :

```txt
Ctrl-D -> quitter minishell
```

### g_signal

La globale :

```c
int g_signal = 0;
```

sert uniquement a stocker le dernier signal recu.

Pourquoi une globale ?

Le sujet autorise une globale pour les signaux, et un handler de signal ne doit
pas faire trop de choses. Il ne doit pas modifier directement toute la structure
`t_shell`.

Quand Ctrl-C arrive pendant `readline`, le handler met :

```c
g_signal = SIGINT;
```

Puis, dans le code normal :

```c
if (g_signal == SIGINT)
{
	shell->exit_code = 130;
	g_signal = 0;
}
```

Pourquoi `130` ?

Les shells utilisent :

```txt
128 + numero_du_signal
```

`SIGINT` vaut `2`, donc :

```txt
128 + 2 = 130
```

---

## 4. Lexer

Fichier :

```txt
src/lexer/lexer.c
```

Le lexer transforme une string en tokens.

Exemple :

```sh
echo "hello world" | wc -c
```

Donne :

```txt
WORD("echo")
WORD("\"hello world\"")
PIPE("|")
WORD("wc")
WORD("-c")
```

Important :

Le lexer ne retire pas les quotes.

Il garde :

```txt
"hello world"
```

avec les guillemets dans la string.

Pourquoi ?

Parce que l'expander a besoin de savoir si un texte etait quote ou non.

Exemple :

```sh
echo '$USER'
```

Ici `$USER` ne doit pas etre expanse, parce qu'il est dans des quotes simples.

Le lexer ne decide pas encore ca. Il garde l'information pour l'expander.

### word_len

`word_len` est dans :

```txt
src/utils/utils.c
```

Il calcule la longueur du prochain mot.

Il s'arrete sur :

```txt
espace, tab, |, <, >
```

mais pas si ces caracteres sont entre quotes.

Exemple :

```sh
echo "hello world"
```

`"hello world"` reste un seul WORD.

---

## 5. Parser

Fichiers :

```txt
src/parser/parser.c
src/parser/parser_core.c
src/parser/parser_pipe.c
src/parser/parser_redir.c
```

Le parser transforme les tokens en `t_cmd`.

Exemple :

```sh
echo hello > out | wc -c
```

Apres lexer :

```txt
WORD echo
WORD hello
REDIR_OUT >
WORD out
PIPE |
WORD wc
WORD -c
```

Apres parser :

```txt
cmd1:
  args = ["echo", "hello", NULL]
  redirs = [R_OUT, "out"]
  next = cmd2

cmd2:
  args = ["wc", "-c", NULL]
  redirs = NULL
```

### Arguments

Un `TK_WORD` devient un argument :

```c
add_arg(*current, ft_strdup((*tok)->value));
```

On fait `ft_strdup` parce que la commande doit posseder sa propre copie de la
string.

### Redirections

Une redirection utilise le token suivant comme cible.

Exemple :

```sh
echo hi > out
```

`>` est le token de redirection.

`out` est la cible.

Donc `out` ne doit pas devenir un argument de `echo`.

La fonction `parse_redir` ajoute la redirection puis avance le token pour sauter
la cible.

### Pipes

Un pipe cree une nouvelle commande.

Exemple :

```sh
echo hi | wc
```

Avant `|`, on remplit `cmd1`.

Apres `|`, on cree `cmd2`.

### Syntaxe

Le parser refuse :

```sh
| wc
echo |
echo > 
echo | | wc
cat << | wc
```

Les erreurs donnent generalement :

```txt
minishell: syntax error
```

et `exit_code = 2`.

---

## 6. Expander

Fichiers :

```txt
src/expander/expander_arg.c
src/expander/expander_cmd.c
src/expander/expander_dollar.c
src/expander/expander_quotes.c
src/expander/expander_redirs.c
src/expander/expander_vars.c
src/expander/expander_heredoc.c
```

L'expander transforme les arguments bruts en arguments reels.

Exemple :

```sh
echo "$USER"
```

Avant expansion :

```txt
args = ["echo", "\"$USER\"", NULL]
```

Apres expansion :

```txt
args = ["echo", "krimi", NULL]
```

Les quotes syntaxiques disparaissent.

### Quotes simples

Dans les quotes simples, rien n'est interprete.

Exemple :

```sh
echo '$USER'
```

Affiche :

```txt
$USER
```

### Quotes doubles

Dans les quotes doubles, `$` reste interprete.

Exemple :

```sh
echo "$USER"
```

Affiche :

```txt
krimi
```

### Exit code

`$?` devient `shell->exit_code`.

Exemple :

```sh
false
echo $?
```

Affiche :

```txt
1
```

### Variable inexistante

Si une variable n'existe pas :

```sh
echo $DOES_NOT_EXIST
```

elle devient vide.

Si l'argument etait non quote, il peut disparaitre.

Exemple :

```sh
echo a $EMPTY b
```

donne :

```txt
a b
```

Mais :

```sh
echo a "$EMPTY" b
```

garde un argument vide entre `a` et `b`.

---

## 7. Redirections

Fichiers :

```txt
src/executor/executor_redirections.c
src/executor/executor_redir_input.c
src/executor/executor_redir_parent.c
```

Les redirections sont appliquees avec :

```txt
open
dup2
close
```

### Sortie >

```sh
echo hi > out
```

Le shell fait :

```txt
open("out", O_WRONLY | O_CREAT | O_TRUNC)
dup2(fd, STDOUT_FILENO)
close(fd)
```

Ensuite, tout ce qui est ecrit sur stdout part dans `out`.

### Append >>

```sh
echo hi >> out
```

Pareil, mais avec :

```txt
O_APPEND
```

### Entree <

```sh
cat < infile
```

Le shell ouvre `infile` en lecture puis branche stdin dessus.

### Ordre des redirections

L'ordre est important.

Exemple :

```sh
echo hi > a > b
```

Bash ouvre `a`, puis ouvre `b`.

Resultat :

```txt
a existe mais reste vide
b recoit hi
```

Ton code garde les redirections dans une liste chainee pour les appliquer dans
l'ordre exact.

### Builtins dans le parent

Un builtin simple comme :

```sh
cd ..
export A=1
```

doit modifier le parent.

Mais si on fait :

```sh
echo hi > out
```

et que `echo` est execute dans le parent, il faut restaurer stdout apres.

Sinon le prompt suivant partirait dans `out`.

C'est le role de :

```txt
save_std_fds
restore_std_fds
```

---

## 8. Heredoc

Fichiers :

```txt
src/executor/executor_heredoc.c
src/executor/executor_heredoc_writer.c
src/expander/expander_heredoc.c
```

Un heredoc :

```sh
cat << EOF
hello
EOF
```

signifie :

```txt
lire des lignes jusqu'a EOF
donner ces lignes comme stdin a cat
```

Ton code utilise un pipe.

```txt
child heredoc ecrit les lignes dans fd[1]
commande lit les lignes depuis fd[0]
```

### Pourquoi lire les heredocs avant les forks ?

Dans un pipeline :

```sh
cat << EOF | wc
```

bash lit le heredoc avant de lancer les commandes.

Ton code fait pareil avec :

```c
prepare_heredocs(cmds, shell)
```

### Expansion dans heredoc

Si le delimiter n'est pas quote :

```sh
cat << EOF
hello $USER
EOF
```

`$USER` est expanse.

Si le delimiter est quote :

```sh
cat << 'EOF'
hello $USER
EOF
```

`$USER` reste litteral.

C'est gere par :

```txt
redir->heredoc_expand
```

---

## 9. Execution simple

Fichier :

```txt
src/executor/executor_single.c
```

Une commande simple passe par :

```c
execute(cmd, shell)
```

Ordre logique :

```txt
expand args et redirs
prepare heredocs
si commande vide -> appliquer redirs seulement
si builtin -> executer dans le parent
sinon -> chercher PATH puis fork/execve
```

### Commande vide

Exemple :

```sh
> out
```

Il n'y a pas de programme a lancer.

Mais le shell doit quand meme creer ou vider le fichier `out`.

C'est gere par :

```txt
execute_empty_command
```

### Builtin

Exemple :

```sh
cd ..
```

`cd` doit changer le dossier du minishell lui-meme.

Donc `cd` ne doit pas etre execute dans un child simple qui disparaitrait
juste apres.

### Commande externe

Exemple :

```sh
ls -l
```

Le shell fait :

```txt
find_path("ls")
fork()
child:
  redirections
  execve("/bin/ls", args, env)
parent:
  waitpid()
  update exit_code
```

---

## 10. Pipes

Fichiers :

```txt
src/executor/executor_pipes.c
src/executor/executor_pipe_child.c
```

Un pipeline :

```sh
echo hello | wc -c
```

necessite deux enfants :

```txt
child 1: echo hello
child 2: wc -c
```

et un pipe entre les deux :

```txt
stdout de echo -> pipe -> stdin de wc
```

### pipe

`pipe(fd)` donne :

```txt
fd[0] = lecture
fd[1] = ecriture
```

### dup2

Pour connecter echo au pipe :

```txt
dup2(fd[1], STDOUT_FILENO)
```

Pour connecter wc au pipe :

```txt
dup2(prev_fd, STDIN_FILENO)
```

### Pourquoi fermer les fd ?

Si le parent garde un fd d'ecriture ouvert, le lecteur peut attendre sans fin,
car il ne voit jamais EOF.

Donc le parent ferme les fd inutiles avec :

```txt
close_parent_pipe_fds
```

### Code retour du pipeline

Bash donne le code retour de la derniere commande.

Exemple :

```sh
false | true
echo $?
```

Affiche :

```txt
0
```

Ton code garde `last_pid` pour mettre `shell->exit_code` avec le status de la
derniere commande.

---

## 11. PATH et execve

Fichier :

```txt
src/executor/executor_path.c
```

Quand l'utilisateur tape :

```sh
ls
```

le shell doit chercher `ls` dans `PATH`.

Exemple :

```txt
PATH=/usr/local/bin:/usr/bin:/bin
```

Le shell teste :

```txt
/usr/local/bin/ls
/usr/bin/ls
/bin/ls
```

Le premier executable trouve est utilise.

Si la commande contient `/` :

```sh
./script.sh
/bin/ls
```

alors on ne cherche pas dans PATH.

On teste directement le chemin.

### Erreurs

Commande simple introuvable :

```sh
nosuchcmd
```

Erreur :

```txt
command not found
```

Code :

```txt
127
```

Chemin explicite introuvable :

```sh
./missing
```

Erreur :

```txt
No such file or directory
```

---

## 12. Builtins

Fichiers :

```txt
src/builtins/
src/executor/executor_builtin.c
src/executor/executor_builtin_helpers.c
```

Builtins obligatoires :

```txt
echo
cd
pwd
export
unset
env
exit
```

### Pourquoi certains builtins tournent dans le parent ?

`cd` change le repertoire courant.

Si on faisait :

```txt
fork
child: cd ..
child termine
```

le parent resterait dans le meme dossier.

Donc `cd` doit tourner dans le parent.

Pareil pour :

```txt
export
unset
exit
```

### Builtins dans un pipeline

Dans un pipeline, les commandes tournent dans des enfants.

Exemple :

```sh
cd .. | cat
```

Le `cd` du pipeline ne doit pas changer le dossier du shell parent.

Ton code execute donc les builtins de pipeline dans le child.

### export

`export` sans argument affiche les variables triees :

```sh
export
```

Format :

```txt
declare -x NAME="value"
```

`export A=1` ajoute ou remplace `A`.

`export A` ajoute une variable exportee sans valeur.

Elle apparait dans `export`, mais pas dans `env`.

### unset

`unset A` supprime `A` de `shell->env`.

Si `A` n'existe pas, ce n'est pas une erreur.

### exit

Cas importants :

```sh
exit
exit 42
exit abc
exit 1 2
```

`exit abc` quitte avec `2`.

`exit 1 2` ne quitte pas, mais met `$?` a `2`, car il y a trop d'arguments.

---

## 13. Signaux

Fichier :

```txt
src/signals/signals.c
```

### Au prompt

Ctrl-C :

```txt
nouvelle ligne
ligne courante effacee
nouveau prompt
$? = 130
```

Ctrl-\ :

```txt
ignore
```

Ctrl-D :

```txt
readline retourne NULL
le shell quitte
```

### Pendant une commande externe

Exemple :

```sh
sleep 10
```

Ctrl-C doit tuer `sleep`, pas le shell parent.

Donc :

```txt
parent ignore SIGINT pendant waitpid
child remet SIGINT par defaut
```

Apres `waitpid`, le parent remet les signaux du prompt.

### Codes retour de signaux

Convention :

```txt
128 + signal
```

Exemples :

```txt
SIGINT  = 2 -> 130
SIGQUIT = 3 -> 131
```

---

## 14. Liberation memoire

Fichier :

```txt
src/free/free.c
```

Chaque ligne tapee alloue :

```txt
tokens
cmds
args
redirs
strings
heredoc fd parfois
```

Apres execution :

```c
free_tokens(&tokens);
free_cmds(&cmds);
```

`free_cmds` libere aussi les redirections.

Important :

Les values des tokens operateurs comme `"|"` ou `">"` ne sont pas malloc.
Donc `free_tokens` ne free que les `TK_WORD`.

---

## 15. Exemple complet

Commande :

```sh
echo "$USER" > out | wc -c
```

### Lexer

```txt
WORD echo
WORD "$USER"
REDIR_OUT >
WORD out
PIPE |
WORD wc
WORD -c
```

### Parser

```txt
cmd1:
  args = ["echo", "\"$USER\"", NULL]
  redirs = [R_OUT, "out"]
  next = cmd2

cmd2:
  args = ["wc", "-c", NULL]
```

### Expander

Si USER=krimi :

```txt
cmd1 args = ["echo", "krimi", NULL]
redir file = "out"
```

### Executor

Comme il y a un pipe :

```txt
execute_pipes
```

Mais attention :

`cmd1` a une redirection `> out`.

Donc stdout de `cmd1` est remplace par `out`.

Le pipe existe, mais la redirection explicite gagne.

Donc `wc -c` peut ne rien recevoir du pipe.

C'est normal : les redirections sont appliquees apres les pipes dans le child,
pour reproduire bash.

---

## 16. Ordre conseille pour lire le code

Lis dans cet ordre :

```txt
1. src/main.c
2. includes/minishell.h
3. src/lexer/lexer.c
4. src/utils/utils.c
5. src/parser/parser.c
6. src/parser/parser_core.c
7. src/parser/parser_pipe.c
8. src/parser/parser_redir.c
9. src/expander/expander_arg.c
10. src/expander/expander_quotes.c
11. src/expander/expander_vars.c
12. src/expander/expander_cmd.c
13. src/executor/executor_single.c
14. src/executor/executor_pipes.c
15. src/executor/executor_pipe_child.c
16. src/executor/executor_redirections.c
17. src/executor/executor_heredoc.c
18. src/builtins/
19. src/signals/signals.c
20. src/free/free.c
```

---

## 17. Questions typiques a l'oral

### Pourquoi copier envp ?

Parce que `export` et `unset` doivent modifier l'environnement du minishell.
On veut donc un tableau que le programme possede et peut realloc/free.

### Pourquoi cd doit tourner dans le parent ?

Parce que le repertoire courant appartient au processus.
Si `cd` tourne dans un enfant, le parent ne change pas de dossier.

### Pourquoi 130 pour Ctrl-C ?

Parce que Ctrl-C envoie `SIGINT`, dont le numero est `2`.
Les shells utilisent `128 + signal`, donc `128 + 2 = 130`.

### Pourquoi les heredocs sont prepares avant les forks ?

Pour reproduire bash et eviter de melanger lecture heredoc avec execution des
commandes du pipeline.

### Pourquoi appliquer les redirections apres avoir branche les pipes ?

Parce qu'une redirection explicite doit pouvoir remplacer le pipe.

Exemple :

```sh
echo hi | cat < file
```

`cat` lit `file`, pas le pipe.

### Pourquoi supprimer certains arguments vides apres expansion ?

Parce que bash supprime les expansions vides non quotees.

```sh
echo $EMPTY
```

ne passe pas d'argument vide.

Mais :

```sh
echo "$EMPTY"
```

passe un argument vide.

---

## 18. Avis sur les deux dossiers

Tu peux garder la version commentee comme version finale si tu l'aimes mieux.

Mais je conseille de ne pas supprimer `rendu_minishell/` tout de suite.

Pourquoi ?

- c'est une sauvegarde propre ;
- elle est plus courte si tu veux comparer ;
- si la Norminette se plaint de commentaires trop longs ou d'un fichier trop
  charge, tu pourras revenir facilement a la version propre ;
- en evaluation, un code tres commente peut etre bien, mais il doit rester
  lisible et conforme a la norme.

Mon conseil :

```txt
Garde les deux pour l'instant.
Utilise rendu_minishell_ligne_par_ligne pour apprendre et reviser.
Quand tu es sure, on pourra remplacer ou supprimer l'autre proprement.
```

