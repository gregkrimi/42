*This project has been created as part of the 42 curriculum by nlouis-a, gpelmard.*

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
- Python 3 for `make test`; Valgrind is optional for memory checks.

### Build

```sh
make            # builds the mandatory binary  ./cub3D
make bonus      # builds the bonus binary      ./cub3D_bonus
make clean      # remove object files and the MiniLibX build products
make fclean     # also remove the binaries
make re         # fclean + build mandatory
make norm       # check srcs/, srcs_bonus/, includes/ and libft/
make test       # run regression tests without opening a window
```

The Makefile compiles `libft/` (copied helper library) and `minilibx/` via their
own Makefiles, then links the project. Objects mirror the source tree under
`build/`, and header dependencies are tracked with `-MMD -MP`, so a touched
header recompiles only the files that use it.

The bundled MiniLibX has a `library` target so the project does not build its
separate demo, which requires `libbsd` development files on Linux. Its XPM reader
also checks header fields, dimensions, palette entries, pixel rows and file
bounds, and releases partially loaded images on failure. Keep this bundled
version when building the project so malformed textures are rejected safely.

### Run & Controls

```sh
./cub3D       maps/test.cub
./cub3D_bonus maps/rooms.cub
```

| Input | Action |
|-------|--------|
| `W` / `S` | move forward / backward |
| `A` / `D` | strafe left / right |
| `←` / `→` | turn left / right |
| mouse (bonus) | turn (look) left / right |
| `SPACE` / `E` (bonus) | open / close the door directly ahead |
| `ESC` | quit cleanly |
| window close button | quit cleanly |

Sample scenes in `maps/`: `test.cub` (mandatory), and bonus scenes `bonus.cub`
(two rooms + a door), `maze.cub` (hedge maze), `pillars.cub` (pillared stone
hall), `rooms.cub` (four rooms joined by doors). Invalid scenes live in
`maps/bad/`.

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
- Empty or whitespace-only lines cannot split the map. Blank lines after its
  final row are allowed.
- **Bonus** extends the format: a `D` cell is a door, and two extra elements give
  its textures — `DO` (closed door) and `OD` (open door frame, with a
  transparent passage).

Any malformed element, missing element, illegal character, unclosed map, or a
count of players ≠ 1 makes the program print `Error\n<reason>` and exit.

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

`parse_scene` opens the file and reads the element lines first (`handle_elements`),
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
`.xpm` wall texture into its own image and grabs its raw pixel memory. Drawing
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

A door is a `D` map cell. It blocks rays and movement while **closed**, but map
validation treats it as a cell that will become walkable: it cannot touch the
outside or a void space. Pressing `SPACE`/`E` toggles the
cell ahead between `D` (closed) and `d` (open). An open door is walkable floor, and
is rendered **see-through**: the ray passes through it to the wall behind (so you
see the next room), and an open-door frame texture is overlaid at the door's
distance, skipping a magenta sentinel color so the opening shows through. See
[Doors — Deep Dive](deep_dive/Doors_Deep_Dive.md).

### Minimap

After the 3D view is drawn, a top-left overlay shows a square of cells centred on
the player (walls, doors, floor), with the player as a marker plus a short heading
line. See [Minimap — Deep Dive](deep_dive/Minimap_Deep_Dive.md).

### Mouse-look

The cursor is hidden and warped back to the window centre on every motion event;
the view turns by the *travelled* delta since the last event. Because it never
reaches a window edge, turning never stalls. See
[Mouse-look — Deep Dive](deep_dive/Mouse_Look_Deep_Dive.md).

---

## Key Data Structures

```c
t_img     // an mlx image + its raw pixel buffer (frame buffer and each texture)
t_player  // camera: position (posx/y), facing dir (dirx/y), camera plane (planex/y)
t_map     // grid (array of ragged rows), width, height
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
    textures.c         load the .xpm wall textures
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
  render/door_bonus.c      record_door + the see-through open-door overlay
  events/mouse_bonus.c     mouse-look motion hook
  events/doors_bonus.c     toggle_door

textures/   wall/door .xpm files (64×64)
maps/       sample scenes (+ maps/bad/ invalid scenes)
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

```sh
# Build clean, no warnings
make re && make bonus

# Norm
make norm                       # includes the libft sources

# Parsing, projection and XPM regression checks, without an X server
make test
python3 tests/regression.py --valgrind

# Error handling (must print Error + reason, exit non-zero)
./cub3D maps/bad/no_north.cub
./cub3D maps/bad/open_map.cub
./cub3D maps/bad/two_players.cub
./cub3D maps/bad/bad_char.cub
./cub3D maps/bad/color_oob.cub

# Leaks + file descriptors (0 lost, only the 3 std fds at exit)
valgrind --leak-check=full --track-fds=yes ./cub3D maps/test.cub

# Sanitizers (compile the sources with -fsanitize=address,undefined)
#   exercise parse → init → render → free; clean on all maps
```

The render path is also verifiable headlessly by dumping the frame buffer to a PPM
image (build a small test main from the objects minus `main.o`), which sidesteps
live X11 window capture quirks on WM-less displays.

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

---

## Resources

- Lode Vandevenne, *Raycasting* (Lode's Computer Graphics Tutorial) — the
  canonical DDA-raycaster reference this project follows.
- F. Permadi, *Ray-Casting Tutorial* — the classic step-by-step explanation.
- *Wolfenstein 3D* (id Software, 1992) — the game that started it all.
- miniLibX documentation — images, hooks, and the event loop.

### AI assistance

During maintenance, AI assisted with reviewing the project against the subject,
reproducing invalid-input and rendering failures, and implementing corrections.
The affected parts were RGB and map validation, bonus door boundaries, wall and
door projection, the bundled MiniLibX XPM reader, Makefile dependency handling,
Norm formatting in libft, and this documentation. AI also helped write the
regression tests and run compilation, Norminette, UBSan, Valgrind and GDB checks.
This describes the maintenance work; it does not claim an origin for the earlier
implementation. The authors must understand and be able to explain the submitted
code during evaluation.
