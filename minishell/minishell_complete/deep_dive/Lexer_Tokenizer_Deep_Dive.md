# The Lexer (Tokenizer) — Deep Dive

The first stage of minishell. The lexer turns the raw command line — a flat string
of characters — into a list of **tokens**: the meaningful units a shell grammar is
built from (words, pipes, redirections). This note covers what tokenizing is, the
token types, how quotes and operators are scanned, why the lexer does *not* expand
or split yet, and the state it must carry.

---

## Part 1: Why Tokenize First

The raw input is just bytes:

```
   echo "hello world" | grep o > out.txt
```

Trying to interpret that character by character while *also* executing it would be
a tangle. Instead the shell works in stages, and the first is **lexing**: scan
left to right and group characters into tokens, so later stages reason about
*units* (a word, a pipe) rather than raw text.

```
   echo "hello world" | grep o > out.txt
        |                |      |    |
   WORD("echo") WORD("hello world") PIPE WORD("grep") WORD("o") REDIR_OUT WORD("out.txt")
```

A **token** is `{ type, value }`. The lexer produces a linked list of them.

---

## Part 2: The Token Types

minishell's grammar needs only a handful of token kinds:

| Token type | Source text | Meaning |
|---|---|---|
| `TOK_WORD` | `echo`, `out.txt` | a command name, argument, or filename |
| `TOK_PIPE` | `\|` | connect one command's stdout to the next |
| `TOK_REDIR_IN` | `<` | redirect a file into stdin |
| `TOK_REDIR_OUT` | `>` | redirect stdout into a file (truncate) |
| `TOK_REDIR_APPEND` | `>>` | redirect stdout into a file (append) |
| `TOK_HEREDOC` | `<<` | read stdin until a delimiter |

(The bonus adds parentheses and `&&`/`||`.) Everything that isn't an operator is a
**word** — the lexer's main job is telling operators and words apart and slicing
the words correctly around quotes and spaces.

---

## Part 3: Scanning — the Main Loop

The lexer walks the string with an index, and at each position decides what it's
looking at:

```
   while not end of input:
       skip leading spaces/tabs
       if current char is an operator char (| < >):  read an OPERATOR token
       else:                                          read a WORD token
       append the token to the list
```

Whitespace separates tokens but is not itself a token (outside quotes). The two
sub-scanners — operator and word — are where the subtlety lives.

---

## Part 4: Scanning Operators

Operators are 1 or 2 characters, and the 2-char ones must be recognized greedily:

```
   <    REDIR_IN          <<   HEREDOC   (must check for the second '<' first!)
   >    REDIR_OUT         >>   APPEND    (must check for the second '>' first!)
   |    PIPE
```

The rule: when you see `<`, peek at the next char — if it's another `<`, it's a
`HEREDOC` (consume both); otherwise it's `REDIR_IN` (consume one). Same for `>`.
Getting the order wrong (checking single before double) would lex `>>` as two
separate `>` tokens — a classic tokenizer bug.

---

## Part 5: Scanning Words — Quotes Are the Hard Part

A word runs until the next *unquoted* whitespace or operator. The catch: **quotes
suspend those delimiters**. Inside quotes, spaces and operator characters are
ordinary text, part of the same word.

```
   echo "hello | world"
        ^^^^^^^^^^^^^^^^^
        ONE word: hello | world   (the | and spaces are inside the quotes)
```

So the word scanner tracks a small **quote state** as it advances:

```mermaid
stateDiagram-v2
    [*] --> NONE
    NONE --> IN_SINGLE: '
    IN_SINGLE --> NONE: '
    NONE --> IN_DOUBLE: "
    IN_DOUBLE --> NONE: "
    NONE --> [*]: space/operator = delimiter (word ends)
    note right of IN_SINGLE
        " is literal here;
        spaces/operators literal
    end note
    note right of IN_DOUBLE
        ' is literal here;
        spaces/operators literal
    end note
```

In short: `'` and `"` toggle their state (each is literal inside the other), and a
space or operator only ends the word when `state == NONE`.

Key behaviours the lexer must get right:

- **A word can mix quoted and unquoted runs** with no separating space:
  `ab"cd"ef'gh'` is a single word whose value is `abcdefgh`. The scanner doesn't
  stop at the quote boundaries; it stops only at an unquoted delimiter.
- **Single vs double quotes differ later, not now.** Single quotes suppress `$`
  expansion; double quotes allow it. The lexer's job is only to find the word's
  extent; *what* happens to `$` inside is the expander's problem.
- **The quote characters themselves are usually kept** through lexing (or marked)
  so the expander knows which regions were single- vs double-quoted, then stripped
  during expansion. (minishell keeps quote information so expansion can apply the
  right rules, then removes the quotes.)

```
   echo 'a b'"c d"
        |---------|  one WORD; scanner saw: ' opens single (b stays literal),
                     ' closes, " opens double, " closes, then unquoted space ends it
```

---

## Part 6: What the Lexer Deliberately Does NOT Do

A common confusion is to make the lexer do too much. It must **not**:

- **Expand variables.** `$USER` is left as the literal characters `$USER` in the
  word; expansion happens in a later stage (the expander), after parsing, so it
  can respect quoting and use the current environment/`$?`.
- **Remove or split on `$`-expanded spaces (word splitting).** If `$X` is
  `"a b"`, whether that becomes one or two words is decided during expansion, not
  lexing.
- **Check grammar.** `| | |` is lexically three valid PIPE tokens; whether that's
  a *syntactically* valid command is the parser's call.

Keeping each stage's job narrow is what keeps the shell tractable. The lexer
answers exactly one question: "what are the tokens?"

---

## Part 7: Errors the Lexer Can Detect

The one lexical error is an **unclosed quote**: the input ends while still inside a
`'` or `"`. The scanner reaches end-of-string with `state != NONE` and reports a
syntax-style error (bash prints a continuation prompt; minishell typically rejects
the line). Everything else — bad operator placement, missing command — is left to
the parser, which has the grammar to judge it.

---

## Part 8: Quick Reference

| Topic | Detail |
|---|---|
| stage purpose | raw string → linked list of `{ type, value }` tokens |
| token types | WORD, PIPE, REDIR_IN (`<`), REDIR_OUT (`>`), APPEND (`>>`), HEREDOC (`<<`) [bonus: parens, `&&`, `\|\|`] |
| main loop | skip spaces; operator-char → operator token; else word token |
| operators | peek for the 2-char forms **first**: `<<` before `<`, `>>` before `>` |
| words | run until an **unquoted** space or operator |
| quote state | NONE / IN_SINGLE / IN_DOUBLE |
| `'` | toggles single quote (literal inside double) |
| `"` | toggles double quote (literal inside single) |
| space/operator | a delimiter only when `state == NONE` |
| adjacent runs | `ab"cd"'ef'` is **one** word (no space between runs) |
| lexer does **not** | expand `$vars`, word-split, or check grammar (later stages) |
| only lexical error | unclosed quote (end of input while still inside `'` or `"`) |
