# Scene Parsing — Deep Dive

How a `.cub` text file becomes the validated `t_config` + `t_map` + `t_player` the
renderer needs. This note covers the two-phase read (elements, then map), the
strict validation (well-formed elements, closed map, exactly one player), and the
ownership/teardown rules. Code: `parse.c`, `parse_elements.c`, `parse_color.c`,
`parse_map.c`, `parse_validate.c`, `parse_player.c`, `parse_utils.c`.

---

## Part 1: The Shape of a Scene File

```
NO ./textures/north.xpm     ┐
SO ./textures/south.xpm     │  element lines: 4 textures + 2 colors,
WE ./textures/west.xpm      │  in ANY order, blank lines allowed between them
EA ./textures/east.xpm      │
F 220,100,0                 │
C 30,30,80                  ┘
                            ← blank line(s) ok
1111111111                  ┐
1000000001                  │  the MAP: always last, runs to EOF
1000N00001                  │
1111111111                  ┘
```

Two phases, because the map "is whatever comes after the elements". The parser
reads element lines until it meets the first line that *isn't* blank and *isn't* an
element — that line is the first row of the map.

```mermaid
flowchart TD
    F[".cub file"] --> P1["Phase 1: handle_elements<br/>read 4 textures + 2 colors<br/>(any order, blanks ok)"]
    P1 -->|first non-blank non-element line| P2["Phase 2: read_map<br/>append rows to EOF (ragged, keep spaces)"]
    P2 --> V["validate_map<br/>legal chars + closed-map (flood seal)"]
    V --> PL["find_player<br/>exactly one N/S/E/W → camera"]
    PL --> OK([t_config + t_map + t_player])
    P1 -. error .-> E["drain_fd + close + error_exit<br/>Error\\n + message"]
    P2 -. error .-> E
    V -. error .-> E
    PL -. error .-> E
```

### Before either phase: the `.cub` check, and a trap in it

The subject requires the argument to be "a scene description file with the `.cub`
extension", so `main` screens the filename before opening anything. The obvious
version has a bug that is easy to ship and hard to notice:

```c
len = ft_strlen(path);
if (len < 5)                                   /* reject a bare ".cub" */
    return (0);
return (ft_strncmp(path + len - 4, ".cub", 4) == 0);
```

The intent — "at least one character before the extension" — is right, but the
length is measured on the **whole path** while the rule is about the **name**. A
directory prefix pads the count, so the check contradicts itself:

| argument | length | verdict |
|---|---|---|
| `.cub` | 4 | rejected ✔ |
| `./.cub` | 6 | **accepted** ✘ |
| `maps/.cub` | 9 | **accepted** ✘ |

Those are the same file written three ways, and the program disagrees with itself
about whether it is a scene. Walk to the last `/` first, then measure:

```c
name = path;
while (*path)
{
    if (*path == '/')
        name = path + 1;
    path++;
}
len = ft_strlen(name);
```

The general lesson outlives cub3D: **a rule about a filename must be evaluated on
the filename.** Any check that reads a path as one flat string — extension,
length, prefix — will be skewed by whatever directory the user happened to type.

---

## Part 2: Phase 1 — Elements

`handle_elements` reads line by line with `get_next_line`:

```c
while ((line = get_next_line(fd))) {
    if (line_is_blank(line))        free(line);            // skip separators
    else if (!is_element_line(line)) { *map_first = line; return 0; } // map starts
    else if (parse_element(...))     { free(line); return -1; }       // bad element
    else                            free(line);
}
```

`is_element_line` matches an identifier (`NO`/`SO`/`WE`/`EA`/`F`/`C`, plus `DO`/`OD`
in bonus) **followed by whitespace** — so a map row like `N0111` is *not* mistaken
for the `NO` element.

- **Textures** (`parse_texture`): map the 2-char id to a `TEX_*` slot, dup the path,
  reject duplicates and empty paths.
- **Colors** (`parse_color` → `parse_rgb` → `byte_value`): count the commas, split
  `R,G,B`, require exactly three components each in `[0,255]`, pack into
  `0x00RRGGBB`. Reject duplicates, out-of-range values, and trailing junk.

### Why `parse_rgb` counts the commas before splitting

`ft_split` treats a **run** of separators as a single one — that is how it is
specified, and it is the right behaviour for splitting words on spaces. For a
fixed-arity format it is a trap:

```
   ft_split("1,,2,3", ',')   ->   { "1", "2", "3" }      three components!
   ft_split("1,2,,3", ',')   ->   { "1", "2", "3" }      three components!
```

A "count the parts == 3" test passes both, so `F 1,,2,3` was silently accepted as if
it read `F 1,2,3`. The subject is explicit that *any* misconfiguration must produce
`Error\n`, and an empty component is one.

The fix is one line, and it has to come **before** the split, because after the split
the evidence is gone:

```c
if (comma_count(s) != 2)      /* "R,G,B" has exactly two commas */
    return (-1);
parts = ft_split(s, ',');
```

That single check also subsumes several other malformed forms — `,1,2,3`, `1,2,3,`
and `1,2,3,4` all carry three commas — while still accepting the whitespace the
subject allows around components (`F 1 , 2 , 3`).

**The transferable lesson:** a splitter that collapses separators cannot be used to
validate arity. Either count the separators first, or use a splitter that returns
empty fields.

The first map line is handed back through `*map_first` (not re-read), and
`read_map` continues from the same fd.

---

## Part 3: Phase 2 — The Map (a Growing, Ragged Grid)

`read_map` appends each line (newline stripped, **spaces kept** — they're valid map
content) to a growing array of rows:

```c
static int add_row(t_map *map, char *row) {
    char **new = malloc(sizeof(char *) * (map->height + 2)); // +1 new, +1 NULL
    /* copy old pointers, append row, NULL-terminate */
    free(map->grid); map->grid = new; map->height++;
}
```

`finalize_map` then drops trailing blank rows (a file usually ends in a newline),
records each row's length in `row_len[i]`, and computes `width` as the longest row.
Rows can have **different lengths** — the grid is ragged — so every later cell
access bounds-checks against *that row's* length, not a global width.

Those lengths are measured **once**, here, and never again with `ft_strlen`. The
ray march checks a bound on every step, 1280 rays a frame; with an `ft_strlen` in
that check a frame cost *row length × ray length* per column, and a 300×300 map
rendered at 4 fps (the bonus, which checks twice per step, at 2). With `row_len`
it is 10 ms a frame, the same as a 9×7 map — and validating a 1000×1000 map takes
0.1 s instead of 10.

```
   width = 10 (longest)
   "1111111111"     ← row 0, len 10
   "100001"         ← row 1, len 6   (ragged! anything past col 6 is "void")
   "1000000001"     ← row 2, len 10
```

---

## Part 4: Validation — Legal Characters & a Closed Map

`validate_map` checks every cell. Two rules:

1. **Legal characters only:** `0`, `1`, space, a spawn letter (and `D` in bonus).
2. **The map is closed:** every *walkable* cell (`0` or a spawn) must be fully
   sealed — none of its four neighbours may be "leaky".

```c
static int leaky(t_map *m, int i, int j) {
    if (i < 0 || i >= m->height) return 1;            // off the grid
    if (j < 0 || j >= m->row_len[i]) return 1;        // past this ragged row
    if (m->grid[i][j] == ' ') return 1;               // a void space
    return 0;
}
```

If a walkable cell touches a leaky neighbour, the player could "walk into the void"
— the map isn't sealed, and parsing fails. A space is leaky; a wall is not. In the
bonus a door (`D`) is not leaky either, so a door can close a gap between two rooms
— but a door is **checked like a floor cell** too: it opens, and an open door is
floor, so a door on the outer wall (or next to a space) would become a hole into
the void. Such a door is refused (details in the Doors deep dive, Part 3).

```
   111111         1111
   100001   OK    10 01   ← the gap (space) next to a '0' is leaky → REJECTED
   111111         1111
```

---

## Part 5: The Player

`find_player` scans for spawn letters, counting them — there must be **exactly
one**. On the single match, `place_player` records the cell centre as the camera
position, sets `dir`/`plane` from the letter, and clears the cell to `0` so the
raycaster treats it as floor. Zero or two-plus spawns → error. (Details in the
Camera & Projection deep dive.)

---

## Part 6: The Error Path & FD Hygiene

`parse_scene` is the driver; every failure routes through `error_exit`, which prints
`Error\n` + an explicit message, frees everything via `free_game`, and exits.

Before anything is parsed, `open_scene` scans the whole file once for a **NUL
byte** and refuses it (`scene file contains a NUL byte`). `get_next_line` returns C
strings, so everything after a NUL on a line is invisible to the parser: a NUL
could hide a whole unclosed stretch of map, and that scene used to be accepted.
The scan reads with a fixed 4 KiB buffer and closes its fd before the real open,
so it costs one extra pass and no allocation. The same pass records the file's
size, which `parse_scene` compares with the bytes `get_next_line` delivered, so a
scene that comes back short is refused. And since 2026-10-12 a `read()` that
*fails* during the scan is its own error (`cannot read scene file`): treating it
as end of file let a matching failure in `get_next_line` make both counts agree
on a truncated scene. A typical error return:

```c
if (handle_elements(game, fd, &first))
    return (drain_fd(fd), close(fd), error_exit(game, "invalid or duplicate element"));
```

Two subtleties make this leak-free:

- **The scene fd is closed on every path** — success and each error.
- **`drain_fd` prevents a `get_next_line` leak.** GNL keeps unread bytes in a
  `static` buffer; it only frees that buffer when it reads to **EOF** and returns
  NULL. If a parse error stops reading early (e.g. a duplicate element with more
  file after it), that buffer would survive as an unfreed allocation. `drain_fd`
  reads and frees the rest of the file to EOF before closing, so nothing leaks:

  ```c
  void drain_fd(int fd) {
      char *line;
      while ((line = get_next_line(fd))) free(line);
  }
  ```

The success path drains naturally (`read_map` reads to EOF), so `drain_fd` only does
work on the early-abort paths. This was caught by a valgrind `--leak-check=full`
audit — see the Memory & FD deep dive.

---

## Part 7: Ownership

After a successful parse, `t_game` owns: four heap strings — the texture paths in
`t_config` (six in the bonus, with `DO` and `OD`) — the map grid (an array of heap
strings) and `row_len` (one int per row, so bounds checks never call `strlen`). The packed colors are
plain ints. None of these are touched again until `free_game`. The parser allocates
nothing else that outlives a single line.

---

## Summary

0. Screen the `.cub` extension on the **basename**, not the whole path.
1. Read element lines until the first non-blank non-element line — that's the map.
2. Textures dup their path (reject dups/empties); colors validate `R,G,B ∈ [0,255]`.
3. The map grows row by row, stays ragged, keeps spaces.
4. Validate: legal chars + every walkable cell sealed (closed-map rule).
5. Exactly one spawn → camera; clear the cell.
6. Refuse a NUL byte or a read error up front, and a scene that reads back short; close the fd and `drain_fd` on every error path; route all failures through
   `error_exit`.

Related: [Camera & Projection](Camera_And_Projection_Deep_Dive.md),
[Memory & FD Management](Memory_And_Fd_Management_Deep_Dive.md).
