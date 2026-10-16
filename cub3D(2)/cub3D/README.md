*This project has been created as part of the 42 curriculum by nlouis-a.*

# cub3D

A first-person, textured raycaster in the spirit of *Wolfenstein 3D* — the game
widely considered the first FPS. It reads a `.cub` scene file describing wall
textures, floor/ceiling colors and a 2D grid map, then renders a real-time 3D
view of that maze using **raycasting**: for every vertical column of the screen
it casts one ray into the map, finds the first wall it hits, and draws a textured
vertical strip whose height is inversely proportional to the wall's distance.

Built in C with the **miniLibX** graphics library and the maths of the standard
library only.

---

## Table of Contents

1. [Description](#description)
2. [Instructions](#instructions)
   - [Requirements](#requirements)
   - [Build](#build)
   - [Run & Controls](#run--controls)
3. [The `.cub` Scene Format](#the-cub-scene-format)
4. [High-Level Architecture](#high-level-architecture)
5. [The Render Pipeline](#the-render-pipeline)
   - [Stage 1 — Parsing](#stage-1--parsing)
   - [Stage 2 — Initialisation](#stage-2--initialisation)
   - [Stage 3 — The Event Loop](#stage-3--the-event-loop)
   - [Stage 4 — Raycasting a Frame](#stage-4--raycasting-a-frame)
6. [How Raycasting Works (in brief)](#how-raycasting-works-in-brief)
7. [Bonus Architecture](#bonus-architecture)
   - [Doors](#doors)
   - [Minimap](#minimap)
   - [Mouse-look](#mouse-look)
8. [Key Data Structures](#key-data-structures)
9. [File Roadmap](#file-roadmap)
10. [Memory & FD Management](#memory--fd-management)
11. [Testing & Verification](#testing--verification)
12. [Deep Dives](#deep-dives)
13. [Resources](#resources)

---

## Description

cub3D is a *Circle 4 bis* project of the 42 cursus dedicated to exploring
**raycasting** — a rendering trick that fakes a 3D view from a 2D map cheaply
enough to have run on 1992 hardware. There is no real 3D geometry: the world is a
grid of cells (wall or empty), and the illusion of depth comes entirely from how
tall each wall strip is drawn.

The mandatory program:

- Parses a `.cub` scene file: four wall textures (North/South/West/East), a floor
  color, a ceiling color, and a grid map with a single player spawn.
- Validates the scene strictly: every element present and well-formed, the map
  closed (surrounded by walls), exactly one player, only legal characters.
- Renders a textured first-person view with a DDA raycaster, different textures
  per wall facing, and solid floor/ceiling colors.
- Moves with **W/A/S/D**, turns with **←/→**, quits cleanly on **ESC** or the
  window close button. Window management stays smooth (resize/minimise/refocus).
- Reports any misconfiguration as `Error\n` followed by an explicit message, and
  exits cleanly with no leaks.

The **bonus** program (`cub3D_bonus`, built separately) adds:

- **Wall collisions** (also present in mandatory): you slide along walls instead
  of sticking or passing through them.
- A **minimap** overlay showing the cells around you, the player, and doors.
- **Doors** that open and close (a new `D` map cell + `DO`/`OD` texture elements),
  including see-through open doorways via transparent-wall raycasting.
- **Mouse-look**: turning the view by moving the mouse, with a hidden,
  centre-pinned cursor.

---

## Instructions

### Requirements

- A Linux system with X11 development headers (`libxext-dev`, `libx11-dev`) and
  the maths library — miniLibX (Linux/X11 build) ships in `minilibx/`.
- `cc` (gcc or clang) and `make`.
- **Not** `libbsd-dev`: only MiniLibX's library is built, not its test program,
  which is the part that links `-lbsd`.

### Build

```sh
make            # builds the mandatory binary  ./cub3D
make bonus      # builds the bonus binary      ./cub3D_bonus
make clean      # remove object files (build/)
make fclean     # also remove the binaries, libft.a and MiniLibX's build output
make re         # fclean + build mandatory
make norm       # run norminette over srcs/, srcs_bonus/, includes/
```

The Makefile compiles `libft/` (copied helper library) and `minilibx/` via their
own Makefiles, then links the project. Only MiniLibX's library is built
(`Makefile.mk`), not its `configure` step and test program, so a fresh clone
builds on the first `make` with no extra package. libft is re-checked on every
`make` (`make -q`), so an edited libft source relinks cub3D, and a second `make`
with nothing changed prints nothing and relinks nothing. Objects mirror the source tree under
`build/`, and header dependencies are tracked with `-MMD -MP`, so a touched
header recompiles only the files that use it.

### Run & Controls

```sh
./cub3D       maps/test.cub
./cub3D_bonus maps/rooms.cub
```

| Input | Action |
|-------|--------|
| `W` (or `Z`) / `S` | move forward / backward |
| `A` (or `Q`) / `D` | strafe left / right |
| `←` / `→` | turn left / right |
| mouse (bonus) | turn (look) left / right |
| `M` (bonus) | release / recapture the mouse (release it to reach the window's close button) |
| `SPACE` / `E` (bonus) | open / close the door directly ahead |
| `ESC` | quit cleanly |
| window close button | quit cleanly |

`Z` and `Q` are aliases of `W` and `A`, so both WASD and ZQSD work: the eval
sheet accepts either, and on an AZERTY keyboard ZQSD are the keys under the same
fingers (added 2026-10-12). In the bonus, mouse-look is **on at start** — press
`M` before reaching for the window's close button.

One key press moves **0.07 cells** in `cub3D` and **0.105 cells** in
`cub3D_bonus` (`MOVE_SPEED` in each header); both turn 0.045 rad per press.
The two values have been different since the first commit — a tuning choice
per binary, not a parity bug, and the tester's door arithmetic is written
against the bonus value.

Sample scenes in `maps/`:

| Scene | Format | What it exercises |
|---|---|---|
| `test.cub` | mandatory | a plain rectangular room — the smoke test |
| `spaces.cub` | mandatory | **ragged rows of differing lengths, leading spaces, and an enclosed void** — the subject's "spaces are a valid part of the map" rule |
| `reordered.cub` | mandatory | **elements in scrambled order, several blank lines between them, extra spaces after an identifier** — the subject's "any order / one or more empty lines / one or more spaces" rules |
| `bonus.cub` | bonus | two rooms joined by a door |
| `maze.cub` | bonus | a maze walled with `hedge.xpm` (Wolfenstein's dark mossy stone) |
| `pillars.cub` | bonus | pillared stone hall |
| `rooms.cub` | bonus | four rooms joined by doors |

`spaces.cub` and `reordered.cub` exist because the parser's harder rules deserve a
scene that actually uses them: a rectangular map with tidily ordered elements
never tests the ragged-row bounds checks or the element reordering, so a
regression there would go unnoticed until the evaluation.

**The two sets are not interchangeable, by design.** The bonus scene format adds
two required elements, `DO` and `OD` (the closed and open door textures), which
the subject explicitly permits ("You are also allowed to modify the expected
scene file format to fit your needs"). So a bonus scene fed to `./cub3D` is
rejected for an unknown identifier, and `test.cub` fed to `./cub3D_bonus` is
rejected for the missing door textures. Both refusals are correct — the mandatory
and bonus parts are evaluated separately — but it does mean the **three mandatory
scenes (`test.cub`, `spaces.cub`, `reordered.cub`) go with `./cub3D`**, and the
four bonus ones with `./cub3D_bonus`.

Invalid scenes live in `maps/bad/` (mandatory format) and `maps/bad_bonus/`
(the same five defects, plus `DO`/`OD`). The second set exists because the bonus
parser checks its elements *before* it reads the map: run the mandatory bad maps
against `./cub3D_bonus` and all five stop at "missing element" for the absent door
texture, so none of them ever reach the map validator they were written to test.

---

## The `.cub` Scene Format

A scene file has two parts: **element lines** (in any order, optionally separated
by blank lines) followed by **the map** (always last).

```
NO ./textures/north.xpm     # north-facing wall texture
SO ./textures/south.xpm     # south-facing
WE ./textures/west.xpm      # west-facing
EA ./textures/east.xpm      # east-facing
F 220,100,0                 # floor color   R,G,B in [0,255]
C 30,30,80                  # ceiling color R,G,B in [0,255]

1111111111
1000000001
1000N00001                 # N/S/E/W = player spawn + facing
1000000001
1111111111
```

- Map cells: `1` wall, `0` empty, space = void (not part of the room), and one of
  `N`/`S`/`E`/`W` for the player's start cell and orientation.
- The map must be **closed**: every walkable cell is surrounded by walls (no cell
  open to the void). Rows may have different lengths (ragged) — spaces are valid.
- **Bonus** extends the format: a `D` cell is a door, and two extra elements give
  its textures — `DO` (closed door) and `OD` (open door frame, with a
  transparent passage).

Any malformed element, missing element, illegal character, unclosed map, an
empty line inside the map, a count of players ≠ 1, or a scene file that could
not be read in full makes the program print `Error\n<reason>` and exit 1.

### The shipped textures — Wolfenstein 3D

Since 2026-10-05 every texture is taken from **Wolfenstein 3D (id Software,
1992)**, the game the subject names, extracted from the v1.4 shareware episode's
`VSWAP.WL1` with the game's own palette and kept at the original 64×64. This
repository is private; the textures belong to id Software and are used here for
a school project only.

| file | Wolf3D wall # | material |
|---|---:|---|
| `north.xpm` | 0 | light grey stone |
| `south.xpm` | 14 | blue stone |
| `west.xpm` | 22 | wood panelling |
| `east.xpm` | 32 | red brick |
| `brick.xpm` | 53 | dark grey bricks |
| `hedge.xpm` | 47 | dark mossy stone |
| `metal.xpm` | 40 | riveted steel |
| `stone.xpm` | 36 | purple cave rock |
| `door.xpm` | 98 | the cyan sliding door |
| `door_open.xpm` | 98, edited | the same door's riveted frame, interior magenta `#FF00FF` (see-through) |

Two rules shaped the choice:

- **Every file is a visibly different image.** The sheet's "Walls" block asks
  the grader to change a texture path and see the rendered texture change; two
  identical files (the first draft had `east` and `brick` both red brick) would
  fail that test for that pair. Chosen by search: any two textures differ in at
  least 64 % of their pixels.
- **Only neutral materials.** Several shareware walls carry Nazi imagery (flags,
  portraits, eagles); none is used.

**Floor and ceiling stay flat colours** — the subject requires `F`/`C` colours,
and the bonus list does not include floor textures. Wolfenstein 3D never
textured them either: its renderer fills the floor with palette index `0x19` and
the Episode 1 ceiling with `0x1D`. Every shipped map uses those exact values,
decoded from the game palette — `F 113,113,113` (mid grey) and `C 56,56,56`
(dark grey). The `maps/bad*/` scenes keep their own colours, which are part of
what each of them tests.

### Changing the textures

Measured against the real MiniLibX loader (2026-10-05), loading generated
textures and comparing every decoded pixel with its source:

- **Format: XPM only** (`mlx_xpm_file_to_image`). Convert PNGs first; keep the
  colour lines as `c #RRGGBB` (upper- or lowercase hex both work; named colours
  like `red` work too).
- **Size and colour count are barely a constraint.** Pixel-exact up to 12 000
  colours (3 characters per pixel), non-square images included; a 1024×1024
  texture loads in 21 ms. 64×64 to 256×256 is the sensible range for a
  1280×720 window. The pre-check in `init/xpm_check.c` accepts up to
  `XPM_MAX_SIDE` (4096) pixels per side, `XPM_MAX_COLORS` (65 536) colours and
  `XPM_MAX_CPP` (4) characters per pixel; anything larger is an `Error`.
- **Every file is checked before MiniLibX sees it** (since 2026-10-12).
  `mlx_xpm_file_to_image` crashes instead of returning NULL on some malformed
  files — a header with fewer than four numbers, or a pixel key byte above 127
  (a negative index into its colour table). `init/xpm_read.c` and
  `init/xpm_check.c` re-read the file the way MiniLibX will and refuse anything
  it could not parse safely. Colour keys and pixel rows must be printable ASCII,
  which every converter writes anyway.
- **The open door's see-through pixels must be magenta `#FF00FF`.** The overlay
  skips exactly `0xFF00FF` (`DOOR_ALPHA`). An XPM `None` pixel — which is what
  most converters write for a transparent PNG pixel — loads as `0xFF000000`
  instead, and would draw black. Replace `None` with `#FF00FF` in `OD`'s texture.
- **Keep the file names, or update every reference.** The shipped maps and the
  tester's scene header (`tester/lib/common.sh`, `C3_HDR`) point at
  `textures/north.xpm`, `south.xpm`, `west.xpm`, `east.xpm`, `door.xpm`,
  `door_open.xpm`, and the bonus maps also at `brick`, `hedge`, `metal`, `stone`.
  The tester's stub reads only an XPM's width and height, so any valid
  replacement under the same name keeps the suite green.
- **Remember the face convention:** `NO` is the texture of a north-*facing* wall
  face, so a player looking north sees `SO`.

---

## High-Level Architecture

```mermaid
flowchart TD
    ARGV([argv]) --> MAIN[main]
    MAIN -->|.cub file| PARSE["parse → t_game<br/>texture paths, colors, map grid, player"]
    PARSE -->|any parse error| ERR["Error\\n + exit (everything freed)"]
    PARSE --> INIT["init → mlx + window + frame buffer"]
    INIT --> TEX["load_textures: .xpm → images"]
    TEX --> LOOP["mlx event loop"]
    LOOP -->|key/mouse/close hooks| UPD[update player / doors / quit]
    LOOP -->|loop hook| RF["render_frame → cast WIN_W rays → blit"]
    UPD --> LOOP
    RF --> LOOP
```

`t_game` is the single state struct threaded through every function. It is zeroed
at startup so every pointer is NULL, which makes the single teardown path
(`free_game`) safe to call after a failure at *any* stage.

---

## The Render Pipeline

The four stages, as a process model (parse fully before any window exists, then the
event loop drives per-frame rendering):

```mermaid
flowchart LR
    P["1. Parse<br/>.cub → grid + textures + player<br/>validate (closed map, 1 spawn)"] --> I["2. Init<br/>mlx, window, frame buffer,<br/>load .xpm textures"]
    I --> E["3. Event loop<br/>hooks: move/turn/door/quit<br/>loop hook → render"]
    E --> R["4. Raycast a frame<br/>background + cast WIN_W rays<br/>→ textured strips → blit once"]
    R --> E
```

### Stage 1 — Parsing

`parse_scene` first refuses a file containing a NUL byte (`open_scene`: a NUL would
hide the rest of its line from `get_next_line`), then opens the file and reads the
element lines first (`handle_elements`),
stopping at the first non-blank, non-element line — that line is the start of the
map. It then reads the rest as the grid (`read_map`), and finally validates:

- `all_elements_set` — all textures + both colors present.
- `validate_map` — only legal characters, and every walkable cell sealed by walls
  (the closed-map rule, checked per cell against its four neighbours).
- `find_player` — exactly one spawn char; its cell becomes the camera position and
  the cell is cleared to floor.

See [Scene Parsing — Deep Dive](deep_dive/Scene_Parsing_Deep_Dive.md).

### Stage 2 — Initialisation

`init_game` connects to mlx, opens the window, and creates the off-screen **frame
buffer** (one mlx image we draw all pixels into). `load_textures` loads each
`.xpm` wall texture into its own image and grabs its raw pixel memory — after
`xpm_is_valid` has checked the file, because MiniLibX crashes on some malformed
XPMs instead of returning NULL (see [Changing the textures](#changing-the-textures)). Drawing
into an off-screen image and blitting it once per frame is **double buffering** —
it avoids the flicker of drawing directly to the window.

### Stage 3 — The Event Loop

`main` installs hooks and enters `mlx_loop` (which never returns except via a
clean-exit hook):

- **key press** → move/turn/toggle-door/quit, updating `t_player`.
- **mouse motion** (bonus) → turn the view.
- **window close** → `free_game` + `exit(0)`.
- **loop hook** → `render_frame` every tick, so the view continuously reflects the
  current player state.

### Stage 4 — Raycasting a Frame

`render_frame` paints the ceiling/floor background, then casts one ray per screen
column (`cast_column` × `WIN_W`), each drawing its textured wall strip, and blits
the finished frame to the window in a single call.

---

## How Raycasting Works (in brief)

For each screen column `x`:

1. **Ray direction.** The column maps to a camera-plane offset `cameraX ∈ [-1,1]`;
   the ray direction is `dir + plane * cameraX`. The `plane` vector is
   perpendicular to `dir`, and its length (0.66) sets the field of view (~66°).

2. **DDA grid march.** Starting in the player's cell, step to the next vertical or
   horizontal grid line — whichever is nearer — one cell at a time, until the cell
   is a wall. This is the **Digital Differential Analyzer**: it visits exactly the
   cells the ray crosses, so it is fast and never overshoots.

3. **Perpendicular distance.** Use the distance to the wall *along the camera
   direction*, not the true ray length, to avoid a fisheye bulge.

4. **Strip height.** `lineHeight = WIN_H / perpDist`. Near walls are tall, far
   walls short — this single division is the whole 3D illusion.

5. **Texture the strip.** Pick the texture from which wall face was hit, find the
   exact hit point to choose a texture *column*, and step down that column mapping
   each screen pixel to a texture pixel.

```
   plan view (DDA)                     screen column x
   ┌───┬───┬───┬───┐                   ┌───────────────┐  ceiling
   │   │   │ # │   │   wall hit here   │               │
   ├───┼───┼───┼───┤                   │   ███████     │  ← textured strip,
   │   │ ╱─┼───┘            ───────────▶│   ███████     │    height = WIN_H/dist
   │  ╱│   │                           │   ███████     │
   ├─╱─┼───┼───┼───┤                   │               │  floor
   │P  │   │   │   │                   └───────────────┘
   └───┴───┴───┴───┘
```

Full derivations in
[Raycasting & DDA — Deep Dive](deep_dive/Raycasting_DDA_Deep_Dive.md),
[Camera & Projection — Deep Dive](deep_dive/Camera_And_Projection_Deep_Dive.md), and
[Wall Texturing — Deep Dive](deep_dive/Wall_Texturing_Deep_Dive.md).

---

## Bonus Architecture

The bonus is a parallel source tree (`srcs_bonus/`, every file suffixed `_bonus.c`)
with its own header `cub3d_bonus.h`, built by `make bonus` into `cub3D_bonus`. The
mandatory `srcs/` and `cub3D` binary are never touched — the two are evaluated
separately, as the subject requires.

### Doors

A door is a `D` map cell. It blocks rays and movement while **closed**, but the map
is only validated with every door closed and any of them can be opened — so a door
must be **enclosed exactly like floor**: a door on the outer wall, or next to a space,
is refused (see [the 2026-09-28 audit](#audit-2026-09-28--a-door-on-the-outer-wall)).
A closed door next to floor still counts as sealing it. Pressing `SPACE`/`E` toggles the
cell ahead between `D` (closed) and `d` (open). An open door is walkable floor, and
is rendered **see-through**: the ray passes through it to the wall behind (so you
see the next room), and an open-door frame texture is overlaid at the door's
distance, skipping a magenta sentinel color so the opening shows through. Every
open door a ray crosses is overlaid (up to `DOOR_LAYERS`, 16), farthest first, so
a farther open door stays visible through a nearer one (fixed 2026-10-12: only
the first used to be drawn). See
[Doors — Deep Dive](deep_dive/Doors_Deep_Dive.md).

### Minimap

After the 3D view is drawn, a top-left overlay shows a square of cells centred on
the player (walls, doors, floor), with the player as a marker plus a short heading
line. See [Minimap — Deep Dive](deep_dive/Minimap_Deep_Dive.md).

### Mouse-look

The cursor is hidden and warped back to the window centre on every motion event;
the view turns by the *travelled* delta since the last event. Because it never
reaches a window edge, turning never stalls — and for the same reason the pointer
cannot be dragged to the window frame, so `M` releases the mouse (cursor shown, no
turning, no warp) and recaptures it. See
[Mouse-look — Deep Dive](deep_dive/Mouse_Look_Deep_Dive.md).

---

## Key Data Structures

```c
t_img     // an mlx image + its raw pixel buffer (frame buffer and each texture)
t_player  // camera: position (posx/y), facing dir (dirx/y), camera plane (planex/y)
t_map     // grid (array of ragged rows), row_len (each row's length), width, height
t_config  // parsed texture paths, floor/ceiling colors, "seen" flags
t_ray     // per-column scratch: ray dir, DDA bookkeeping, hit side/distance,
          //   strip extents (+ in bonus: the open door crossed, for the overlay)
t_game    // the whole program state, threaded through every function
```

Field-by-field notes live in `includes/cub3d.h` and `includes/cub3d_bonus.h`.

---

## File Roadmap

```
includes/
  cub3d.h              mandatory: constants, structs, every prototype
  cub3d_bonus.h        bonus: adds door/minimap/mouse constants, t_ray door fields

srcs/  (mandatory)
  main.c               arg check, parse → init → hooks → loop
  parse/
    parse.c            parse_scene driver (elements → map → validate → player)
    parse_elements.c   NO/SO/WE/EA texture lines
    parse_color.c      F/C colors → packed 0x00RRGGBB
    parse_map.c        read the grid, grow it row by row, finalize width
    parse_validate.c   legal chars + closed-map check
    parse_player.c     find the single spawn, set camera dir, clear the cell
    parse_utils.c      blank-line / element-line tests, drain_fd
  init/
    init.c             mlx connect, window, frame buffer
    textures.c         load the .xpm wall textures (after xpm_is_valid)
    xpm_read.c         read an .xpm the way MiniLibX does: comments, strings
    xpm_check.c        xpm_is_valid: refuse what would crash MiniLibX
  render/
    render.c           background fill + per-column loop + blit; put_pixel
    raycast.c          DDA: init_ray, run_dda, cast_column; is_wall
    draw.c             pick face, texture column/row, draw the strip; tex_pixel
  events/
    events.c           key hook, move/rotate, clean destroy
  cleanup/
    cleanup.c          free_game (map, config, images, window, display)
    error.c            error_exit ("Error\n" + msg + free + exit), free_split

srcs_bonus/  (mirrors srcs/, each file *_bonus.c, plus:)
  render/minimap_bonus.c   the minimap overlay
  render/door_bonus.c      record_door (every open door crossed) + overlay; set_strip
  events/mouse_bonus.c     mouse-look motion hook
  events/doors_bonus.c     toggle_door

textures/   wall/door .xpm files (64×64, from Wolfenstein 3D)
maps/       sample scenes (+ maps/bad/ and maps/bad_bonus/ invalid scenes)

tester/     368 checks; every geometric claim is compared against a SECOND
            raycaster, column by column  (tester/README.md)
visualizer/ the arithmetic a .cub file does not show: the map with its leaks
            marked, the ray fan, the columns, the view, one DDA march
            (visualizer/README.md)
```

---

## Memory & FD Management

- **One owner, one teardown.** Everything the program allocates is owned by
  `t_game`. `free_game` releases it all in order — map grid, config strings, mlx
  images, window, display, mlx handle — and every step is NULL-guarded, so it is
  safe whether called after a clean exit or a mid-init failure. `t_game` is zeroed
  at startup precisely so this always holds.
- **Single error path.** `error_exit` prints `Error\n` + a message, calls
  `free_game`, and `exit`s. Every parse failure routes through it.
- **File descriptors.** The scene file is the only fd the program opens; it is
  closed on every path. Because `get_next_line` keeps unread bytes in a static
  buffer, an *aborted* parse (stopping before EOF) would leave that buffer
  allocated — so `drain_fd` reads the rest of the file to EOF before closing on
  the error paths, freeing it.

The result is **0 bytes lost** (definitely *or* indirectly) and **no leaked fds**
on every path. The only valgrind noise is internal to miniLibX/X11 (the XShm image
the library sends to the X server), which appears for any program that loads `.xpm`
images and is outside project code. Details in
[Memory & FD Management — Deep Dive](deep_dive/Memory_And_Fd_Management_Deep_Dive.md).

---

## Testing & Verification

### The suite

```sh
./tester/run.sh --all        # 368 checks, ~6 min
./tester/run.sh -s 30        # one section
./visualizer/run.sh maps/test.cub
```

**368 checks, 0 failures** (third audit of 2026-10-06). The mandatory part
is 280 checks across build / scene file / map / render / events / memory /
evaluation sheet;
the bonus part is 88 across doors, minimap, mouse-look and collisions, plus a
bonus inventory.

The suite links the project's sources **unchanged** against `tools/mlx_stub.c`,
a headless MiniLibX, so there is no X server anywhere in it. Three results are
worth naming:

- **All 1280 columns draw the compass face an independent second raycaster
  predicts, and every wall strip starts and ends where it says** (worst
  disagreement: 0 rows). The oracle — `tester/lib/expect.py` — is written from
  the DDA algorithm, not from this project's C, so agreement means both are
  right rather than that one was copied from the other.
- **The render loop and the event handler allocate nothing.** 1 frame and 200
  frames both allocate 96 times; 1 key press and 50 key presses both allocate
  96 times. That is the evaluation sheet's *"the memory used must not increase
  each time an action is made"*, which a leak check cannot see.
- **120 px of mouse travel renders exactly the same frame as one right-arrow
  press** — `MOUSE_SENS` and `ROT_SPEED` agree, checked by deriving the pixel
  count from their ratio.

One defect was found and fixed by it: see
[the audit note](#audit-2026-09-15--blank-lines-inside-the-map) below. One it
missed — a bonus segfault behind a fixture that lied — is described in
[the 2026-09-28 note](#audit-2026-09-28--a-door-on-the-outer-wall), with the
checks that now cover it.

### By hand

```sh
# Build clean, no warnings
make re && make bonus

# Norm
make norm                       # 98 files OK, 0 errors

# Error handling (must print Error + reason, exit non-zero)
for m in maps/bad/*.cub;       do ./cub3D       "$m"; done
for m in maps/bad_bonus/*.cub; do ./cub3D_bonus "$m"; done   # bonus format

# Leaks + file descriptors (0 lost, only the 3 std fds at exit)
valgrind --leak-check=full --track-fds=yes ./cub3D maps/test.cub

# Sanitizers (compile the sources with -fsanitize=address,undefined)
#   exercise parse → init → render → free; clean on all maps
```

Use **both** bad-map directories: the bonus parser validates its elements before
it reads the map, so the mandatory-format bad maps all stop at the missing `DO`
texture and never reach the map validator (see [Run & Controls](#run--controls)).

The render is verified **numerically** rather than by eye, by reading the window's
pixels back out of X11 and counting distinct colours / hashing the frame:

- **Textures really do vary per side.** Each bundled texture has a distinct
  palette (since the 2026-10-05 Wolfenstein textures: north grey stone, south
  blue stone, west wood, east red brick), so a colour histogram names which face
  is on screen. From the spawn in `test.cub` the
  view is south's palette (a player facing north sees the far wall's *south*
  face); rotating left brings in east, rotating right brings in west.
- **Floor and ceiling are two different colours**, matching `F`/`C` exactly.
- **Movement, rotation, doors and collision** are checked by frame hashes: `W`
  into a wall converges and stops (collision holds), and pressing the door key
  twice returns a **byte-identical** frame (open then closed).

### Edge cases worth re-testing (found by the 2026-09-13 audit)

Three defects came out of that pass, all of which look fine under ordinary use.
They are the cases to re-run after touching the parser or the renderer:

```sh
# 1. Malformed colours — an EMPTY component must be rejected.
#    ft_split collapses a run of commas, so "1,,2,3" used to parse as "1,2,3".
for v in '1,,2,3' '1,2,,3' '1,2,3,' ',1,2,3' '1,2'; do
    sed "s|^F .*|F $v|" maps/test.cub > /tmp/probe.cub
    ./cub3D /tmp/probe.cub            # every one must print Error
done

# 2. A map wider than WIN_H cells — lineheight must never reach 0.
#    A wall >720 cells away made WIN_H/perpDist truncate to 0, and the texture
#    step 64/0 = inf then produced a NaN that was cast to int (undefined).
#    Build the sources with -fsanitize=undefined and render a 1000-wide corridor.

# 3. BONUS ONLY: a door that is not enclosed -- on any of the four outer edges,
#    past the end of a shorter row, or next to a space. All of these are now
#    REFUSED (2026-09-28). This item used to say such a map "passes validation"
#    and was safe because is_wall blocks a space -- true for movement, but a door
#    on the EDGE, once open, let a ray leave the grid, and the bonus pick_texture
#    read grid[-1]: a segfault. See the 2026-09-28 audit note below.
for m in '111D111\n100N001\n1111111' '1111111\n100N001\n111D111' \
         '1111\nD0N1\n1111' '1111\n1N0D\n1111'; do
    { grep -E '^(NO|SO|WE|EA|DO|OD|F|C) ' maps/bonus.cub; printf "\n$m\n"; } \
        > /tmp/probe.cub
    ./cub3D_bonus /tmp/probe.cub      # every one: "map is not closed ..."
done
```

Driving the window needs `w.send_event()`, **not** `set_input_focus` + XTEST: with
no window manager running, `RevertToParent` focus resolves to `None` and synthetic
keystrokes are silently dropped, which makes working key handlers look broken.

Current results: norminette clean (38 files); `-Wall -Wextra -Werror`, no relink;
valgrind **0 definitely/indirectly/possibly lost** on ESC and ✕ for both binaries
and on every error path; UBSan (`undefined,float-cast-overflow`) clean across
parse, render, movement, rotation and doors.

> The `still reachable` figure is not zero for `./cub3D_bonus` (~31 KB). It is
> libXcursor state allocated by `mlx_mouse_hide`, which MiniLibX never releases —
> no project allocation is involved, and the mandatory build, which never hides
> the cursor, reaches zero.

---

## Audit 2026-09-28 — a door on the outer wall

Pre-submission audit. The mandatory part held up to everything thrown at it
(67 scene/argument cases under ASan + UBSan and valgrind, 16 malformed-texture
files, random key mashes, the whole tester). The bonus did not.

**The defect.** The bonus validator treated a door as solid, so it never checked
a door cell's own neighbours — and this scene was accepted:

```
111D111
100N001
1111111
```

Facing north and pressing `E` opens that door. An open door is floor to the
rays, so the next ray walks straight through it off the top of the grid, stops at
row `-1`, and the bonus `pick_texture` — the one grid read in the renderer with no
bounds check, there to spot a door texture — reads `grid[-1]`. That is a
**segfault on the real `cub3D_bonus`**, reproduced under real MiniLibX with a real
X key event (exit 139), and confirmed by ASan as a heap-buffer-overflow at
`draw_bonus.c`. Every side of the map reaches it by a different read (`grid[-1]`,
`grid[height]` which is NULL, one byte before a row, past a row's end), and the
sheet scores any segfault during the defence as a 0 for the whole project.

**Why earlier passes missed it.** The premise was written down twice — in the
validator ("a door is treated as solid, so it needs no neighbour check") and in
this README's own edge-case list ("a door adjacent to a space passes validation…
a space blocks"). Both are true *while the door is closed*, and the second is true
of movement, because `is_wall` checks its bounds. Neither covered the one state
the validator never sees — open — nor the one read that trusts the grid. The
tester had a check named `door_border` whose door was not on the border.

**The fix** is the rule the floor already obeys: `check_cell` now requires a door
cell's four neighbours to be in-range, non-space cells, exactly like a `0`. Since
a ray only ever steps between orthogonal neighbours, that makes it impossible for
the DDA to stop outside the grid, which is what `pick_texture` relies on — its
comment now says so. All seven doors in the shipped bonus maps pass the stricter
rule unchanged.

**Two smaller changes came out of the same pass:**

- **`M` releases the mouse (bonus).** Mouse-look recentres the pointer on every
  motion with any sideways travel, so a 600 px drag towards the title bar by a
  real hand ended back at the window centre — a grader could not click the red
  cross of `cub3D_bonus`. `t_game.mouse_on` existed for this and was documented
  as "whether mouse-look is active", but nothing ever cleared it. `M` now toggles
  it: released, the cursor is shown and motion neither turns nor warps; pressed
  again, the cursor is hidden and recentred.
- **The distance floor is `1e-6`, not `> 0` (both halves).** `WIN_H / 3e-7`
  already exceeds `INT_MAX`, and converting an out-of-range double to `int` is
  undefined. This pass added the floor as *hardening* and called the case
  reachable "in principle" — **that was wrong, and a partner's audit showed it**
  (see the second pass below): walking straight into a wall from a `W` spawn stops
  1.6e-15 from it, and before the fix the wall visibly **vanished**.

**Known and left alone, on purpose:** a texture file whose XPM header declares an
absurd size (≈23 000² and up) crashes inside MiniLibX's own `mlx_int_parse_xpm`,
because `width × height × 4` overflows an `int` there. Missing, empty, binary,
directory, truncated, wrongly-sized and malformed XPMs are all refused cleanly,
and real textures up to 4096² load — the crash needs a hand-forged header.
*Correction (2026-10-12): "all malformed XPMs are refused" was not true — a
header with fewer than four numbers, or a key byte above 127, crashed MiniLibX.
Both are now refused, and so is the absurd size, by the pre-check described in
[the 2026-10-12 audit](#audit-2026-10-12--a-second-opinion-and-a-real-window).*

### Second pass — a partner's audit, checked claim by claim

The project partner sent an independent audit (made with an AI assistant, on an
older copy, against subject **v12.0** — this repository holds v11.0). Every claim
was reproduced against both the pre-fix code and the current code before anything
was changed, with the partner's own scene generator:

| # | Claim | Verdict |
|---|---|---|
| 1 | libft fails the Norm; `make norm` skips libft | Norm errors **already fixed** (libft is 56/56 clean). The `norm` target — and this tester's Norm check — did skip libft: **both fixed**. |
| 2 | Near a wall, `(int)(WIN_H / d)` overflows; far away, height 0 → NaN | Near: **confirmed and worse than rated** — the wall vanished on a straight walk (fixed by the `1e-6` floor above). Far: **already fixed** (the `lineheight < 1` clamp, 2026-09-13). |
| 3 | Extra commas in a colour are accepted | **Already fixed** (a comma count precedes `ft_split`). |
| 4 | A blank line inside the map is accepted | **Already fixed** (`has_inner_gap`, 2026-09-15). The proposed fix would also refuse a line of *spaces*, which this project deliberately keeps legal. |
| 5 | A NUL byte hides content | **Confirmed**, and worse: a NUL could hide a whole unclosed stretch of map, which was accepted. **Fixed**: `scene_has_nul` scans the raw bytes before parsing. |
| 6 | A border door segfaults the bonus | **Confirmed** — the same defect this audit found and fixed above. The proposed extra bounds check in `pick_texture` was not added: with doors validated like floor it can never fire, and its invariant is documented instead. |
| 7 | README does not describe the use of AI | **Confirmed** against v12.0's README requirement — added to [Resources](#resources). |
| 8 | An edited libft source does not reach the binary | **Confirmed. Fixed**: libft is asked `make -q` on every build and rebuilt only when stale. A second `make` now prints nothing, because nothing is rebuilt. |
| 9 | First build fails without `libbsd` | **Confirmed**: MiniLibX's `configure` also builds its test program, which links `-lbsd`, under `set -e`, with the error hidden. **Fixed**: only the library is built (`Makefile.mk`), its log shown only if it fails. |

Each fix has a tester check, and each check was seen **red on the pre-fix tree**
first. One of them was not the first time: the near-wall check asserted only that
*a* face was drawn, and stayed green against the broken build — the overflow
clamped to a one-pixel sliver of wall, which still counted. It now requires the
strip to span 90 % of the frame.

### Third pass — a big map was a slideshow

The re-audit timed frames on maps larger than any fixture. `is_wall` — called on
every step of every ray — bounded the column with `ft_strlen(grid[y])`, and the
bonus did it twice per step (`record_door` too). A frame therefore cost *row
length × ray length* per column:

| map | before (mandatory / bonus) | after |
|---|---|---|
| 9×7 (the suite's smoothness map) | under 16 ms (the check passed) | ~9 ms / ~9 ms |
| 300×300 room | **~260 ms / ~500 ms** (4 fps / 2 fps) | ~10 ms / ~12 ms |
| 1000×1000 room | 10 s to validate, ~3 s a frame | 0.13 s, ~20 ms a frame |

The sheet asks *"was the display smooth? … is the game playable or is it slow"*,
and a grader's own large map would have answered no. **Fixed** by measuring each
row once in `finalize_map` into `t_map.row_len`; every bound check (`is_wall`,
`leaky`, `toggle_door`, `record_door`, `cell_color`) reads it, and `free_game`
releases it. The suite's only smoothness check used a 9×7 map; it now also times
a 300×300 room against it, for both binaries, and those two checks fail on the
old code (264 ms and 507 ms a frame).

Also re-run on the fix: 67 + 76 scene cases under ASan+UBSan and valgrind, a
malloc failure injected at each of the first 400 allocations of both binaries
(none crashes; the claim made here at the time, that every one exits 1 with
`Error`, was never measured — most of the 400 come after the program's last
allocation, and two that did not ended in a wrong picture; see the third audit
of 2026-10-06). Known and left alone: `add_row`
copies the row-pointer array per line, so a 50 000-row map takes 3 s to load
(10 000 rows: 0.17 s).

### Fourth pass — fuzzing against a second validator, and a real minimise

One more audit, with methods the earlier passes had not used:

- **Differential fuzzing of the parser.** Thousands of scenes mutated from the
  shipped maps (lines deleted, duplicated, swapped, blanked; characters
  inserted, deleted, replaced, including `\r`, tabs, `+1`, `256`, high bytes),
  each run under ASan + UBSan + float-cast-overflow, and each verdict compared
  with an **independent validator written from the subject** (in the audit's
  scratch space, not shipped). Mandatory: 4 000 mutants, 793 accepted, **0
  disagreements**, 0 sanitizer reports, and the bonus binary agreed with the
  mandatory one on every door-free mutant. Bonus grammar (`D`, `DO`, `OD`):
  4 000 mutants, 681 accepted, 0 disagreements. Then 1 500 more bonus mutants
  with 200 random keys each (walk, strafe, turn, `E`/space on doors, `M`) and a
  frame rendered after every key: 274 accepted scenes played, 0 problems.
- **Real X, not the stub.** The window unmapped and remapped (what minimising
  does at the protocol level — this display's window manager ignores iconify
  requests) comes back pixel-identical, both binaries. 600 random real keysyms
  (letters, digits, modifiers, F-keys, arrows, Tab, Return): still running,
  still responding, and ESC then exits 0. MiniLibX's real XPM loader returns the
  open door's key colour as exactly `0xFF00FF` (1 144 pixels), so the overlay's
  transparency works outside the stub too.
- **Read line by line:** the Makefile, and the libft functions cub3D calls
  (`get_next_line`, `ft_split`, `ft_substr`, `ft_strjoin`, `ft_memchr`,
  `ft_strncmp`).

**One fix — `make fclean` left MiniLibX's build output behind** (`minilibx/obj/`,
`libmlx.a`, `libmlx_Linux.a`). They are git-ignored, so `git status` looked clean
while a grader's `ls minilibx` would not. `fclean` now also runs MiniLibX's own
`clean`; the next `make` rebuilds the library. A tester check (section 00) was
seen red on the old Makefile and green on the fix.

**And one harness fix.** The bonus resize check failed in a full sweep, as it had
once in the first pass. The cause was not the program: `:1` is Xwayland on the
user's live desktop, the bonus warps the pointer into its window at launch, and
mouse-look turns the view on any motion — a hand on the mouse during the sweep
rotated the view between the probe's two samples. With no input the bonus never
turns on its own (every stray motion event was traced; the one the window manager
causes when it places the window is a jump over the 320 px guard and is
ignored). The probe now presses `M` before sampling the bonus window.

### Audit 2026-10-05 — before changing the assets

A full re-audit on an unchanged tree (no source edit since the fourth pass),
with every probe rebuilt from scratch, then a study of what new textures may be:

- **Build gate:** no warnings, silent second `make`, libc calls `close cos exit
  floor free malloc open read sin write` only, Norm 94/94, `make fclean` leaves
  nothing behind.
- **Scene battery:** 75 mandatory and 82 bonus refuse/accept cases, each under
  ASan + UBSan + float-cast-overflow **and** under valgrind (leaks + descriptors):
  0 failures. The battery was itself shown to catch failures (18 flags against
  the wrong binary; a planted fd and byte leak reported).
- **Malloc failure** injected at each of the first 400 allocations, both binaries:
  no crash. (Written at the time as "every failure a clean `Error` exit" — not
  measured, and not true; corrected by the third audit of 2026-10-06.)
- **Differential fuzzing** against the independent validator: mandatory 4 000
  mutants (793 accepted), bonus 3 000 (529), bonus with 150 random keys each
  1 200 (229 played) — 0 disagreements, 0 sanitizer reports, parity held.
- **Frame time:** ~10 ms at 9×9, 11–14 ms at 300×300.
- **Tester:** 353/353, 0 skipped.
- **Asset rehearsal:** all ten textures replaced by generated 128×128 XPMs with
  300–700 colours (and a magenta opening in `door_open.xpm`): 353/353 again; the
  originals restored and md5-verified.
- **Texture loader limits**, measured: see [Changing the textures](#changing-the-textures).
  One trap for whoever swaps assets: an XPM `None` pixel loads as `0xFF000000`,
  not the `0xFF00FF` the open-door overlay skips — use magenta, not `None`.

No defect found.

**Re-audit after the asset change (same day).** With the Wolfenstein textures
and colours in place, the whole order again: subject unchanged; the sheet's
Walls block checked against the assets (ten pairwise-distinct images, no `None`
pixel, floor ≠ ceiling in every map, four distinct face textures in every map
the mandatory binary is shown with); build gate clean; battery 75 + 82 cases
under ASan+UBSan and valgrind, 0 failures; malloc injection clean; 5 800 fuzzed
mutants (800 with random keys), 0 problems; all ten textures pixel-exact through
the real MiniLibX (2 ms to load all); tester 353/353; `Defense/` regenerated and
a fresh copy builds, loads every texture and `fclean`s back to itself. No defect.

### Audit 2026-10-06 — from scratch, every step

The earlier 2026-10-05 re-audit had leaned on previous passes for the source
read. This one re-read the subject, the sheet and **every source line by line**,
and repeated the whole order until a pass found nothing (three passes).

**Program behaviour: no defect.** What the line-by-line read did find:

- **Twenty comment blocks that no longer told the truth**, all fixed: the speed
  constants described as "per frame" (they are per key event); `main` claiming to
  draw the first frame and `render_frame` claiming to be "the redraw after every
  move" (it is the loop hook); a comment attached to the wrong function
  (`init_steps`/`init_ray`); `add_row`'s cleanup described through the wrong
  path; `free_game` omitting `row_len`; the bonus `is_wall` describing the
  validator as it was *before* the 2026-09-28 door fix; the minimap's colour
  description; and a family of bonus comments written before `OD` existed
  ("five textures", "the door (DO)") — there are six.
- **Seven helpers exported but used in one file** — mandatory `parse_texture`,
  `tex_pixel`, `move_player`, `rotate_player`; bonus `parse_texture`,
  `is_door`, `move_player` — now `static`, per the project's own convention.
- Noted, not changed: `read_map`'s `height == 0` test cannot be true (the first
  map line is non-blank by construction); it is harmless, and an empty map would
  be refused later anyway.

**Tests added where there was a real gap:** nine checks that read the shipped
textures (see the tester README) — the stub's path-hashed colours made both
texture-swap checks blind to two identical files, and to an XPM `None` pixel in
the open door. Each was seen red on a planted defect. The tester README's
per-section headings also carried stale counts; fixed. Battery additions (not
in the suite): a texture path with a space, an absolute path, 5 000 spaces of
whitespace, the smallest legal map, trailing spaces after rows, colour bounds,
`.cub` only in a directory name — all handled correctly.

Re-verified on the final tree: build gate, battery 82 + 89 cases under
ASan+UBSan and valgrind, malloc injection, 5 800 fuzzed mutants per pass, frame
time, and the full tester (362).

**Second audit the same day (two passes).** The program again showed no
defect; the source read found one inaccurate Makefile comment (`make clean`
described as one `rm -rf build`, though it also cleans libft — fixed). The
tester audit, done this time by **reading the suite's own code**, found checks
that passed on no measurement at all: a door-blocking check that deleted its
own reference frame and could never fail, column comparisons over a reader
that might print nothing, "came to rest" over a replay that might deliver no
keys, nine "the frame changed" checks that counted missing frames as
different, an accepted-scene helper that ignored a crash after rendering, and
a refused-scene helper that accepted `Error` on any line. Each was shown
passing on nothing, fixed, and shown red (details in the tester README). Fuzzing
used fresh seeds (5 800 new mutants, 0 problems); tester 362/362.

**Third audit the same day (three passes) — one real defect.** Failing every
allocation of a run in turn, and requiring each run to end in `Error` or in the
unchanged picture, found what no earlier check could reach: when a malloc
inside `get_next_line` failed while the map was read, it answered NULL — the
same answer as end of file — and a failed copy in `gnl_save_rest` dropped the
rest of its buffer while the next call carried on reading. Rows vanished from
the middle of the map, the shorter map was still closed, and **the bonus
rendered a scene that was not the file's, with exit 0** (malloc #64 and #69 on
`maps/bonus.cub`; the mandatory parser is the same code and did it too on a
byte-identical mandatory scene). **Fixed** without touching libft:
`scene_has_nul`, which already reads every byte, records the file size;
`scene_line` counts the bytes `get_next_line` hands back; `parse_scene`
refuses the scene if they differ ("the scene file could not be read in full").
Verified at every allocation point of eight maps (1 061 points: each an
`Error` or an unchanged frame, 0 wrong). Also: an empty line inside the map
now says so ("empty line inside the map") instead of sharing "could not read
map" with an allocation failure, and an unreachable `height == 0` test was
removed. The tester gained the allocation-failure check for both binaries and
had seventeen kinds of check that could not fail on what they promised
rebuilt —
among them a no-relink check blind to sub-second relinks (10/10 missed),
valgrind checks that passed on a segfault, and door checks that passed with
an open door blocking the player (details in the tester README). Fuzzing used
fresh seeds in passes 2 and 3 (11 600 mutants, 0 problems); tester 368/368.
Pass 2 found one inaccurate comment in the new code (fixed); pass 3 found nothing.

---

### Audit 2026-10-12 — a second opinion, and a real window

A second, independent audit (Claude) of the snapshot the 2026-10-07/08 Codex
audit had covered; full report in [`cube3D_audit.md`](cube3D_audit.md). The
earlier audits never had a display; this one drove both binaries on a real X
server (key events, the close button, unmap/remap, move, shrink/regrow, a
400-key mash, RSS over 960 key presses, valgrind on live sessions).

**Fixed:**

- **MiniLibX crashed on two kinds of malformed `.xpm`** — a header with fewer
  than four numbers (NULL token), and a key byte above 127 (negative index into
  its colour table, an out-of-bounds heap write). MiniLibX may not be edited, so
  `init/xpm_read.c` + `init/xpm_check.c` check the file first, reading it with
  MiniLibX's own comment and string rules.
- **Bonus: a farther open door vanished through a nearer one** — only the
  first open door per column was recorded. Up to `DOOR_LAYERS` are now kept and
  overlaid farthest first; the wall and door strip arithmetic is one
  `set_strip`.
- **A read error in the scene pre-scan looked like end of file**, so a matching
  get_next_line failure let a truncated scene be accepted. It is now
  `Error: cannot read scene file`.
- **`make norm` said "norm clean" without norminette**; it now checks the tool's
  exit status.
- **ZQSD** now works next to WASD (`Z`/`Q` alias `W`/`A`).

**Checked and kept:** the face convention (`NO` = north-facing face, seen when
looking south — the eval sheet's wording); the bonus's 31 KB of valgrind
"still reachable", which is libX11/libXcursor's own caches created by
`mlx_mouse_hide` (0 bytes lost; the mandatory frees everything).

**Not changed, noted for later:** movement happens per key event, so holding a
key moves once, pauses for the keyboard's auto-repeat delay, then repeats —
playable, but a key-state model (press/release flags, move per frame) would be
smoother; it would also change how the tester replays keys.

## Audit 2026-09-15 — blank lines inside the map

The subject reserves the empty line as an **element separator** and names the
map as the exception:

> *"Except for the map content, each type of element can be separated by one or
> more empty lines."*

So a blank line inside the map is a misconfiguration. It was being accepted —
and, worse, it silently changed the map:

```
1111
1001
1111
        <- an empty line
1111
1N01
1111
```

`validate_map` could not see it. That scan walks `while (grid[i][j])`, so a
**zero-length row has no cells** and is stepped straight over — while still
counting toward `map.height`. `is_wall` then reports every column of that row
as a wall, because `j` is past the row's end. The map was accepted, split in
two, and rendered with a solid full-width slab where the blank line had been,
which is not the map the file shows.

The general shape is worth remembering: **a rule written as "for each cell,
check P(cell)" has nothing to say about a row with no cells in it.**

Fixed by a separate `has_inner_gap` pass after the trailing-blank trim, in
`srcs/parse/parse_map.c` and `srcs_bonus/parse/parse_map_bonus.c`, since the
property is about a row's *existence* rather than about any cell in it. A row
of **spaces** stays legal: spaces are valid map cells standing for void, and
such a row is only void the map already permits anywhere else.

---

## Deep Dives

Per-concept notes in [`deep_dive/`](deep_dive/):

- [Raycasting & DDA](deep_dive/Raycasting_DDA_Deep_Dive.md)
- [Camera & Projection](deep_dive/Camera_And_Projection_Deep_Dive.md)
- [Wall Texturing](deep_dive/Wall_Texturing_Deep_Dive.md)
- [Scene Parsing](deep_dive/Scene_Parsing_Deep_Dive.md)
- [miniLibX & the Render Loop](deep_dive/MiniLibX_And_Render_Loop_Deep_Dive.md)
- [Doors (bonus)](deep_dive/Doors_Deep_Dive.md)
- [Minimap (bonus)](deep_dive/Minimap_Deep_Dive.md)
- [Mouse-look (bonus)](deep_dive/Mouse_Look_Deep_Dive.md)
- [Memory & FD Management](deep_dive/Memory_And_Fd_Management_Deep_Dive.md)

And about the tooling:

- [Testing a renderer](tester/deep_dive/Testing_A_Renderer_Deep_Dive.md) — why
  a second implementation is the only usable oracle for a picture, and six
  fixtures that produced confident red lines against correct code
- [Drawing a raycaster](visualizer/deep_dive/Drawing_A_Raycaster_Deep_Dive.md)
  — what is worth drawing about a renderer that already draws

---

## Resources

- Lode Vandevenne, *Raycasting* (Lode's Computer Graphics Tutorial) — the
  canonical DDA-raycaster reference this project follows.
- F. Permadi, *Ray-Casting Tutorial* — the classic step-by-step explanation.
- *Wolfenstein 3D* (id Software, 1992) — the game that started it all.
- miniLibX documentation — images, hooks, and the event loop.
- **Textures:** Wolfenstein 3D © id Software, from the 1992 v1.4 shareware
  episode (archived at <https://archive.org/details/wolf3dsw>), decoded with the
  game palette as published in Wolf4SDL's `wolfpal.inc`. Used for this private
  school project only — see [The shipped textures](#the-shipped-textures--wolfenstein-3d).

### Use of AI

AI assistants were used on this project, and every change they proposed was
reproduced, reviewed and tested before being kept:

- **Anthropic's Claude** — auditing the mandatory and bonus parts against the
  subject and the evaluation sheet, writing the tester in `tester/`, the
  comments in the sources, this README and the `deep_dive/` documents.
- **A second assistant, used by the project partner** — an independent audit of
  the parser, the renderer and the build rules; its findings were checked claim
  by claim (see the 2026-09-28 second pass above).

*To complete by the authors: which parts of the code itself, if any, were
written with AI help.*
