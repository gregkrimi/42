# Exemple détaillé — Parser minishell avec `cur`

On prend cet exemple :

```sh
(echo a) && cat
```

Après le lexer, on obtient les tokens :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
 ^
 cur
```

On lance :

```c
tree = parse_expression(&cur);
```

---

## 1. `parse_expression`

```c
t_ast	*parse_expression(t_token **cur)
{
	t_ast		*left;
	t_ast		*right;
	t_toktype	op;

	left = parse_pipeline(cur);
```

Ici, `parse_expression` dit :

```txt
Je veux lire la partie gauche de l’expression.
Pour ça, je demande un pipeline.
```

Donc on entre dans :

```c
parse_pipeline(cur);
```

`cur` est toujours ici :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
 ^
```

---

## 2. `parse_pipeline`

```c
t_ast	*parse_pipeline(t_token **cur)
{
	t_ast	*left;
	t_ast	*right;

	left = parse_atom(cur);
```

`parse_pipeline` dit :

```txt
Un pipeline commence par un atom.
```

Donc il appelle :

```c
parse_atom(cur);
```

`cur` est encore ici :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
 ^
```

---

## 3. `parse_atom`

```c
t_ast	*parse_atom(t_token **cur)
{
	t_ast	*node;

	if ((*cur)->type == T_LPAREN)
	{
```

Là, `parse_atom` regarde le token actuel.

Token actuel :

```txt
(
```

Donc la condition est vraie.

---

```c
		*cur = (*cur)->next;
```

Ici, il consomme `(`.

Avant :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
 ^
```

Après :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
     ^
```

Maintenant `cur` pointe sur `echo`.

---

```c
		node = parse_expression(cur);
```

Ici, `parse_atom` dit :

```txt
Je suis dans une parenthèse.
Je dois lire tout ce qu’il y a dedans.
Donc j’appelle parse_expression.
```

On rentre donc dans une **deuxième** `parse_expression`.

---

## 4. Deuxième `parse_expression`

On est maintenant ici :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
     ^
```

Cette deuxième `parse_expression` refait pareil :

```c
left = parse_pipeline(cur);
```

Puis :

```c
left = parse_atom(cur);
```

Puis `parse_atom` arrive sur `echo`.

Cette fois, ce n’est pas `(`, donc il va vers :

```c
return (parse_command(cur));
```

---

## 5. `parse_command`

```c
t_ast	*parse_command(t_token **cur)
{
	t_ast	*node;

	if ((*cur)->type != T_WORD)
		return (parse_error("expected command"));
```

Ici `cur` pointe sur `echo`, donc c’est bien un `WORD`.

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
     ^
```

Donc pas d’erreur.

---

```c
	node = new_cmd_node();
```

Il crée un node commande vide :

```txt
CMD
argv: []
```

---

```c
	while ((*cur)->type == T_WORD)
	{
		add_arg(node, (*cur)->value);
		*cur = (*cur)->next;
	}
```

Là, il lit les mots.

### Premier tour

`cur` est sur `echo` :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
     ^
```

Il ajoute `"echo"` :

```txt
CMD
argv: ["echo"]
```

Puis il avance :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
          ^
```

### Deuxième tour

`cur` est sur `a`.

Il ajoute `"a"` :

```txt
CMD
argv: ["echo", "a"]
```

Puis il avance :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
              ^
```

Maintenant `cur` pointe sur `)`.

Le `while ((*cur)->type == T_WORD)` s’arrête.

Donc `parse_command` retourne :

```txt
CMD echo a
```

Important : `parse_command` **ne consomme pas** `)`.

---

## 6. Retour dans la deuxième `parse_expression`

Elle a reçu :

```txt
left = CMD echo a
```

Et `cur` est ici :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
              ^
```

Elle regarde sa boucle :

```c
while ((*cur)->type == T_AND || (*cur)->type == T_OR)
```

Mais `cur` est sur `)`.

Donc elle ne rentre pas dans la boucle.

Elle retourne :

```c
return (left);
```

Donc elle retourne :

```txt
CMD echo a
```

---

## 7. Retour dans le premier `parse_atom`

On revient ici :

```c
		node = parse_expression(cur);
		if (!node)
			return (NULL);
		if ((*cur)->type != T_RPAREN)
			return (parse_error("missing ')'"));
```

`node` vaut :

```txt
CMD echo a
```

Et `cur` est sur `)` :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
              ^
```

Donc tout va bien.

---

```c
		*cur = (*cur)->next;
```

Il consomme `)`.

Avant :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
              ^
```

Après :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
                   ^
```

---

```c
		return (new_subshell_node(node));
```

Il retourne :

```txt
SUBSHELL
└── CMD echo a
```

---

## 8. Retour dans le premier `parse_pipeline`

Il avait fait :

```c
left = parse_atom(cur);
```

Maintenant il a :

```txt
left = SUBSHELL(echo a)
```

Et `cur` est ici :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
                   ^
```

Il regarde :

```c
while ((*cur)->type == T_PIPE)
```

Mais `cur` est sur `&&`, pas sur `|`.

Donc il retourne :

```txt
SUBSHELL
└── CMD echo a
```

---

## 9. Retour dans la première `parse_expression`

Elle avait fait :

```c
left = parse_pipeline(cur);
```

Maintenant :

```txt
left = SUBSHELL(echo a)
```

Et `cur` est sur `&&` :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
                   ^
```

Elle rentre dans la boucle :

```c
while ((*cur)->type == T_AND || (*cur)->type == T_OR)
```

Car `cur` est sur `&&`.

---

```c
op = (*cur)->type;
```

Elle garde l’opérateur :

```txt
op = T_AND
```

---

```c
*cur = (*cur)->next;
```

Elle consomme `&&`.

Avant :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
                   ^
```

Après :

```txt
[(] [echo] [a] [)] [&&] [cat] [END]
                        ^
```

---

```c
right = parse_pipeline(cur);
```

Elle lit la partie droite.

`cur` est sur `cat`.

Donc `parse_pipeline` appelle `parse_atom`, puis `parse_command`.

`parse_command` lit :

```txt
cat
```

Et retourne :

```txt
CMD cat
```

`cur` arrive sur `END`.

---

## 10. Création du node final

```c
if (op == T_AND)
	left = new_binary_node(N_AND, left, right);
```

Donc on crée :

```txt
AND
├── SUBSHELL
│   └── CMD echo a
└── CMD cat
```

Puis `parse_expression` retourne cet arbre.

---

## Résumé ultra court

```txt
parse_expression
  demande un pipeline

parse_pipeline
  demande un atom

parse_atom
  voit (
  appelle parse_expression pour lire echo a
  consomme )

parse_expression
  voit &&
  lit cat
  crée AND
```

Résultat final :

```txt
AND
├── SUBSHELL
│   └── CMD echo a
└── CMD cat
```

---

## À retenir

```txt
cur = où je suis dans les tokens
AST = ce que je construis
```

`cur` avance vers la droite, et en même temps l’AST se construit.
