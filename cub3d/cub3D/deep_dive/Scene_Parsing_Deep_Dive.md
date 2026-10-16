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
- **Colors** (`parse_color` → `parse_rgb` → `byte_value`): split `R,G,B` on commas,
  require exactly three components each in `[0,255]`, pack into `0x00RRGGBB`. Reject
  duplicates, out-of-range values, and trailing junk.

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

`finalize_map` then drops trailing blank rows (a file usually ends in a newline) and
computes `width` as the longest row. Rows can have **different lengths** — the grid
is ragged — so every later cell access bounds-checks against *that row's* length,
not a global width.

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
    if (j < 0 || j >= strlen(m->grid[i])) return 1;   // past this ragged row
    if (m->grid[i][j] == ' ') return 1;               // a void space
    return 0;
}
```

If a walkable cell touches a leaky neighbour, the player could "walk into the void"
— the map isn't sealed, and parsing fails. A space is leaky; a wall is not; a closed
door is solid (not leaky) so doors seal the map just like walls.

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
`Error\n` + an explicit message, frees everything via `free_game`, and exits:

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

After a successful parse, `t_game` owns: six heap strings (the texture paths in
`t_config`), and the map grid (an array of heap strings). The packed colors are
plain ints. None of these are touched again until `free_game`. The parser allocates
nothing else that outlives a single line.

---

## Summary

1. Read element lines until the first non-blank non-element line — that's the map.
2. Textures dup their path (reject dups/empties); colors validate `R,G,B ∈ [0,255]`.
3. The map grows row by row, stays ragged, keeps spaces.
4. Validate: legal chars + every walkable cell sealed (closed-map rule).
5. Exactly one spawn → camera; clear the cell.
6. Close the fd and `drain_fd` on every error path; route all failures through
   `error_exit`.

Related: [Camera & Projection](Camera_And_Projection_Deep_Dive.md),
[Memory & FD Management](Memory_And_Fd_Management_Deep_Dive.md).
