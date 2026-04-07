# Fiche Exam Rank 3

---

## filter

**Ce que ca fait :**
Lire stdin, remplacer chaque occurrence du motif par des `*`, ecrire sur stdout.

**Le piege :**
Si tu traites chaque `read()` separement, le motif peut etre coupe entre deux lectures et tu le rates.

**La solution : lire TOUT d'abord, traiter ensuite.**

---

**Les 3 etapes :**

### 1. Lire tout stdin dans un stash
```c
while ((r = read(0, tmp, sizeof(tmp))) > 0)
{
    ns = realloc(stash, slen + r);
    stash = ns;
    memmove(stash + slen, tmp, r);
    slen += r;
}
```
- `tmp` : buffer temporaire
- `realloc` : agrandit stash a chaque lecture
- `memmove` : colle les nouveaux octets a la fin du stash
- `slen` : taille reelle du stash, mise a jour a chaque tour

### 2. Chercher et remplacer avec memmem
```c
p = stash;
while (slen >= nlen && (m = memmem(p, slen, needle, nlen)))
{
    write(1, p, m - p);   // ecrit ce qui est avant l occurrence
    // ecrit nlen etoiles
    slen -= (m - p) + nlen;
    p = m + nlen;          // avance apres l occurrence
}
```
- `memmem` : trouve le motif dans un bloc memoire (pas une string, marche avec n'importe quels octets)
- `m - p` : longueur du prefixe avant l occurrence
- `p` et `slen` avancent ensemble apres chaque remplacement

### 3. Vider le reste
```c
write(1, p, slen);
```
Ce qui reste apres la derniere occurrence (ou tout si aucune occurrence).

---

**Gestion d erreurs :**
- `realloc` echoue → `free(stash)` + `perror("Error")` + `return 1`
- `read` retourne -1 → `free(stash)` + `perror("Error")` + `return 1`
- mauvais args → `return 1` (pas de perror, pas d erreur systeme)

---

**A retenir :**
- `sizeof(tmp)` et pas `1024` → s adapte si on change la taille du tableau
- `realloc` sur `ns` et pas sur `stash` directement → si realloc echoue, stash est toujours accessible pour le `free`
- les buffer sizes aleatoires du correcteur ne changent rien : on accumule tout avant de traiter

---

## permutations

**Ce que ca fait :**
Afficher toutes les permutations d'une chaine dans l'ordre alphabetique.

**Le piege :**
Faire des swaps recursifs sur une chaine triee ne garantit PAS l'ordre alphabetique.

**La solution : trier une fois, puis choisir lettre par lettre avec un tableau `used`.**
Comme on parcourt `sorted` de gauche a droite, on choisit toujours la plus petite lettre disponible → ordre alphabetique automatique.

---

**Les etapes :**

### 1. Trier les lettres
```c
// selection sort : comparer sorted[i] avec sorted[j], swapper si j < i
while (i < len)
{
    j = i + 1;
    while (j < len)
    {
        if (sorted[j] < sorted[i])
        { tmp = sorted[j]; sorted[j] = sorted[i]; sorted[i] = tmp; }
        j++;
    }
    i++;
}
```

### 2. Backtracking avec used
```c
void permute(char *sorted, char *perm, char *used, size_t len, size_t depth)
{
    if (depth == len) 
    {   
        puts(perm);
        return ; 
    }
    i = 0;
    while (i < len)
    {
        if (!used[i])
        {
            used[i] = 1;
            perm[depth] = sorted[i];
            permute(sorted, perm, used, len, depth + 1);
            used[i] = 0;   // annulation (backtrack)
        }
        i++;
    }
}
```

**A retenir :**
- `calloc` pour `used` → initialise a 0 tout seul, pas besoin de fill
- `used[i] = 1` avant la recursion, `used[i] = 0` apres → c est le backtracking
- `puts(perm)` ecrit la string + `\n` en un seul appel
- 3 malloc : `sorted`, `perm`, `used`

---

## n_queens

**Ce que ca fait :**
Placer n reines sur un echiquier n×n sans qu'aucune ne s'attaque, afficher toutes les solutions.

**Format de sortie :** `tab[col]` = ligne de la reine dans la colonne `col`
```
1 3 0 2   →  col0=ligne1, col1=ligne3, col2=ligne0, col3=ligne2
```

**La solution : backtracking colonne par colonne.**
On place une reine par colonne. Si la position est sure, on recurse sur la colonne suivante.

---

### ft_is_safe : le coeur du probleme

```c
int ft_is_safe(int *tab, int col, int row)
{
    int i = 0;
    while (i < col)
    {
        if (tab[i] == row)                            // meme ligne
            return (1);
        if (abs(i - col) == abs(tab[i] - row))        // meme diagonale
            return (1);
        i++;
    }
    return (0);
}
```

- `tab[i] == row` → une reine est deja sur cette ligne
- `|col1 - col2| == |row1 - row2|` → les deux reines sont sur la meme diagonale

### Recursion

```c
void solve(int *tab, int col, int n)
{
    int row = 0;
    if (col == n) { print_tab(tab, n); return ; }
    while (row < n)
    {
        if (ft_is_safe(tab, col, row) == 0)  // 0 = position sure
        {
            tab[col] = row;
            solve(tab, col + 1, n);
            // pas besoin d annuler : tab[col] sera ecrase au tour suivant
        }
        row++;
    }
}
```

### Affichage

```c
void print_tab(int *tab, int n)
{
    int i = 0;
    while (i < n - 1)
    { fprintf(stdout, "%d ", tab[i]); i++; }
    fprintf(stdout, "%d\n", tab[i]);
}
```

**A retenir :**
- 1 seul malloc : `tab` de taille `n`
- `n = atoi(argv[1])` — si `n <= 0` : `return 0` (pas d erreur, juste rien a afficher)
- pas besoin d annuler `tab[col]` apres la recursion car on l ecrase au prochain `row`
- difference avec permutations : ici `used` n est pas necessaire, `ft_is_safe` suffit

---

## broken get_next_line

**Ce que ca fait :**
On te donne un GNL cassé avec plusieurs bugs a trouver et corriger.

**Les fonctions a inspecter dans l ordre :**
`ft_strchr` → `ft_memcpy` → `ft_strlen` → `ft_memmove` → `get_next_line`

---

### BUG 1 — ft_strchr : boucle sans garde-fou

```c
// BROKEN : si c pas dans la string → depasse la fin → crash
while(s[i] != c)
    i++;

// FIX : s'arreter au '\0' + cast car c est un int
while(s[i] && s[i] != (char)c)
    i++;
```

---

### BUG 2 — ft_memcpy : off-by-one, dernier octet jamais copie

```c
// BROKEN : pour n=3 copie [1] et [0], manque [2]. Pour n=1 : rien copie
while(--n > 0)
    dest[n - 1] = src[n - 1];

// FIX : compter de 0 vers n + cast car void* ne peut pas etre indexe
while(i < n)
{
    ((char *)dest)[i] = ((char *)src)[i];
    i++;
}
```

---

### BUG 3 — ft_strlen : pas de protection NULL

```c
// BROKEN : crash si s == NULL (arrive quand ret vaut NULL au debut de GNL)
while (*s) { s++; res++; }

// FIX
if (!s)
    return 0;
```

---

### BUG 4 — ft_memmove : recursion infinie

```c
// BROKEN : rappelle lui-meme avec les memes arguments → stack overflow
if (dest > src)
    return ft_memmove(dest, src, n);

// FIX : cast en char* car void* ne peut pas etre indexe
if (dest > src)
{
    size_t i = n;
    while (i > 0)
    {
        i--;
        ((char *)dest)[i] = ((char *)src)[i];
    }
}
```

---

### BUG 5 — ft_memmove : size_t >= 0 toujours vrai

```c
// BROKEN : size_t est unsigned, i >= 0 est toujours true → boucle infinie
size_t i = ft_strlen(src) - 1;
while (i >= 0) ...

// FIX : utiliser i > 0 et decrementer avant l acces (voir bug 4)
```

---

### BUG 6 — get_next_line : tmp jamais mis a jour dans le while

```c
// BROKEN : tmp reste NULL meme apres avoir lu un '\n' → boucle infinie
while(!tmp)
{
    read(fd, b, BUFFER_SIZE);
    b[read_ret] = 0;
    // manque : tmp = ft_strchr(b, '\n');
}

// FIX : ajouter en fin de boucle
tmp = ft_strchr(b, '\n');
```

---

### BUG 7 — get_next_line : EOF non gere

```c
// BROKEN : si read retourne 0, tmp reste NULL → boucle infinie
if (read_ret == -1)
    return NULL;
// rien pour read_ret == 0

// FIX
if (read_ret == 0)
{
    if (ret && *ret)   // derniere ligne sans '\n'
        return ret;
    free(ret);
    return NULL;
}
```

---

### BUG 8 — get_next_line : buffer b jamais decale apres un '\n'

```c
// BROKEN : b garde son contenu apres le '\n' → meme ligne renvoyee au prochain appel

// FIX : apres avoir copie la ligne dans ret, decaler le reste de b
ft_memmove(b, tmp + 1, ft_strlen(tmp + 1) + 1);
```

---

**Recapitulatif des 8 bugs :**

| # | Fonction | Bug |
|---|----------|-----|
| 1 | ft_strchr | boucle sans `s[i]` → depasse fin de string |
| 2 | ft_memcpy | off-by-one, dernier octet manque |
| 3 | ft_strlen | pas de garde NULL |
| 4 | ft_memmove | recursion infinie quand dest > src |
| 5 | ft_memmove | `size_t >= 0` toujours vrai → boucle infinie |
| 6 | get_next_line | `tmp` jamais remis a jour dans le while |
| 7 | get_next_line | EOF (read == 0) non gere |
| 8 | get_next_line | buffer `b` non decale apres le `\n` |
