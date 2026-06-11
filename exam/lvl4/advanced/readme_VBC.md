# VBC - Parser une expression mathematique

## 1. Objectif

Le programme lit une expression donnee en argument et affiche son resultat.

```sh
./vbc "2+3*4"
```

Resultat:

```txt
14
```

Le programme gere seulement:

| Element | Exemple |
| --- | --- |
| Chiffres de `0` a `9` | `7` |
| Addition | `2+3` |
| Multiplication | `3*4` |
| Parentheses | `(2+3)*4` |

Important:

- pas d'espaces a gerer;
- un nombre est un seul chiffre;
- `*` est prioritaire sur `+`;
- les parentheses changent la priorite.

---

## 2. Idee principale

Le parser lit la string avec un curseur:

```c
p.s
```

On peut imaginer `p.s` comme un doigt pose sur le caractere actuel.

Expression:

```txt
2+3*4\0
^
p.s
```

Quand le code fait:

```c
p->s++;
```

Le curseur avance:

```txt
2+3*4\0
 ^
 p.s
```

Resume:

| Expression | Signification |
| --- | --- |
| `p.s` | adresse du caractere actuel |
| `*p.s` | caractere actuel |
| `p.s++` | avancer au caractere suivant |

---

## 3. Les 3 fonctions importantes

Le parser est coupe en trois niveaux:

| Fonction | Role |
| --- | --- |
| `parse_expr` | gere les additions `+` |
| `parse_term` | gere les multiplications `*` |
| `parse_factor` | gere les chiffres et les parentheses |

Ordre d'appel:

```txt
parse_expr
    |
    v
parse_term
    |
    v
parse_factor
```

Phrase a retenir:

```txt
factor = une brique simple
term   = des factors multiplies
expr   = des terms additionnes
```

---

## 4. La grammaire

Le code suit cette grammaire:

```txt
expr   = term { '+' term }
term   = factor { '*' factor }
factor = digit | '(' expr ')'
```

Traduction:

| Grammaire | En francais |
| --- | --- |
| `expr` | une addition de morceaux |
| `term` | une multiplication de morceaux |
| `factor` | un chiffre ou une expression entre parentheses |

Pourquoi c'est important?

`parse_expr` appelle `parse_term`, donc une addition laisse d'abord les multiplications se calculer.

---

## 5. Pourquoi `*` est prioritaire sur `+`

Expression:

```txt
2+3*4
```

Le resultat correct est:

```txt
2 + (3 * 4)
2 + 12
14
```

Le parser fait exactement ca:

```txt
parse_expr lit 2
parse_expr voit '+'
parse_expr demande a parse_term de lire la droite
parse_term lit 3*4
parse_term renvoie 12
parse_expr calcule 2+12
```

Donc:

```txt
2+3*4 = 14
```

---

## 6. `parse_factor`

`parse_factor` lit une brique simple:

- soit un chiffre;
- soit une expression entre parentheses.

```c
static int	parse_factor(t_parser *p, int *value)
{
	if (p->error)
		return (1);
	if (isdigit((unsigned char)*p->s))
	{
		*value = *p->s - '0';
		p->s++;
		return (0);
	}
	if (*p->s == '(')
	{
		p->s++;
		if (parse_expr(p, value))
			return (1);
		if (*p->s != ')')
			return (fail(p));
		p->s++;
		return (0);
	}
	return (fail(p));
}
```

### Cas 1: lire un chiffre

Expression:

```txt
2+3
^
p.s
```

Le code voit que `*p->s` est un chiffre, puis fait:

```c
*value = *p->s - '0';
```

Pourquoi `- '0'`?

```txt
'2' - '0' = 2
'7' - '0' = 7
'9' - '0' = 9
```

Ensuite:

```c
p->s++;
```

Le curseur avance:

```txt
2+3
 ^
 p.s
```

### Cas 2: lire des parentheses

Expression:

```txt
(2+3)*4
^
p.s
```

Si `parse_factor` voit `(`:

1. il saute le `(`;
2. il appelle `parse_expr` pour calculer l'interieur;
3. il verifie qu'il y a bien un `)`;
4. il saute le `)`.

Mentalement:

```txt
(2+3)*4
  |
  v
5*4
  |
  v
20
```

---

## 7. Pourquoi `int *value`

Chaque fonction doit renvoyer deux informations:

| Information | Comment elle est renvoyee |
| --- | --- |
| Est-ce qu'il y a une erreur? | avec le `return` |
| Valeur calculee | avec `int *value` |

Convention du code:

```txt
return 0 = OK
return 1 = erreur
```

Donc le resultat du calcul passe par le pointeur:

```c
*value = 2;
```

Ca veut dire:

```txt
Mets 2 dans la variable donnee par l'appelant.
```

---

## 8. `parse_term`

`parse_term` gere les multiplications.

```c
static int	parse_term(t_parser *p, int *value)
{
	int	right;

	if (parse_factor(p, value))
		return (1);
	while (*p->s == '*')
	{
		p->s++;
		if (parse_factor(p, &right))
			return (1);
		*value *= right;
	}
	return (0);
}
```

Exemple:

```txt
3*4
```

Deroule:

```txt
parse_factor lit 3
value = 3

parse_term voit '*'
parse_factor lit 4
right = 4

value = value * right
value = 3 * 4
value = 12
```

Resultat:

```txt
3*4 = 12
```

---

## 9. `parse_expr`

`parse_expr` gere les additions.

```c
static int	parse_expr(t_parser *p, int *value)
{
	int	right;

	if (parse_term(p, value))
		return (1);
	while (*p->s == '+')
	{
		p->s++;
		if (parse_term(p, &right))
			return (1);
		*value += right;
	}
	return (0);
}
```

Elle ressemble a `parse_term`, mais:

| `parse_term` | `parse_expr` |
| --- | --- |
| cherche `*` | cherche `+` |
| appelle `parse_factor` | appelle `parse_term` |
| multiplie | additionne |

La difference importante:

```txt
parse_expr appelle parse_term
```

Donc chaque cote d'une addition peut contenir une multiplication.

---

## 10. Deroule complet: `2+3*4`

Expression:

```txt
2+3*4\0
^
p.s
```

### Etape 1

`parse_expr` appelle `parse_term`.

`parse_term` appelle `parse_factor`.

`parse_factor` lit `2`.

```txt
value = 2
```

Le curseur avance:

```txt
2+3*4\0
 ^
 p.s
```

### Etape 2

`parse_term` cherche `*`.

Il voit `+`, donc il s'arrete.

Il renvoie:

```txt
term = 2
```

### Etape 3

`parse_expr` voit `+`.

Il avance apres le `+`:

```txt
2+3*4\0
  ^
  p.s
```

Puis il appelle `parse_term` pour lire la droite.

### Etape 4

`parse_term` lit:

```txt
3*4
```

Il calcule:

```txt
3 * 4 = 12
```

Donc:

```txt
right = 12
```

### Etape 5

`parse_expr` additionne:

```txt
value = 2
right = 12

value = value + right
value = 14
```

Resultat final:

```txt
14
```

---

## 11. Schema rapide

Pour:

```txt
2+3*4
```

Le parser voit:

```txt
parse_expr
|
|-- parse_term
|   |
|   `-- parse_factor -> 2
|
|-- '+'
|
`-- parse_term
    |
    |-- parse_factor -> 3
    |
    |-- '*'
    |
    `-- parse_factor -> 4

parse_expr calcule: 2 + (3 * 4) = 14
```

---

## 12. Parentheses

Expression:

```txt
(2+3)*4
```

Le `(` force le parser a calculer une expression complete a l'interieur.

```txt
(2+3)*4
  |
  v
5*4
  |
  v
20
```

Dans le code:

```c
if (*p->s == '(')
{
	p->s++;
	if (parse_expr(p, value))
		return (1);
	if (*p->s != ')')
		return (fail(p));
	p->s++;
	return (0);
}
```

Le point cle:

```txt
Une parenthese contient une expr complete.
```

Donc ca peut contenir:

```txt
1+2
3*4
1+2*3
(1+2)*3
```

---

## 13. Gestion des erreurs

Fonction d'affichage:

```c
static int	print_unexpected(char c)
{
	if (c == '\0')
		return (printf("Unexpected end of input\n"));
	return (printf("Unexpected token '%c'\n", c));
}
```

Deux cas:

| Situation | Message |
| --- | --- |
| Fin de string inattendue | `Unexpected end of input` |
| Caractere invalide | `Unexpected token 'x'` |

### Exemple: `2+`

Deroule:

```txt
parse_expr lit 2
parse_expr voit '+'
parse_expr avance apres '+'
parse_expr demande un nouveau term
parse_term demande un factor
parse_factor tombe sur '\0'
```

Erreur:

```txt
Unexpected end of input
```

### Exemple: `2+a`

Deroule:

```txt
parse_expr lit 2
parse_expr voit '+'
parse_expr avance apres '+'
parse_factor voit 'a'
```

`a` n'est ni un chiffre ni une parenthese ouvrante.

Erreur:

```txt
Unexpected token 'a'
```

### Exemple: `1+2)`

Le parser calcule d'abord:

```txt
1+2 = 3
```

Mais il reste encore:

```txt
)
```

Dans `main`, cette ligne verifie que toute la string a ete consommee:

```c
if (*p.s != '\0')
	return (fail(&p));
```

Erreur:

```txt
Unexpected token ')'
```

---

## 14. Mini fiche a retenir

```txt
parse_factor:
    lit un chiffre
    ou lit '(' expr ')'

parse_term:
    lit factor
    tant qu'il voit '*', lit un autre factor

parse_expr:
    lit term
    tant qu'il voit '+', lit un autre term
```

Priorite:

```txt
parse_expr -> parse_term -> parse_factor
```

Donc:

```txt
2+3*4
= 2 + (3 * 4)
= 14
```

Parentheses:

```txt
(2+3)*4
= 5 * 4
= 20
```

La phrase mentale:

```txt
factor = brique simple
term   = multiplication de briques
expr   = addition de termes
```
