# Microshell — Explication complète pas à pas

## 1. Objectif du projet

Le but de `microshell` est de créer un mini shell capable d’exécuter des commandes passées en arguments.

Exemple :

```bash
./microshell /bin/echo hello
```

doit faire comme :

```bash
/bin/echo hello
```

Résultat :

```txt
hello
```

Le programme doit aussi gérer :

```txt
;   -> sépare deux commandes
|   -> pipe entre deux commandes
cd  -> change de dossier
```

Exemple :

```bash
./microshell /bin/echo hello ";" /bin/pwd
```

Résultat :

```txt
hello
/home/user
```

---

# 2. Rappel important : `argv`

Quand tu lances :

```bash
./microshell /bin/echo hello ";" /bin/pwd
```

Ton `argv` ressemble à ça :

```txt
argv[0] = ./microshell
argv[1] = /bin/echo
argv[2] = hello
argv[3] = ;
argv[4] = /bin/pwd
argv[5] = NULL
```

Visuellement :

```txt
[ ./microshell ][ /bin/echo ][ hello ][ ; ][ /bin/pwd ][ NULL ]
```

Le travail du programme est de découper ça en commandes :

```txt
Commande 1 : /bin/echo hello
Commande 2 : /bin/pwd
```

---

# 3. Fonction `ft_putstr_fd2`

Code :

```c
void	ft_putstr_fd2(char *str, char *arg)
{
	while (*str)
		write(2, str++, 1);
	if (arg)
		while (*arg)
			write(2, arg++, 1);
	write(2, "\n", 1);
}
```

## Rôle

Cette fonction affiche un message d’erreur sur `stderr`.

```txt
fd 0 = stdin
fd 1 = stdout
fd 2 = stderr
```

Donc :

```c
write(2, str, 1);
```

veut dire :

```txt
écris sur la sortie d'erreur
```

---

## Exemple

Appel :

```c
ft_putstr_fd2("error: fatal", NULL);
```

Résultat :

```txt
error: fatal
```

Appel :

```c
ft_putstr_fd2("error: cannot execute ", "/fake/cmd");
```

Résultat :

```txt
error: cannot execute /fake/cmd
```

---

## Différence entre `arg` et `*arg`

Il faut faire :

```c
if (arg)
```

Pas :

```c
if (*arg)
```

Parce que `arg` peut être `NULL`.

```c
if (arg)
```

veut dire :

```txt
Est-ce que le pointeur existe ?
```

```c
if (*arg)
```

veut dire :

```txt
Va lire le premier caractère de arg
```

Si `arg == NULL`, faire `*arg` provoque un segfault.

---

# 4. Fonction `ft_execute`

Code :

```c
void	ft_execute(char *argv[], int i, int tmp_fd, char *env[])
{
	argv[i] = NULL;
	dup2(tmp_fd, STDIN_FILENO);
	close(tmp_fd);
	execve(argv[0], argv, env);
	ft_putstr_fd2("error: cannot execute ", argv[0]);
	exit(1);
}
```

## Rôle général

Cette fonction est appelée dans le **child**.

Elle sert à :

```txt
1. Couper argv au bon endroit
2. Brancher stdin sur tmp_fd
3. Lancer la commande avec execve
4. Afficher une erreur si execve échoue
```

---

## 4.1. `argv[i] = NULL`

Exemple :

```bash
./microshell /bin/echo hello ";" /bin/pwd
```

À un moment, `argv` pointe sur :

```txt
[ /bin/echo ][ hello ][ ; ][ /bin/pwd ][ NULL ]
```

Et `i = 2`, parce que `argv[2]` est `;`.

Avant :

```txt
argv
 |
 v
[ /bin/echo ][ hello ][ ; ][ /bin/pwd ][ NULL ]
```

Après :

```c
argv[i] = NULL;
```

ça devient :

```txt
argv
 |
 v
[ /bin/echo ][ hello ][ NULL ][ /bin/pwd ][ NULL ]
```

Donc `execve` voit seulement :

```txt
/bin/echo hello
```

Important : `execve` lit les arguments jusqu’au premier `NULL`.

---

## 4.2. Pourquoi ça ne casse pas le parent ?

`ft_execute` est appelée dans le child après `fork`.

Après `fork`, on a :

```txt
parent
  |
  +---- child
```

Le child a sa propre copie de la mémoire.

Donc dans le child :

```c
argv[i] = NULL;
```

ne casse pas le tableau du parent.

Le parent peut continuer à lire la suite des commandes.

---

## 4.3. `dup2(tmp_fd, STDIN_FILENO)`

Code :

```c
dup2(tmp_fd, STDIN_FILENO);
```

`STDIN_FILENO` vaut `0`.

Donc cette ligne veut dire :

```txt
Remplace stdin par tmp_fd
```

Avant :

```txt
fd 0    -> clavier
tmp_fd  -> pipe ou stdin sauvegardé
```

Après :

```txt
fd 0    -> même chose que tmp_fd
tmp_fd  -> même chose que fd 0
```

Donc si la commande lit sur stdin, elle lira depuis `tmp_fd`.

---

## 4.4. `close(tmp_fd)`

Code :

```c
close(tmp_fd);
```

Après `dup2`, `tmp_fd` est devenu inutile.

Avant `close` :

```txt
fd 0    -> pipe read
tmp_fd  -> pipe read
```

Après `close(tmp_fd)` :

```txt
fd 0    -> pipe read
tmp_fd  -> fermé
```

La commande peut toujours lire, parce que `fd 0` est ouvert.

---

## 4.5. `execve`

Code :

```c
execve(argv[0], argv, env);
```

Exemple :

```txt
argv[0] = /bin/echo
argv[1] = hello
argv[2] = NULL
```

Donc :

```c
execve("/bin/echo", argv, env);
```

Important :

```txt
execve ne crée pas un nouveau processus.
execve remplace le processus actuel.
```

Schéma :

```txt
child microshell
      |
      | execve("/bin/echo")
      v
child devient /bin/echo
```

Si `execve` réussit, on ne revient jamais dans `ft_execute`.

---

## 4.6. Les lignes après `execve`

Code :

```c
ft_putstr_fd2("error: cannot execute ", argv[0]);
exit(1);
```

Ces lignes s’exécutent seulement si `execve` échoue.

Exemple :

```bash
./microshell /fake/command
```

Résultat :

```txt
error: cannot execute /fake/command
```

Puis le child quitte avec :

```c
exit(1);
```

---

# 5. Le `main`

Code complet étudié :

```c
int	main(int argc, char *argv[], char *env[])
{
	int	i;
	int	fd[2];
	int	tmp_fd;

	(void)argc;

	i = 0;
	tmp_fd = dup(STDIN_FILENO);
	while (argv[i] && argv[i + 1])
	{
		argv = &argv[i + 1];
		i = 0;
		while (argv[i] && strcmp(argv[i], ";") && strcmp(argv[i], "|"))
			i++;
		if (strcmp(argv[0], "cd") == 0)
		{
			if (i != 2)
				ft_putstr_fd2("error: cd: bad arguments", NULL);
			else if (chdir(argv[1]) != 0)
				ft_putstr_fd2("error: cd: cannot change directory to ", argv[1]);
		}
		else if (i != 0 && (argv[i] == NULL || strcmp(argv[i], ";") == 0))
		{
			if (fork() == 0)
				ft_execute(argv, i, tmp_fd, env);
			else
			{
				close(tmp_fd);
				while (waitpid(-1, NULL, WUNTRACED) != -1)
					;
				tmp_fd = dup(STDIN_FILENO);
			}
		}
		else if (i != 0 && strcmp(argv[i], "|") == 0)
		{
			pipe(fd);
			if (fork() == 0)
			{
				dup2(fd[1], STDOUT_FILENO);
				close(fd[0]);
				close(fd[1]);
				ft_execute(argv, i, tmp_fd, env);
			}
			else
			{
				close(fd[1]);
				close(tmp_fd);
				tmp_fd = fd[0];
			}
		}
	}
	close(tmp_fd);
	return (0);
}
```

---

# 6. Variables du `main`

```c
int	i;
int	fd[2];
int	tmp_fd;
```

## `i`

`i` sert à avancer dans `argv`.

Il compte les arguments d’une commande jusqu’à trouver :

```txt
;
|
NULL
```

---

## `fd[2]`

`fd` sert pour `pipe`.

Quand on fait :

```c
pipe(fd);
```

on obtient :

```txt
fd[0] = côté lecture du pipe
fd[1] = côté écriture du pipe
```

Schéma :

```txt
fd[1] ---> pipe ---> fd[0]
write              read
```

---

## `tmp_fd`

`tmp_fd` représente l’entrée de la commande actuelle.

Au début :

```c
tmp_fd = dup(STDIN_FILENO);
```

Donc :

```txt
tmp_fd = copie du stdin normal
```

Schéma :

```txt
fd 0    -> clavier
tmp_fd  -> clavier aussi
```

Mais après un pipe, `tmp_fd` devient le côté lecture du pipe.

Exemple :

```bash
/bin/echo hello | /bin/cat
```

Pour `/bin/cat`, `tmp_fd` doit être :

```txt
lecture du pipe
```

---

# 7. Pourquoi `(void)argc` ?

Code :

```c
(void)argc;
```

Dans ce code, `argc` n’est pas utilisé.

Mais avec :

```bash
gcc -Wall -Wextra -Werror
```

un argument inutilisé devient une erreur.

Donc on écrit :

```c
(void)argc;
```

pour dire au compilateur :

```txt
Je sais que argc existe.
Je choisis de ne pas l'utiliser.
Ne me donne pas de warning.
```

---

# 8. Début de la boucle principale

Code :

```c
i = 0;
tmp_fd = dup(STDIN_FILENO);
while (argv[i] && argv[i + 1])
```

Au début :

```txt
argv[0] = ./microshell
argv[1] = /bin/echo
argv[2] = hello
argv[3] = NULL
```

La condition :

```c
while (argv[i] && argv[i + 1])
```

avec `i = 0` vérifie :

```txt
argv[0] existe ?
argv[1] existe ?
```

Pourquoi `argv[i + 1]` ?

Parce que `argv[0]` est le nom du programme.

S’il n’y a pas de commande après, ça ne sert à rien de continuer.

---

# 9. Ligne très importante : `argv = &argv[i + 1]`

Code :

```c
argv = &argv[i + 1];
```

Cette ligne décale le début du tableau.

Au tout début :

```txt
argv
 |
 v
[ ./microshell ][ /bin/echo ][ hello ][ ; ][ /bin/pwd ][ NULL ]
```

`i = 0`.

Donc :

```c
argv = &argv[0 + 1];
```

Après :

```txt
argv
 |
 v
[ /bin/echo ][ hello ][ ; ][ /bin/pwd ][ NULL ]
```

Maintenant, `argv[0]` est la commande à exécuter :

```txt
argv[0] = /bin/echo
```

---

## Après une commande

Exemple :

```bash
./microshell /bin/echo hello ";" /bin/pwd
```

Pendant la première commande :

```txt
argv
 |
 v
[ /bin/echo ][ hello ][ ; ][ /bin/pwd ][ NULL ]
```

Le programme trouve `;` à l’index `2`.

Donc `i = 2`.

À la prochaine boucle :

```c
argv = &argv[i + 1];
```

devient :

```c
argv = &argv[3];
```

Donc :

```txt
argv
 |
 v
[ /bin/pwd ][ NULL ]
```

Le programme passe à la commande suivante.

---

# 10. Compter les arguments de la commande

Code :

```c
i = 0;
while (argv[i] && strcmp(argv[i], ";") && strcmp(argv[i], "|"))
	i++;
```

Cette boucle avance jusqu’à trouver :

```txt
;
|
NULL
```

Exemple :

```txt
[ /bin/echo ][ hello ][ ; ][ /bin/pwd ][ NULL ]
```

Étapes :

```txt
i = 0 -> argv[0] = /bin/echo -> pas ; ou |
i = 1 -> argv[1] = hello     -> pas ; ou |
i = 2 -> argv[2] = ;         -> stop
```

Donc :

```txt
i = 2
```

Ça veut dire :

```txt
La commande a 2 éléments :
argv[0] = /bin/echo
argv[1] = hello
```

---

# 11. Cas spécial : `cd`

Code :

```c
if (strcmp(argv[0], "cd") == 0)
```

Si la commande est `cd`, on ne fait pas `fork`.

Pourquoi ?

Parce que `cd` doit changer le dossier du parent.

Si tu faisais `cd` dans un child :

```txt
parent
  |
  fork
  |
  child fait cd
```

Le child changerait de dossier, puis il mourrait.

Le parent resterait dans l’ancien dossier.

Donc `cd` doit être exécuté directement dans le parent.

---

## Vérifier les arguments de `cd`

Code :

```c
if (i != 2)
	ft_putstr_fd2("error: cd: bad arguments", NULL);
```

Pour `cd`, il faut exactement :

```txt
cd chemin
```

Donc :

```txt
argv[0] = cd
argv[1] = chemin
```

Ça fait `i = 2`.

Exemple correct :

```bash
./microshell cd /tmp
```

Exemple incorrect :

```bash
./microshell cd
```

ou :

```bash
./microshell cd /tmp /home
```

Résultat :

```txt
error: cd: bad arguments
```

---

## `chdir`

Code :

```c
else if (chdir(argv[1]) != 0)
	ft_putstr_fd2("error: cd: cannot change directory to ", argv[1]);
```

`chdir` change le dossier courant.

Si `chdir` échoue, on affiche :

```txt
error: cd: cannot change directory to chemin
```

---

# 12. Cas commande normale sans pipe

Code :

```c
else if (i != 0 && (argv[i] == NULL || strcmp(argv[i], ";") == 0))
```

Ce cas veut dire :

```txt
J'ai une commande normale
et elle se termine par NULL ou ;
```

Exemple :

```bash
./microshell /bin/echo hello
```

ou :

```bash
./microshell /bin/echo hello ";" /bin/pwd
```

Ici, `/bin/echo hello` se termine par `;`.

---

## Fork

Code :

```c
if (fork() == 0)
	ft_execute(argv, i, tmp_fd, env);
```

`fork` crée un child.

Schéma :

```txt
parent microshell
       |
       fork()
       |
       +---- child
```

Dans le child, `fork()` retourne `0`.

Donc le child fait :

```c
ft_execute(argv, i, tmp_fd, env);
```

Il prépare les fd puis lance la commande avec `execve`.

---

## Parent après une commande normale

Code :

```c
else
{
	close(tmp_fd);
	while (waitpid(-1, NULL, WUNTRACED) != -1)
		;
	tmp_fd = dup(STDIN_FILENO);
}
```

Le parent fait 3 choses :

```txt
1. Ferme tmp_fd
2. Attend tous les enfants
3. Réinitialise tmp_fd sur stdin normal
```

---

## Pourquoi attendre ici ?

Quand on arrive à `;` ou à la fin, ça veut dire :

```txt
Le pipeline actuel est terminé
```

Donc on peut attendre tous les enfants du pipeline.

Exemple :

```bash
cmd1 | cmd2 | cmd3 ; cmd4
```

On attend `cmd1`, `cmd2`, `cmd3` avant de passer proprement à `cmd4`.

---

# 13. Cas pipe `|`

Code :

```c
else if (i != 0 && strcmp(argv[i], "|") == 0)
```

Ce cas veut dire :

```txt
La commande actuelle est suivie d'un pipe
```

Exemple :

```bash
./microshell /bin/echo hello "|" /usr/bin/wc -c
```

---

## Créer le pipe

Code :

```c
pipe(fd);
```

Après `pipe(fd)` :

```txt
fd[0] = lecture
fd[1] = écriture
```

Schéma :

```txt
fd[1] ---> pipe ---> fd[0]
```

---

## Child du pipe

Code :

```c
if (fork() == 0)
{
	dup2(fd[1], STDOUT_FILENO);
	close(fd[0]);
	close(fd[1]);
	ft_execute(argv, i, tmp_fd, env);
}
```

Le child doit écrire dans le pipe.

Donc on fait :

```c
dup2(fd[1], STDOUT_FILENO);
```

`STDOUT_FILENO` vaut `1`.

Ça veut dire :

```txt
Remplace stdout par fd[1]
```

Avant :

```txt
stdout -> terminal
fd[1]  -> écriture du pipe
```

Après :

```txt
stdout -> écriture du pipe
fd[1]  -> écriture du pipe
```

Donc si la commande écrit sur stdout, ça part dans le pipe.

---

## Fermer les fd inutiles dans le child

Code :

```c
close(fd[0]);
close(fd[1]);
```

Le child qui écrit n’a pas besoin de lire le pipe.

Donc il ferme :

```txt
fd[0] = lecture du pipe
```

Et après `dup2`, `fd[1]` est copié dans stdout.

Donc il ferme aussi :

```txt
fd[1] = ancien fd d'écriture
```

Il garde seulement :

```txt
stdout -> pipe write
```

---

## Ensuite le child exécute la commande

Code :

```c
ft_execute(argv, i, tmp_fd, env);
```

Dans `ft_execute`, il fait aussi :

```c
dup2(tmp_fd, STDIN_FILENO);
```

Donc pour une commande au milieu d’un pipe :

```bash
cmd1 | cmd2 | cmd3
```

elle aura :

```txt
stdin  -> pipe précédent
stdout -> pipe suivant
```

---

# 14. Parent dans le cas pipe

Code :

```c
else
{
	close(fd[1]);
	close(tmp_fd);
	tmp_fd = fd[0];
}
```

Le parent ne va pas écrire dans le pipe.

Donc il ferme :

```c
close(fd[1]);
```

Ensuite il ferme l’ancien `tmp_fd`.

Puis :

```c
tmp_fd = fd[0];
```

Ça veut dire :

```txt
La prochaine commande devra lire depuis ce pipe
```

Schéma :

```bash
/bin/echo hello | /usr/bin/wc -c
```

Après avoir lancé `/bin/echo hello`, le parent garde :

```txt
tmp_fd = lecture du pipe
```

Donc quand il lancera `/usr/bin/wc -c`, `ft_execute` fera :

```c
dup2(tmp_fd, STDIN_FILENO);
```

Et `wc` lira la sortie de `echo`.

---

# 15. Exemple complet : `/bin/echo hello | /usr/bin/wc -c`

Commande :

```bash
./microshell /bin/echo hello "|" /usr/bin/wc -c
```

## argv au début

```txt
[ ./microshell ][ /bin/echo ][ hello ][ | ][ /usr/bin/wc ][ -c ][ NULL ]
```

---

## Première boucle

Après :

```c
argv = &argv[i + 1];
```

on obtient :

```txt
[ /bin/echo ][ hello ][ | ][ /usr/bin/wc ][ -c ][ NULL ]
```

Le programme compte jusqu’à `|`.

```txt
i = 2
```

Commande actuelle :

```txt
/bin/echo hello
```

Comme `argv[i]` est `|`, on entre dans le cas pipe.

---

## Pipe créé

```txt
fd[1] ---> pipe ---> fd[0]
```

Le child de `echo` fait :

```txt
stdout -> fd[1]
```

Donc :

```txt
/bin/echo hello
        |
        v
      pipe
```

Le parent garde :

```txt
tmp_fd = fd[0]
```

Donc la prochaine commande lira depuis le pipe.

---

## Deuxième boucle

Maintenant `argv` avance après le `|`.

```txt
[ /usr/bin/wc ][ -c ][ NULL ]
```

Le programme compte jusqu’à `NULL`.

```txt
i = 2
```

Commande actuelle :

```txt
/usr/bin/wc -c
```

Comme c’est la fin, on entre dans le cas commande normale.

Le child de `wc` fait dans `ft_execute` :

```c
dup2(tmp_fd, STDIN_FILENO);
```

Donc :

```txt
stdin de wc = lecture du pipe
```

Schéma final :

```txt
/bin/echo hello
      |
      v
    pipe
      |
      v
/usr/bin/wc -c
```

Résultat :

```txt
6
```

Pourquoi `6` ?

Parce que `echo hello` écrit :

```txt
hello\n
```

Donc 6 caractères.

---

# 16. Exemple complet avec `;`

Commande :

```bash
./microshell /bin/echo hello ";" /bin/echo bye
```

## Début

```txt
[ ./microshell ][ /bin/echo ][ hello ][ ; ][ /bin/echo ][ bye ][ NULL ]
```

Première commande :

```txt
/bin/echo hello
```

Elle se termine par `;`.

Le programme fork, exécute, attend les enfants, puis réinitialise `tmp_fd`.

Résultat :

```txt
hello
```

Puis il avance après `;`.

Deuxième commande :

```txt
/bin/echo bye
```

Résultat :

```txt
bye
```

Résultat final :

```txt
hello
bye
```

---

# 17. Résumé du rôle de `tmp_fd`

`tmp_fd` est la clé du programme.

Au début :

```txt
tmp_fd = stdin normal
```

Pour une commande normale :

```txt
commande lit depuis stdin normal
```

Pour un pipe :

```bash
cmd1 | cmd2
```

Après `cmd1`, le parent fait :

```c
tmp_fd = fd[0];
```

Donc :

```txt
tmp_fd = lecture du pipe
```

Puis `cmd2` fait :

```c
dup2(tmp_fd, STDIN_FILENO);
```

Donc :

```txt
stdin de cmd2 = pipe précédent
```

Schéma :

```txt
cmd1 stdout -> pipe write
cmd2 stdin  <- pipe read
```

---

# 18. Résumé du programme entier

Le programme fait une boucle sur `argv`.

À chaque tour :

```txt
1. Avancer jusqu'à la prochaine commande
2. Compter les arguments jusqu'à ;, | ou NULL
3. Si la commande est cd :
      exécuter cd dans le parent
4. Sinon si la commande finit par ; ou NULL :
      fork
      child exécute la commande
      parent attend les enfants
5. Sinon si la commande finit par | :
      créer un pipe
      child écrit dans le pipe
      parent garde la lecture du pipe pour la prochaine commande
```

---

# 19. Schéma mental final

Commande :

```bash
cmd1 | cmd2 ; cmd3
```

devient :

```txt
cmd1 stdout -> pipe -> cmd2 stdin

puis attendre cmd1 et cmd2

puis lancer cmd3 normalement
```

Visuellement :

```txt
cmd1
 |
 v
pipe
 |
 v
cmd2

--- ; ---

cmd3
```

---

# 20. Pièges importants

## 20.1. Il manque des checks d’erreur

Dans une version plus propre, il faudrait vérifier :

```c
dup()
pipe()
fork()
dup2()
close()
```

Exemple :

```c
if (pipe(fd) == -1)
	ft_putstr_fd2("error: fatal", NULL);
```

Le sujet exam demande généralement :

```txt
error: fatal
```

si un syscall important échoue.

---

## 20.2. `cd` doit être dans le parent

Ne fais pas `cd` dans un child.

Sinon le parent ne change pas de dossier.

---

## 20.3. Il faut bien fermer les fd

Si tu oublies de fermer un côté du pipe, certaines commandes peuvent bloquer.

Exemple dangereux :

```bash
./microshell /bin/cat /dev/urandom "|" /usr/bin/head -c 10
```

Si les fd sont mal fermés, ça peut ne jamais terminer.

---

## 20.4. `execve` ne revient pas si ça marche

Après :

```c
execve(argv[0], argv, env);
```

si la commande marche, le code après ne s’exécute jamais.

Donc le code suivant sert uniquement aux erreurs :

```c
ft_putstr_fd2("error: cannot execute ", argv[0]);
exit(1);
```

---

# 21. Mini résumé à mémoriser

```txt
argv = &argv[i + 1]
    -> avance à la prochaine commande

i
    -> compte les arguments de la commande actuelle

argv[i] = NULL
    -> coupe la commande pour execve

tmp_fd
    -> stdin de la commande actuelle

pipe(fd)
    -> crée un tuyau entre deux commandes

dup2(fd[1], STDOUT_FILENO)
    -> stdout écrit dans le pipe

dup2(tmp_fd, STDIN_FILENO)
    -> stdin lit depuis tmp_fd

execve
    -> remplace le child par la vraie commande

cd
    -> doit être exécuté dans le parent
```

---

# 22. Version très courte de l’idée

Le microshell lit les arguments comme une phrase :

```txt
/bin/echo hello | /usr/bin/wc -c ; /bin/pwd
```

Il découpe :

```txt
Commande 1 : /bin/echo hello
Pipe
Commande 2 : /usr/bin/wc -c
Point-virgule
Commande 3 : /bin/pwd
```

Puis il branche les entrées/sorties avec `dup2`.

```txt
echo stdout -> pipe -> wc stdin
```

Et il lance chaque commande avec `execve`.

---

# 23. Fiche de révision : ordre pour réécrire le code

Cette fiche sert à savoir quoi écrire dans l'ordre pendant l'exam.

## 1. Écrire les includes

Tu as besoin de :

```c
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>
```

Pourquoi :

```txt
unistd.h    -> write, dup, dup2, close, pipe, fork, chdir, execve
sys/wait.h -> waitpid
string.h   -> strcmp
stdlib.h   -> exit
```

---

## 2. Écrire la fonction qui affiche les erreurs

Objectif :

```txt
Afficher un message sur stderr.
Si arg existe, l'afficher après le message.
Ajouter un \n à la fin.
```

Forme à retenir :

```c
void	ft_putstr_fd2(char *str, char *arg)
{
	while (*str)
		write(2, str++, 1);
	if (arg)
		while (*arg)
			write(2, arg++, 1);
	write(2, "\n", 1);
}
```

À utiliser pour :

```txt
error: fatal
error: cd: bad arguments
error: cd: cannot change directory to 
error: cannot execute 
```

---

## 3. Écrire `ft_execute`

Cette fonction s'exécute dans le child.

Objectif :

```txt
1. Couper la commande à l'endroit du ; ou |
2. Brancher stdin sur tmp_fd
3. Fermer tmp_fd
4. Lancer execve
5. Si execve échoue, afficher l'erreur et exit
```

Forme à retenir :

```c
void	ft_execute(char *argv[], int i, int tmp_fd, char *env[])
{
	argv[i] = NULL;
	dup2(tmp_fd, STDIN_FILENO);
	close(tmp_fd);
	execve(argv[0], argv, env);
	ft_putstr_fd2("error: cannot execute ", argv[0]);
	exit(1);
}
```

Phrase mentale :

```txt
Le child prépare ses fd, puis il devient la commande avec execve.
```

---

## 4. Écrire le début du `main`

Signature :

```c
int	main(int argc, char *argv[], char *env[])
```

Variables :

```c
int	i;
int	fd[2];
int	tmp_fd;
```

Début :

```c
(void)argc;
i = 0;
tmp_fd = dup(STDIN_FILENO);
```

Pourquoi `tmp_fd` :

```txt
tmp_fd représente l'entrée de la commande actuelle.
Au début, c'est une copie de stdin.
Après un pipe, ça devient la lecture du pipe.
```

---

## 5. Faire la boucle principale

Condition :

```c
while (argv[i] && argv[i + 1])
```

Au début de chaque tour :

```c
argv = &argv[i + 1];
i = 0;
```

Pourquoi :

```txt
argv avance au début de la prochaine commande.
i repart à 0 pour compter cette commande.
```

Ensuite compter les arguments :

```c
while (argv[i] && strcmp(argv[i], ";") && strcmp(argv[i], "|"))
	i++;
```

Après cette boucle :

```txt
i = nombre d'éléments de la commande
argv[i] = NULL, ; ou |
```

---

## 6. Cas 1 dans le main : `cd`

À tester en premier :

```c
if (strcmp(argv[0], "cd") == 0)
```

Règles :

```txt
cd doit être fait dans le parent.
cd doit avoir exactement 1 argument.
```

Code :

```c
if (i != 2)
	ft_putstr_fd2("error: cd: bad arguments", NULL);
else if (chdir(argv[1]) != 0)
	ft_putstr_fd2("error: cd: cannot change directory to ", argv[1]);
```

Phrase mentale :

```txt
cd ne fork pas, sinon le parent ne change pas de dossier.
```

---

## 7. Cas 2 dans le main : commande normale

Condition :

```c
else if (i != 0 && (argv[i] == NULL || strcmp(argv[i], ";") == 0))
```

Ça veut dire :

```txt
La commande existe.
Elle finit à la fin ou avant un ;.
```

Code côté child :

```c
if (fork() == 0)
	ft_execute(argv, i, tmp_fd, env);
```

Code côté parent :

```c
else
{
	close(tmp_fd);
	while (waitpid(-1, NULL, WUNTRACED) != -1)
		;
	tmp_fd = dup(STDIN_FILENO);
}
```

Pourquoi :

```txt
On attend tous les enfants du pipeline.
Puis on remet tmp_fd sur stdin normal.
```

---

## 8. Cas 3 dans le main : pipe

Condition :

```c
else if (i != 0 && strcmp(argv[i], "|") == 0)
```

Ça veut dire :

```txt
La commande actuelle envoie sa sortie dans la commande suivante.
```

Créer le pipe :

```c
pipe(fd);
```

Code côté child :

```c
if (fork() == 0)
{
	dup2(fd[1], STDOUT_FILENO);
	close(fd[0]);
	close(fd[1]);
	ft_execute(argv, i, tmp_fd, env);
}
```

Code côté parent :

```c
else
{
	close(fd[1]);
	close(tmp_fd);
	tmp_fd = fd[0];
}
```

Pourquoi :

```txt
Le child écrit dans le pipe.
Le parent garde la lecture du pipe pour la prochaine commande.
```

---

## 9. Fin du `main`

À la fin :

```c
close(tmp_fd);
return (0);
```

---

## 10. Schéma ultra court à mémoriser

```txt
includes
fonction erreur
ft_execute
main:
    init tmp_fd
    boucle sur argv
        avancer argv
        compter jusqu'à ; | NULL
        si cd:
            chdir dans le parent
        sinon si fin ou ;:
            fork
            child execute
            parent wait tous les enfants
            tmp_fd = stdin normal
        sinon si |:
            pipe
            child stdout -> pipe
            parent tmp_fd = pipe read
    close tmp_fd
```

---

## 11. Les phrases à te répéter

```txt
argv = &argv[i + 1]
    -> je passe à la prochaine commande

i
    -> je compte les arguments de la commande actuelle

argv[i] = NULL
    -> je coupe la commande pour execve

tmp_fd
    -> c'est l'entrée de la commande actuelle

commande normale
    -> j'attends, puis je remets tmp_fd sur stdin

pipe
    -> je garde fd[0] dans tmp_fd pour la prochaine commande

cd
    -> dans le parent, jamais dans le child
```
