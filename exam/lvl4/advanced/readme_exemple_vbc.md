# Exemple complet : comprendre l'avancement du parser avec `2+3*4`

Expression de départ :

```txt
2 + 3 * 4 \0
^
p.s
```

Le curseur `p.s` pointe toujours sur le caractère actuellement lu.

Le programme commence dans `main` avec :

```c
parse_expr(&p, &result);
```

---

## Étape 1 : `parse_expr` commence

### Code exécuté

```c
if (parse_term(p, value))
	return (1);
```

`parse_expr` ne lit pas directement un chiffre.

Elle appelle d'abord `parse_term`.

### Visualisation

```txt
2 + 3 * 4 \0
^
p.s

parse_expr demande à parse_term de lire le premier morceau.
```

---

## Étape 2 : `parse_term` commence

### Code exécuté

```c
if (parse_factor(p, value))
	return (1);
```

`parse_term` ne lit pas directement un chiffre non plus.

Elle appelle `parse_factor`.

### Visualisation

```txt
2 + 3 * 4 \0
^
p.s

parse_term demande à parse_factor de lire une brique simple.
```

---

## Étape 3 : `parse_factor` lit le chiffre `2`

### Code exécuté

```c
if (isdigit((unsigned char)*p->s))
{
	*value = *p->s - '0';
	p->s++;
	return (0);
}
```

Le caractère actuel est `'2'`.

Donc :

```c
*value = '2' - '0';
```

Ce qui donne :

```txt
*value = 2
```

Ensuite le curseur avance avec :

```c
p->s++;
```

### Visualisation

Avant :

```txt
2 + 3 * 4 \0
^
p.s
```

Après avoir lu `2` :

```txt
2 + 3 * 4 \0
  ^
  p.s
```

Valeur actuelle :

```txt
value = 2
```

`parse_factor` a mangé le chiffre `2`.

---

## Étape 4 : retour dans `parse_term`

### Code exécuté

```c
while (*p->s == '*')
{
	p->s++;
	if (parse_factor(p, &right))
		return (1);
	*value *= right;
}
```

Le curseur est maintenant sur `+`.

Donc :

```c
*p->s == '+'
```

Mais `parse_term` cherche seulement les `*`.

Donc la condition est fausse :

```c
while (*p->s == '*')
```

### Visualisation

```txt
2 + 3 * 4 \0
  ^
  p.s
```

`parse_term` voit :

```txt
+
```

Mais il attend :

```txt
*
```

Donc il s'arrête.

Résultat renvoyé à `parse_expr` :

```txt
value = 2
```

---

## Étape 5 : retour dans `parse_expr`

### Code exécuté

```c
while (*p->s == '+')
{
	p->s++;
	if (parse_term(p, &right))
		return (1);
	*value += right;
}
```

Le curseur est sur `+`.

Donc la condition est vraie :

```c
*p->s == '+'
```

Le programme entre dans la boucle.

Puis il avance après le `+` :

```c
p->s++;
```

### Visualisation

Avant :

```txt
2 + 3 * 4 \0
  ^
  p.s
```

Après avoir sauté le `+` :

```txt
2 + 3 * 4 \0
    ^
    p.s
```

Pour l’instant :

```txt
value = 2
```

Maintenant `parse_expr` doit lire ce qu’il y a à droite du `+`.

---

## Étape 6 : `parse_expr` appelle `parse_term` pour lire `3*4`

### Code exécuté

```c
if (parse_term(p, &right))
	return (1);
```

Ici, on utilise `right`.

Pourquoi ?

Parce que `value` contient déjà la partie gauche :

```txt
value = 2
```

Et maintenant on veut calculer la partie droite :

```txt
3*4
```

### Visualisation

```txt
2 + 3 * 4 \0
    ^
    p.s

partie gauche déjà calculée : value = 2
partie droite à calculer    : right = ?
```

---

## Étape 7 : `parse_term` lit le chiffre `3`

### Code exécuté

Dans `parse_term` :

```c
if (parse_factor(p, value))
	return (1);
```

Comme on a appelé :

```c
parse_term(p, &right)
```

Ici, `value` correspond à `right`.

Puis dans `parse_factor` :

```c
if (isdigit((unsigned char)*p->s))
{
	*value = *p->s - '0';
	p->s++;
	return (0);
}
```

Le caractère actuel est `'3'`.

Donc :

```txt
right = 3
```

Puis le curseur avance.

### Visualisation

Avant :

```txt
2 + 3 * 4 \0
    ^
    p.s
```

Après avoir lu `3` :

```txt
2 + 3 * 4 \0
      ^
      p.s
```

Valeurs actuelles :

```txt
value = 2
right = 3
```

---

## Étape 8 : `parse_term` voit le `*`

### Code exécuté

```c
while (*p->s == '*')
{
	p->s++;
	if (parse_factor(p, &right))
		return (1);
	*value *= right;
}
```

Le curseur est sur `*`.

Donc la boucle démarre.

Le programme saute le `*` :

```c
p->s++;
```

### Visualisation

Avant :

```txt
2 + 3 * 4 \0
      ^
      p.s
```

Après avoir sauté le `*` :

```txt
2 + 3 * 4 \0
        ^
        p.s
```

À ce moment-là :

```txt
partie gauche de la multiplication = 3
prochain chiffre à lire             = 4
```

---

## Étape 9 : `parse_factor` lit le chiffre `4`

### Code exécuté

```c
if (parse_factor(p, &right))
	return (1);
```

Dans `parse_factor` :

```c
if (isdigit((unsigned char)*p->s))
{
	*value = *p->s - '0';
	p->s++;
	return (0);
}
```

Le caractère actuel est `'4'`.

Donc :

```txt
right = 4
```

Puis le curseur avance.

### Visualisation

Avant :

```txt
2 + 3 * 4 \0
        ^
        p.s
```

Après avoir lu `4` :

```txt
2 + 3 * 4 \0
          ^
          p.s
```

Maintenant le curseur est sur la fin de la string :

```txt
\0
```

---

## Étape 10 : `parse_term` calcule `3 * 4`

### Code exécuté

```c
*value *= right;
```

C’est équivalent à :

```c
*value = *value * right;
```

Ici, dans ce `parse_term`, `*value` valait `3`.

Et `right` vaut `4`.

Donc :

```txt
*value = 3 * 4
*value = 12
```

### Visualisation

```txt
2 + 3 * 4 \0
          ^
          p.s

parse_term vient de calculer :

3 * 4 = 12
```

Donc le côté droit du `+` vaut maintenant :

```txt
right = 12
```

---

## Étape 11 : retour dans `parse_expr`

### Code exécuté

```c
*value += right;
```

C’est équivalent à :

```c
*value = *value + right;
```

La partie gauche valait :

```txt
value = 2
```

La partie droite vaut maintenant :

```txt
right = 12
```

Donc :

```txt
value = 2 + 12
value = 14
```

### Visualisation

```txt
2 + 3 * 4 \0
          ^
          p.s

partie gauche : 2
partie droite : 3 * 4 = 12

résultat :

2 + 12 = 14
```

---

## Étape 12 : `main` vérifie qu'on est bien à la fin

### Code exécuté

```c
if (*p.s != '\0')
	return (fail(&p));
```

Le curseur est sur `\0`.

Donc toute l’expression a bien été lue.

### Visualisation

```txt
2 + 3 * 4 \0
          ^
          p.s
```

Comme on est bien à la fin, il n’y a pas d’erreur.

---

## Étape 13 : affichage du résultat

### Code exécuté

```c
printf("%d\n", result);
```

### Visualisation

```txt
result = 14
```

Affichage final :

```txt
14
```

---

## Résumé visuel complet

```txt
Expression : 2 + 3 * 4

1) parse_factor lit 2

2 + 3 * 4 \0
  ^
value = 2

--------------------------------------------------

2) parse_expr voit +

2 + 3 * 4 \0
    ^
value = 2

--------------------------------------------------

3) parse_factor lit 3

2 + 3 * 4 \0
      ^
value = 2
right = 3

--------------------------------------------------

4) parse_term voit *

2 + 3 * 4 \0
        ^
value = 2
right = 3

--------------------------------------------------

5) parse_factor lit 4

2 + 3 * 4 \0
          ^
value = 2
right = 4

--------------------------------------------------

6) parse_term calcule 3 * 4

3 * 4 = 12

Donc :

right = 12

--------------------------------------------------

7) parse_expr calcule 2 + 12

2 + 12 = 14

Donc :

result = 14
```

---

## Résumé des fonctions utilisées

```txt
main
 |
 v
parse_expr
 |
 v
parse_term
 |
 v
parse_factor -> lit 2
```

Puis :

```txt
parse_expr voit '+'
 |
 v
parse_term
 |
 v
parse_factor -> lit 3
 |
 v
parse_term voit '*'
 |
 v
parse_factor -> lit 4
 |
 v
parse_term calcule 3 * 4 = 12
 |
 v
parse_expr calcule 2 + 12 = 14
```

---

## Phrase à retenir

```txt
parse_expr gère le +
parse_term gère le *
parse_factor lit les chiffres
```

Et comme :

```txt
parse_expr appelle parse_term
```

Alors `parse_term` a le temps de calculer `3*4` avant que `parse_expr` fasse l’addition.

C’est pour ça que :

```txt
2+3*4
```

donne :

```txt
14
```
