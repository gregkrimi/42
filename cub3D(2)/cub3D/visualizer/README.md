# cub3D — visualizer

A `.cub` file answers none of the questions you actually have about it. Is the
map sealed? Where does the player start and which way do they face? What does
one ray do on its way to a wall? Which compass face will each screen column
show?

All of that is decided by arithmetic the file does not contain. Five modes draw
it.

```
  THE MAP, AS THE FILE SPELLS IT
  ────────────────────────────────

    4 x 3 cells

    ████
    █N !
    ████

    1 cell(s) marked ! are open to the void
      a walkable cell touching a space, a shorter row, or the edge of the
      grid. The subject: "The map must be closed/surrounded by walls, if not
      the program must return an error."
      it is not a cosmetic complaint: a ray that escapes never hits anything,
      so the DDA loop never terminates and the program hangs.
```

---

## Contents

- [Running it](#running-it)
- [The five modes](#the-five-modes)
- [Why it re-derives everything](#why-it-re-derives-everything)
- [What it reads from the project, and what it does not](#what-it-reads-from-the-project-and-what-it-does-not)
- [How it works](#how-it-works)
- [Limitations](#limitations)

---

## Running it

```sh
./visualizer/run.sh maps/test.cub            # --map, the default
./visualizer/run.sh --rays maps/rooms.cub
./visualizer/run.sh --columns maps/test.cub step=160
./visualizer/run.sh --view maps/rooms.cub cols=90 lines=20
./visualizer/run.sh --dda maps/test.cub col=640
./visualizer/run.sh --no-color maps/test.cub
./visualizer/run.sh --help
```

Nothing is built and nothing is run: every mode reads the `.cub` file and does
the arithmetic itself. It works on a project that does not compile, which is
exactly when a question about a scene is hardest to answer.

---

## The five modes

### `--map` — the grid, and every leak marked

The default, and the one to run first. The map drawn as a grid, with the
player's cell and facing, the void as dim dots, doors in blue, and **every
walkable cell that touches the void marked `!` in red**. A door counts as
walkable here: the map is validated with every door closed, but any of them
can be opened, so a door on the outer wall is a leak — the bonus parser
refuses it, and since 2026-10-12 this mode marks it.

That marking is the point. The subject's rule is one sentence —

> *"The map must be closed/surrounded by walls, if not the program must return
> an error."*

— and an unsealed map is usually **one cell wrong out of several hundred**. A
program that prints `Error: map is not closed` is correct and completely
unhelpful; a list of coordinates is barely better. A marked grid puts the
answer where your eye already is.

Under the grid: whether a player exists and is unique, where they stand (the
cell *centre*, which is what makes the first frame independent of which corner
you measure from), and a check that each named texture file actually exists.

### `--rays` — the field of view, from above

```
    █▓▓▓▓▓▓███████████D█████
    █          █          █
    █ ↓        █          █
```

A top-down fan of rays from the player, with every cell a ray ends on shaded
in **the colour of the compass face it presents**. Then a tally, and the field
of view in degrees.

This is the picture that makes the camera plane concrete. Its *length* is the
FOV and nothing else: 0.66 is about 67°, and the fan visibly widens or narrows
if it changes. It is also where "the player can see round that corner" stops
being a guess.

### `--columns` — the screen, column by column

```
    col    face  distance   rows           height
    ----------------------------------------------------
    0      SO    1.5000     120..600       ####################
    640    SO    1.5000     120..600       ####################
    1120   SO    1.5000     120..600       ####################
```

One line per sampled column: which face, how far, which screen rows the strip
covers, and a bar for the height.

Every column at exactly `1.5000` is not a bug — it is the **perpendicular**
distance doing its job. A flat wall square-on to the view renders at constant
height; using the ray's own length instead is the fisheye, and the walls would
bow outward with the edge columns reading further away than the centre. Seeing
the number *not* vary is how you know the fisheye correction is there.

### `--view` — the first-person view, in the terminal

```
    `````````````````````````````````````````*********
    ``````````````````````````````+++++++++**********
    ------------------------------=====+++++++++*****
    ,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,=====+++++++++*****
```

The rendered view, as text. Nearer walls are brighter, `` ` `` is ceiling, `,`
is floor, and each face keeps its colour — so the four textures are
distinguishable without any texture at all.

Not a substitute for running the program. It is the same arithmetic the program
does, drawn where a window cannot open, which makes it the fastest way to
answer *"what is the player actually looking at"* over SSH.

### `--dda` — one ray, step by step

```
    step  cell      crossed sideDistX    sideDistY
    ----------------------------------------------------
    1     ( 4, 1)   y-line  inf          1.50000
    2     ( 4, 0)   y-line  inf          2.50000

    stopped in cell (4,0) after 2 step(s)
    perpendicular distance 1.50000  ->  face SO

    WHY THAT FACE. The ray crossed a horizontal grid line, so it struck a
    north/south-facing surface; travelling north (-y) along that axis means
    arriving at the SO face.
    The rule is INVERTED from the direction of travel, and inverting it
    wrongly is the classic cub3D texture bug: the picture still looks
    plausible and two of the four faces are swapped.
```

The DDA is four lines of code and completely opaque until you watch it take
steps. Each row is one iteration: which axis had the nearer grid line, which
cell that moved into, and the two running distances afterwards.

`sideDistX = inf` there is the ray travelling straight up: with `rayDirX = 0`
the distance to the next vertical line is infinite, so the march is all
y-steps. That is correct and looks alarming the first time.

The closing paragraph spells out the **face rule** — the requirement the
evaluation sheet asks about by name, and the one most cub3Ds get subtly wrong.
It is printed as a derivation rather than a result, so a reader can check the
rule itself instead of trusting either implementation.

---

## Why it re-derives everything

`cubview.py` shares no code with the project and none with the tester. It
parses the `.cub` itself, walks its own DDA, and computes its own faces and
strip extents.

That is the rule every visualizer in this repository follows, for one reason:
**a picture generated from the implementation agrees with the implementation,
including where the implementation is wrong.** A drawing that asked the program
what it computed could never show you a mistake — it would show you the
mistake, rendered confidently, and you would nod.

It also means the visualizer and the tester's `lib/expect.py` are a **third**
and a second opinion. They were written separately and are expected to agree;
if they ever disagree, one of them has a bug, and that is information a single
shared implementation could not produce.

---

## What it reads from the project, and what it does not

Three numbers come from the project's own sources: `WIN_W`, `WIN_H`, and the
camera-plane length. `run.sh` hands them over as environment defaults
(`CUBVIEW_W`, `CUBVIEW_H`, `CUBVIEW_PLANE`), so a `w=`, `h=` or `plane=` you type
still wins — until 2026-10-12 they were appended after your arguments and
silently replaced them.

None of the three is specified by the subject. A cub3D window may be any size,
and the field of view is the author's choice — 0.66 is a convention, not a
requirement. Hard-coding them would mean **drawing a preference**, and the
drawing would go wrong the moment the author changed their mind.

Everything the subject *does* specify is derived here from scratch: the ray
direction for a column, the DDA march, the perpendicular distance, the
inverse-distance projection, and the face rule.

> Read what the project is free to choose. Derive what the subject fixes.

---

## How it works

```
visualizer/lib/cubview.py     the implementation
visualizer/run.sh             option parsing, the three read constants
```

**`read_scene`** splits the file into `{identifier: value}` and map rows, with
a deliberately simple rule: the map is everything from the first line that is
neither blank nor an element, to the end, with trailing blank rows dropped. If
that ever disagrees with the project's parser about where the map begins, the
disagreement is worth seeing rather than hiding.

**`leaks`** returns every walkable cell with a neighbour that is out of bounds,
past the end of a ragged row, or a space. Four orthogonal neighbours only —
diagonals do not count, because a ray cannot leave through a corner.

**`cast`** is the DDA, written from the algorithm's description: step to
whichever axis has the nearer next grid line, remember which axis that was,
stop on the first solid cell, and take the perpendicular distance. `solid`
treats `0`, the four spawn characters and `d` (an open door) as passable —
everything else, including a space and a closed door `D`, stops the ray.

**`glyph`** is a function rather than a table, which is not a stylistic
preference: a table built at import time would bake in the colours before
`--no-color` had been parsed, so `--no-color` worked everywhere except the map
glyphs — the one place it is most wanted, since that is what you pipe to a
file.

---

## Limitations

- **It draws the scene, not the program.** Every mode is an independent
  derivation. If the project renders something different, the visualizer will
  not tell you — the tester will, by comparing them.
- **`--view` is a text approximation.** Ten shades and one colour per face,
  with no textures. It shows geometry, not appearance.
- **Doors are drawn in their closed state.** Opening one is a runtime event; a
  `.cub` file only ever declares `D`.
- **The bonus scene format is read but not specially drawn.** `DO` and `OD`
  are listed and doors are coloured, but the minimap and the mouse are runtime
  features with nothing in the file to draw.
- **Options are checked.** A numeric option below its minimum (`step=0`,
  `w=0`, …) is refused with a message and exit 2, not a traceback.
- **No mode is a verdict.** A scene can look perfectly tidy here and still
  render wrongly, which is what the tester's section 30 is for.

---

## See also

- [`deep_dive/Drawing_A_Raycaster_Deep_Dive.md`](deep_dive/Drawing_A_Raycaster_Deep_Dive.md)
  — what is worth drawing about a renderer, why the leak marking is the most
  useful thing here, and the face rule as a derivation
- [`../tester/README.md`](../tester/README.md) — the suite that asserts what
  these pictures show
- [`../deep_dive/Raycasting_DDA_Deep_Dive.md`](../deep_dive/Raycasting_DDA_Deep_Dive.md)
  — the algorithm itself
- [`../README.md`](../README.md) — the project
