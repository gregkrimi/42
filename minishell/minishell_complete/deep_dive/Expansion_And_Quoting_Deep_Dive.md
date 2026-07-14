# Expansion & Quoting — Deep Dive

The third stage. After parsing, each word may still contain `$variables`, quotes,
and (bonus) wildcards that must be resolved before the command runs. This note
covers the order of expansions, how single vs double quotes change the rules,
variable and `$?` expansion, quote removal, word splitting, and the bonus wildcard
(`*`) expansion — including the subtle interactions that make this stage tricky.

---

## Part 1: What Expansion Is

A parsed word like `"$USER's files"` is not yet its final value. **Expansion** is
the pass that turns the literal word into what the command actually receives:

```
   word as parsed:   "$USER's files"     (USER = "brain")
   after expansion:  brain's files
```

The expander runs over each word and performs, in a specific order: variable
expansion, then word splitting, then (bonus) wildcard expansion, with quote rules
governing all of it, and finally quote removal.

---

## Part 2: The Order Matters

Bash defines a precise order, and minishell follows the relevant parts:

```mermaid
flowchart LR
    W["parsed word"] --> E1["1. variable/$? expansion<br/>($VAR, $?)"]
    E1 --> E2["2. word splitting<br/>(unquoted $ result, on whitespace)"]
    E2 --> E3["3. wildcard expansion<br/>(bonus: * vs cwd)"]
    E3 --> E4["4. quote removal<br/>(strip surviving ' and ")"]
    E4 --> A["final argv entries"]
```

The order has real consequences. Consider `$X` where `X="a b"`:

```
   echo $X        -> expand $X to "a b" -> SPLIT on the space -> two args: a, b
   echo "$X"      -> expand $X inside quotes -> NO split      -> one arg: a b
```

Splitting happens *after* variable expansion and *only* on the unquoted result —
which is why quoting `"$X"` preserves it as a single argument.

---

## Part 3: The Two Quote Rules

Quotes don't appear in the final output, but while they're present they change
what expands:

| Context | `$` expands? | spaces split? |
|---|---|---|
| `'...'` single quotes | ❌ no (everything literal) | ❌ no |
| `"..."` double quotes | ✅ yes | ❌ no (spaces preserved) |
| no quotes | ✅ yes | ✅ yes (result is word-split) |

Examples:

```
   echo '$USER'      -> $USER         (literal; single quotes suppress $)
   echo "$USER"      -> brain         (expands; no splitting)
   echo $USER        -> brain         (expands; would split if it had spaces)
   echo "a   b"      -> a   b         (spaces preserved inside double quotes)
   echo a   b        -> a b           (unquoted runs of space collapse via splitting)
```

The expander therefore must **remember which characters were quoted** as it walks
the word — the lexer preserved that information (which regions were single- vs
double-quoted), and the expander uses it to decide, per character, whether a `$`
expands and whether a resulting space can split.

---

## Part 4: Variable Expansion

`$NAME` is replaced by the value of environment variable `NAME` (or empty if
unset). The expander scans for `$`, reads the following variable name (letters,
digits, underscore, starting non-digit), looks it up in the shell's environment,
and substitutes:

```
   $USER        -> value of USER, or "" if unset
   $HOME/bin    -> /home/brain/bin   (name ends at the '/')
   ${USER}      -> braces delimit the name explicitly (if supported)
```

### The special `$?`

`$?` expands to the **exit status of the last command** — a number the shell keeps
updated after every command runs:

```
   /bin/false        (exits 1)
   echo $?           -> 1
   /bin/true         (exits 0)
   echo $?           -> 0
```

This is *why* expansion happens at execution time, not at parse time: the value of
`$?` (and of any variable changed by a previous command, like after `export`)
depends on what already ran. Expanding eagerly at parse time would capture stale
values — especially visible in the bonus `cmd1 && echo $?`.

---

## Part 5: Word Splitting

After unquoted variable expansion, the **result** is split into separate words on
whitespace (the shell's IFS — space/tab/newline):

```
   FILES="a.txt b.txt c.txt"
   wc -l $FILES      -> wc -l a.txt b.txt c.txt   (FOUR arguments after wc, -l)
   wc -l "$FILES"    -> wc -l "a.txt b.txt c.txt" (ONE argument: the whole string)
```

Splitting applies only to text that came from an **unquoted** expansion — literal
spaces you typed unquoted are also separators, but spaces *inside quotes* (or
inside a `"$VAR"`) are not. The implementation marks split points during expansion
and then breaks the word into multiple argv entries, taking care that an empty
expansion (`$UNSET`) contributes *no* argument rather than an empty one.

---

## Part 6: Quote Removal

The final step: the `'` and `"` characters that were doing their job during
expansion are **removed** from the result, since they're shell syntax, not data:

```
   echo "hello"      -> hello       (the quotes are gone in the output)
   echo a'b'c        -> abc         (the quotes vanish, the letters join)
```

Quote removal happens last, after the quotes have served their purpose (deciding
what expands and what splits). Removing them earlier would lose the information the
earlier steps depend on — which is the reason the lexer kept the quotes around in
the first place.

---

## Part 7: The Bonus — Wildcard (`*`) Expansion

The bonus adds **globbing**: an unquoted `*` in a word expands to the matching
filenames in the current directory.

```
   echo *.c          -> echo main.c parse.c exec.c   (whatever matches, sorted)
   echo *            -> every non-hidden entry in the cwd
   echo "*.c"        -> *.c          (quoted -> literal, no globbing)
```

Mechanically: open the current directory (`opendir`/`readdir`), match each entry
against the pattern (where `*` matches any run of characters, including empty),
collect the matches, and replace the word with them. Rules the implementation
honors:

- **Quoted `*` is literal** — only an *unquoted* `*` globs (the quote state from
  earlier stages again).
- **Hidden files** (leading `.`) are not matched by a leading `*` (bash behaviour).
- **No match** → the pattern is left as the literal word (bash's default), e.g.
  `echo *.xyz` with no `.xyz` files prints `*.xyz`.

```
   pattern *.c  vs  files: main.c, parse.c, README
   match:  *  matches "main", then ".c" must match ".c" -> main.c YES
           README -> no ".c" suffix -> NO
   result: main.c parse.c
```

---

## Part 8: Putting It Together — a Tricky Word

```
   X="a b"
   echo "$X"$X'$X'*.c

   "$X"   -> a b           (double-quoted: expand, no split)  -> "a b"
   $X     -> a b           (unquoted: expand, WILL split)     -> a | b
   '$X'   -> $X            (single-quoted: literal)
   *.c    -> main.c ...    (unquoted glob)

   joined and split:  ["a ba", "b$Xmain.c", ...]   (boundaries set by the
   unquoted-$X split point; quotes removed at the end)
```

The point isn't the exact output — it's that each fragment of one word obeys its
own quote/expansion rule, and word splitting only acts at the unquoted-expansion
boundary. Tracking quote state per character is what makes this correct.

---

## Part 9: Quick Reference

| Topic | Detail |
|---|---|
| stage purpose | resolve `$vars`, quotes, (bonus) wildcards in each word |
| order | 1. variable/`$?` 2. word splitting (unquoted results) 3. wildcard (bonus) 4. quote removal |
| `'...'` | literal: `$` does **not** expand, no splitting |
| `"..."` | `$` expands; spaces do **not** split |
| unquoted | `$` expands; result **is** split on whitespace |
| (quote state) | tracked per character — set by the lexer, used here |
| `$NAME` | env value or `""` if unset; name = `[A-Za-z_][A-Za-z0-9_]*` |
| `$?` | exit status of the last command (why expansion is at **run** time) |
| word splitting | `"$X"` keeps one arg; `$X` splits `"a b"` into a, b; empty expansion contributes **no** argument |
| quote removal | strip `'` and `"` **last** (after they've guided expansion) |
| unquoted `*` | match cwd entries (`opendir`/`readdir`); `"*"` quoted = literal |
| glob no match | pattern stays literal (bash default) |
| hidden files | leading-`.` not matched by a leading `*` |
