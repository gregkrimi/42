# cub3D — tester

A raycaster's only output is pixels. So every geometric claim in this suite is
checked against **a second raycaster**, written from the algorithm rather than
from this project's C — column by column, all 1280 of them.

```
  ✓ spawning N shows exactly the faces the oracle predicts (SO)
  ✓ spawning S shows exactly the faces the oracle predicts (NO)
  ✓ spawning E shows exactly the faces the oracle predicts (NO WE)
  ✓ spawning W shows exactly the faces the oracle predicts (EA NO)
  ✓ all 1280 columns draw the face the oracle predicts
  ✓ every wall strip starts and ends where the oracle says
    (worst disagreement: 0 row)
```

---

## Contents

- [Running it](#running-it)
- [Three things that make pixels testable](#three-things-that-make-pixels-testable)
- [The oracle](#the-oracle)
- [The sections](#the-sections)
- [The defect this suite found](#the-defect-this-suite-found)
- [What an audit found that this suite did not (2026-09-28)](#what-an-audit-found-that-this-suite-did-not-2026-09-28)
- [Six fixtures that lied](#six-fixtures-that-lied)
- [Validating the detectors](#validating-the-detectors)
- [What this suite cannot check](#what-this-suite-cannot-check)

---

## Running it

```sh
./tester/run.sh              # mandatory
./tester/run.sh --bonus      # bonus only
./tester/run.sh --all        # both
./tester/run.sh -s 30        # one section
./tester/run.sh --help
```

| | Section | checks | what it covers |
|---|---|---:|---|
| **M** | 00 build | 28 | name, no relink **to the nanosecond**, rules (`$(NAME)` included), flags **on every compile command**, Norm (libft included, every file accounted for), the allowed-function list **over libft.a too**, **an edited libft relinks**, **a fresh clone builds on the first `make`** |
| | 10 config | 57 | every element, every misconfiguration, the `.cub` rule, **a NUL byte refused** |
| | 20 map | 46 | the six characters, closure (orthogonal only), one player, blank lines, sizes |
| | 30 render | 28 | **every column against the oracle**, faces, perspective, colours, **a straight walk into a wall**, **the shipped textures really differ** |
| | 40 events | 24 | ESC, the red cross, WASD, arrows, round trips, 513 unknown keys (ZQSD aliases excluded) |
| | 50 memory | 27 | leaks on ten paths, descriptors, X resources, **growth per action**, **every malloc failed in turn** |
| | 90 eval sheet | 70 | the scale walked in its own order, **plus a real X resize, the bonus binary against the mandatory error set, and frame time on a 300×300 map** |
| **B** | 10 doors | 37 | opening, closing, texture swap, passability **read from where the player ends up**, hostile sequences, **a door on each outer edge refused**, **the open door's see-through pixels**, **every malloc failed in turn** |
| | 20 minimap | 17 | per-tile colours, scrolling, overlay, ragged and tiny maps |
| | 30 mouse | 18 | hidden cursor, travel-based rotation, recentring, **mouse ≡ arrow**, `M` releases and recaptures |
| | 40 collisions | 16 | coming to rest, sliding, doors as walls (shut and open checked apart), the bonus inventory |
| | **total** | **368** | |

*(Running one section with `-s NN` reports two extra checks: the headless build
is a prerequisite every section needs, and section 00 is where it lives.)*

Requirements: `cc`, `python3`, `valgrind` (the memory sections skip cleanly
without it), `norminette` (likewise). **No X server is needed** for 366 of the
368 checks — everything else runs against the headless MiniLibX stub. The two
resize checks in section 90 are the exception: they need a real display and
skip cleanly without one, reported as skips rather than passes, because a check
that cannot run is an unknown.

---

## Three things that make pixels testable

cub3D prints nothing when it works. It opens a window, raycasts, and waits.
There is no output to diff, no exit status to read, not even so_long's move
counter. Three mechanisms turn that into something a script can assert on.

### 1. `tools/mlx_stub.c` — a headless MiniLibX

The project's sources link against it **unchanged**. The frame buffer becomes
ordinary heap memory, which buys three separate things:

- **valgrind polices every pixel write.** A strip that escapes the image — the
  classic raycaster bug where the height overflows at a corner — is an invalid
  write here instead of silent corruption of X's shared memory.
- **Frames dump as PPM**, one per frame boundary, so "did the view change" is
  a `cmp`.
- **Keys, motion and the close button replay through the project's real
  hooks**, so the event layer is exercised rather than assumed.

Two things were added to the stub for this project: `mlx_mouse_hide` /
`mlx_mouse_move` / `mlx_mouse_get_pos`, and an `m<x>:<y>` item in `MLX_EVENTS`
that fires an X11 MotionNotify. Without them the bonus binary **would not
link**, so mouse-look was outside the harness entirely.

### 2. Each texture is a flat colour, hashed from its path

The stub does not decode XPM. It reads the real width and height from the
values line and fills the image with one colour derived from the file's path.

That sounds like a loss and is the opposite: it means **each of the four wall
textures renders as its own unmistakable colour**, so *"which compass face is
drawn in screen column 640"* — the sheet's hardest item, and the one no human
can answer by staring at a screenshot — becomes a lookup in a colour table.
`lib/frame.py` reproduces the hash and reads the answer off the pixel.

Decoding XPM properly would give prettier frames and weaker tests.

### 3. `lib/expect.py` — the second raycaster

Covered next, because it is the reason this suite exists.

---

## The oracle

Every other way of checking a raycaster is a tautology or a guess:

- reading the project's own numbers back and asserting they are what the
  project computed proves nothing;
- looking at a screenshot proves that *something* was drawn.

The only check that can fail for a real reason is **a second implementation of
the same specification**, written independently and compared column by column.
So `expect.py` computes, for every screen column: which wall the ray hits,
which compass face the player is looking at, how far away it is, and where the
strip starts and ends.

### What it takes from the project, and what it derives

Three numbers are read out of the project's header and passed in: the window
width, the window height, and the camera-plane length. **None of the three is
specified by the subject** — a window may be any size, and the field of view is
the author's choice — so an oracle that hard-coded them would be testing a
preference rather than a requirement.

Everything the subject *does* specify is derived from scratch:

- the ray direction for a column, `dir + plane * camera_x`;
- the DDA march to the first solid cell;
- the **perpendicular** distance, which is what removes the fisheye;
- the inverse-distance strip height and its centring;
- and the face rule.

### The face rule, which is the item that matters

> Side 0 means the ray crossed a **vertical** grid line, so it struck an east-
> or west-facing surface — and travelling **east** you arrive at the wall's
> **west** face.

The rule is inverted from the direction of travel. Inverting it wrongly
produces a picture that looks entirely plausible and is wrong on two of the
four faces, and it is the most common cub3D defect. A screenshot cannot catch
it. 1280 independent agreements can.

The result: **every column agrees, and the worst strip disagreement is zero
rows.** (The check allows one row of slack, because the project rounds with a
cast to `int` and the oracle with Python's floor division; a fisheye error is
tens of rows, so the tolerance cannot hide the bug it exists for.)

---

## The sections

### 00 — build (28)

The sheet's opening item is pass/fail for the whole defence: *"Check that the
project compiles well (without re-link) ... and that the executable name is
cub3D."* A relink means the dependency graph is wrong and the grader sees it in
one command.

Plus the six Makefile rules (`$(NAME)` included), the three flags and `cc` on
every compile command `make -n` prints, the vendored libft built
through its own Makefile, a recursive `fclean` (libft and MiniLibX included), norminette over `srcs/` **and**
`srcs_bonus/` (the subject: *"If you have bonus files/functions, they are
included in the norm check"*), and the allowed-function list — read from the
symbol table, [carefully](#validating-the-detectors).

### 10 — the scene file (57)

Also pass/fail for the defence: *"check that the program returns an error and
exits properly when the configuration file is misconfigured ... If not, the
defense is over."*

Every check asks three things at once: does it refuse, does it exit 1, and does
it print `Error\n` first. The helper distinguishes **accepted** from **crashed**
from *"refused but said the wrong thing"*, because those are three different
problems and only one of them is a parser bug.

Seventeen colour formats, each identifier missing and each duplicated, an
unknown key, an identifier with a suffix, a path that does not exist, a path to
a non-XPM, an empty path, five bad extensions, a directory, a directory whose
name ends in `.cub`. And the freedoms the subject grants — any order, many
blank lines, extra spaces, no trailing newline — must all be **accepted**,
because a parser that only ever refuses is not a parser.

### 20 — the map (46)

The six legal characters and fourteen illegal ones, tabs, CRLF, a hole in each
of the four walls, a walkable cell on the first and last row, a ragged row, a
space orthogonally adjacent to floor (refused) and diagonally (accepted), an
offset map, an L-shaped map, interior pillars, zero players, two players, all
four spawn orientations, blank lines, a 1×1 map, a walls-only map, and a
200×200 map that parses and renders in 136 ms.

Closure is the rule with teeth, and the reason is worth stating: **a ray that
escapes an unsealed map never hits anything, so the DDA loop never terminates.**
An open map is not a cosmetic complaint — it is a hang.

### 30 — the picture (28)

The oracle section, described above. Plus: the frame is the declared size, it
holds at least three colours (a flat fill is not a rendered maze), floor and
ceiling are both painted and differ, editing `F` and `C` repaints the same
areas in the new colours and produces a different frame, changing a texture
path changes the render **and leaves the geometry alone**, strips take more
than one height, and the DDA terminates on every shipped map.

And the **shipped textures themselves**, read pixel by pixel by `lib/xpm.py`,
because the stub's colours come from the path and cannot see an image: every
pair of `textures/*.xpm` must differ in at least 20 % of its pixels, each map
the mandatory binary is shown with must put four different images on its four
faces, and no texture may declare an XPM `None` pixel (MiniLibX loads it as
black). Without these, the sheet's "change a texture path" item passes here even
when two files hold the same image — exactly what a grader's swap would expose.

### 40 — input (24)

Every key the subject names produces a visible change; W/S, A/D and the two
arrows each return the view to where it started; A and D go opposite ways and
so do the arrows; 50 presses into a wall on each axis neither escape nor hang;
ESC and the close button both exit 0; **no frame is drawn after ESC** (it ends
the program rather than merely stopping); and 513 unknown keycodes — every one
from 1 to 400 and 65360 to 65480 the program does not handle — leave it running
with **every** frame unchanged.

### 50 — memory, descriptors, X resources (27)

Ten error paths, each freeing a different subset of a half-built game. The
descriptor check uses `--track-fds`, because a leaked descriptor costs no
memory and valgrind's leak report is silent about it. The stub's
created/destroyed counts catch X resources valgrind cannot see — and the count
itself is asserted (`images=5/5` **and** at least 5), because `0/0` satisfies
"created equals destroyed" while proving nothing.

And the sheet's second, harder memory claim:

> *"The memory used must not increase each time an action is made."*

That is not a leak and valgrind's leak report cannot see it. The measurement
that can is the **total number of allocations**: 1 frame and 200 frames both
allocate **96 times**, and 1 key press and 50 key presses both allocate 96
times. The render loop and the event handler allocate nothing.

And one claim no other check reaches: **every malloc of a run is made to fail
in turn** (an `LD_PRELOAD` shim built into `$T`), and each run must end in
`Error` or draw exactly the uninjected frame. That is how the one defect of
2026-10-06 was found — `get_next_line` dropping rows when a malloc inside it
failed, so the bonus rendered a map that was not the file's, with exit 0.

### 90 — the evaluation sheet (70)

The scale walked in its own order, with each all-or-nothing block marked as
such — including *"was the display smooth?"*, measured as **0 ms per frame at
60 frames**.

Two additions on 2026-09-20:

**A real resize, on a real X server.** The sheet's *"hide all or part of the
window ... then minimize the windows and maximize it back"* is, at the protocol
level, one thing: X throws the window's pixels away and asks the program for
them back with an `Expose`. A shrink-then-regrow is the same destruction and a
script can drive it, so `tools/x11_resize_check.sh` builds the project the
ordinary way against the real MiniLibX and `tools/x11_probe` shrinks the window
to a third, grows it back, and compares a 120×120 patch at the image centre.
Shrinking is the point — growing alone proves nothing, because X preserves the
old pixels under bit gravity and only the new margin is undefined. cub3D passes
this for a different reason than miniRT does (a `mlx_loop_hook` that repaints
every frame, rather than an `Expose` handler), and that difference is worth a
check rather than an argument. The probe was verified to discriminate: pointed
at miniRT before its `Expose` fix, it reports the patch as one flat colour.

**The mandatory error set, through the bonus binary.** The Common Instructions
say the two parts are graded separately, and `srcs_bonus/` carries its own
`parse_validate`, `error.c` and `main` — so a rule tightened on one side and
not the other was invisible to every other check here, all of which run the
mandatory build. The bonus parser accepts strictly more (`D`/`d` doors, the
`DO`/`OD` identifiers) and relaxes none of the rules these maps break, so every
map in `maps/bad/` must still be refused by both.

### Bonus (88)

Doors get the most attention because a door has the most ways to go quietly
wrong while still looking like a door: opening but never closing, closing on
top of the player, blocking rays when open, being operable through a wall.
Each is a check. The open-door texture is also read directly: it must hold
pixels in the `DOOR_ALPHA` colour (read from the header), no XPM `None` pixel,
and some visible frame; and `maps/bonus.cub` must show four different face
images, like the mandatory maps.

The strongest bonus result is in mouse-look: **120 px of mouse travel renders
exactly the same frame as one right-arrow press.** `MOUSE_SENS` and
`ROT_SPEED` are independent constants, and the check derives the pixel count
from their ratio — two entirely different input paths reaching identical
pixels.

Section 40 also reports the **bonus inventory**: four of the subject's five
bonuses are implemented (collisions, minimap, doors, mouse), animated sprites
are not. The sheet scores 0–5 by hand; the suite says which ones work and
leaves the arithmetic to the human.

---

## The defect this suite found

**A blank line inside the map was accepted, and silently changed the map.**

The subject reserves the empty line as an element separator and names the map
as the exception:

> *"Except for the map content, each type of element can be separated by one or
> more empty lines."*

`validate_map` could not see the violation. It walks `while (grid[i][j])`, so a
zero-length row has no cells and is stepped straight over — while still
counting toward `height`. `is_wall` then reports every column of that row as a
wall, because `j` is past the row's end. So this:

```
1111
1001
1111

1111
1N01
1111
```

was accepted, split in two, and rendered with a **solid slab** where the blank
line had been — which is not the map the file shows.

Fixed in `srcs/parse/parse_map.c` and `srcs_bonus/parse/parse_map_bonus.c` with
a `has_inner_gap` check after the trailing-blank trim. A row of *spaces* stays
legal: spaces are valid map cells standing for void, and such a row is only
void the map already allows anywhere else.

---

## What an audit found that this suite did not (2026-09-28)

Two bonus defects got past 325 green checks. Both are now checked, and both new
checks were **seen red against the old sources first** (the six door placements
and four `M` behaviours all fail on the pre-fix tree, pass on the fix).

**1. A door on the outer wall segfaulted the bonus.** The validator treated a door
as solid and never checked a door cell's neighbours, so `111D111` as the top row
was accepted; opened, it let a ray leave the grid and `pick_texture` read
`grid[-1]`. This suite *had* a check for it — and the check lied, in the direction
that matters most: it was **green against broken code**. Its fixture was named
`door_border` and its comment said *"a closed door on the border is fine"*, but
its `D` had floor on three sides. The name described the intent, the fixture did
not match the name, and nothing checked that it did. Section 10 now puts a door on
each of the four edges, past a short row's end, and next to a space, each its own
check, plus a door set in an interior wall that must still be accepted.

**2. The pointer could not reach the red cross of `cub3D_bonus`.** Mouse-look
recentres the pointer on every motion with sideways travel. The stub could see the
warps but not their consequence for a grader. Measured instead on the real binary
under real X with a hand-like drag (60 steps of `(+3, −10)` px): the pointer ended
at the window centre. **A perfectly vertical drag escapes** — the handler only
recentres when `dx != 0` — so a synthetic probe with no sideways drift reports the
opposite of what a person experiences. Section 30 now checks `M`: cursor shown,
no warp, no rotation, and a second `M` restoring mouse-look.

**And one phantom, recorded so it is not repeated:** the first run of this audit
reported *"the bonus window keeps its image across a shrink and a regrow"* as
failed. It passed 4/4 when rerun alone. The auditor had opened other windows on the
same display while the suite was reading pixels back from X, and one of them
covered the probe's window. **A sweep needs the display to itself**, not only an
unchanged source tree.

*Corrected by the fourth pass:* it happened again with no other window open, and
the real cause is the mouse. Display `:1` here is **Xwayland on the user's live
desktop**, the bonus warps the pointer into its own window at launch, and
mouse-look turns the view on any motion — so a hand on the mouse during the
sweep rotated the view between the probe's two samples. Reproduced on demand
(small pointer moves during the probe: "content LOST" 2/2). `tools/x11_probe.c`
now takes `X11_PROBE_KEY`, a key it presses before the first sample, and the
bonus check passes `m`, which releases mouse-look: 2/2 identical under the same
pointer moves. The program was right both times.

### Second pass — a partner's audit (same day)

An independent audit from the project partner found four more things this suite
did not check. Thirteen checks cover them (337 → 350), each seen **red on the
pre-fix tree** first:

| Section | New checks | What they catch |
|---|---:|---|
| M 00 | 5 | an edited libft source must relink cub3D, and a second `make` must not; a copy of the **git-tracked files only** must build on the first `make`, without building MiniLibX's test program (which needs `libbsd`) and without a warning in that first build's log; `make norm` must cover libft |
| M 10 | 6 | a NUL byte in the scene — inside the last map row, hiding an unclosed stretch of map, after a valid scene — is refused, by both binaries |
| M 30 | 2 | a straight walk into a wall (mandatory: 50 × W; bonus: 500 × W) must leave a wall strip at least 90% of the window tall in the centre column |

Two of those checks lied green on their first version, and are recorded as
fixtures 9 and 10 in the [deep dive](deep_dive/Testing_A_Renderer_Deep_Dive.md#twelve-fixtures-that-lied):
the wall check first asked only whether a face was *drawn* (a 1-pixel sliver
is), and the warnings check first read the log of the second `make` (which is
empty). The fresh-clone check needs git to list the tracked files, and reports
a skip outside a work tree.

### From-scratch audit — the suite could not see the assets (2026-10-06)

After the Wolfenstein textures became the defaults, a first draft of the set
had `east.xpm` and `brick.xpm` both red brick — and nothing here would have
said so. Both texture-swap checks compare frames from the stub, whose colours
come from the **path**: a different file name is a different colour even when
the two files hold the same image. The grader's swap uses the real textures.
Nine checks now read the shipped XPMs directly (`lib/xpm.py`): pairwise
distinctness, four distinct face images per graded map (mandatory and
`bonus.cub`), no `None` pixel anywhere, and an open door with real see-through
key pixels and a visible frame. Each was seen red on a planted defect —
a duplicated texture, a duplicated face, the key rewritten as `None`, an
all-transparent door — and green on the real assets. 353 → 362.

The same audit found the per-section headings below the table carrying stale
counts (from single-section runs, which add the two build prerequisites);
they now match the table.

### Second audit of the day — checks that could pass on nothing

Reading the suite's own code as a project (2026-10-06) found checks that a
missing measurement turned green. Each was **shown passing on nothing first**,
then fixed and shown red:

| Check | How it passed on nothing | Shown by |
|---|---|---|
| **"a closed door blocks the player and an open one does not"** | It saved `db_shut.ppm`, then `rm -f "$T/db"*.ppm` deleted it; `cmp` on a missing file reads as "different", so the check **could never fail** | removing the door from its fixture: still green |
| "all 1280 columns draw the face the oracle predicts", "every wall strip starts and ends where the oracle says" | disagreements counted over the frame reader's output — zero lines, zero disagreements | silencing `lib/frame.py` |
| "40 presses of W / S bring the player to rest" | one frame is "at rest" | replaying an empty key list |
| "the player still moves freely along the open axis" | `! cmp` is true when the files are missing | sending the snapshots elsewhere |
| 9 "the frame changed" checks (strafe, arrows, F/C edit, texture-path edits, mouse left/right/opposite, mouse recaptured) | bare `cmp`: missing frames count as "different" | missing strafe frames |
| "no shipped texture uses a None pixel" | empty output from a crashed `lib/xpm.py` | making it crash |
| every **accepted-scene** check (`c3_acc`) | a frame was enough — a run that rendered then crashed in teardown passed | a stand-in binary exiting 139 after rendering |
| every **refused-scene** check (`c3_rej`) | `Error` on any line passed, though the subject wants it first | a stand-in printing a line before `Error` |

The fixes: `c3_differ` in `lib/common.sh` (0 = both frames exist and differ,
1 = identical, 2 = a frame is missing, which callers must fail); the column
loops require all 1280 columns compared; `c3_blocked` requires one frame per
press and at least one change of view; `c3_acc` requires exit 0; `c3_rej`
requires the first line to be exactly `Error`. The total stays 362 — no check
was added; sixteen individual checks, and the two helpers behind 64 scene
checks, can now fail where they could pass on nothing.

### Third pass — the suite's own map was too small (same day)

The smoothness check timed 60 frames on a 9×7 map and passed at ~9 ms a frame.
On a 300×300 room the same binary took **264 ms** a frame (the bonus 507 ms),
because `is_wall` called `ft_strlen` on the row at every DDA step. A timing
measured only on the map the suite chose says nothing about the map a grader
brings. Section 90 now times a 300×300 room as well and requires it to cost at
most 3× the 9×7 frame + 5 ms — a ratio, so a slower machine slows both sides —
for `cub3D` and `cub3D_bonus`. Both checks were run against the pre-fix sources
(red: 264 and 507 ms) and the fix (green: ~10 and ~12 ms). 350 → 352.

---

### Third audit of the day — a real defect, and checks that measured something else

The program had one defect, found by failing allocations one at a time — see
[section 50](#50--memory-descriptors-x-resources-27). The suite could not have
found it: nothing in it ever made an allocation fail. It now does, for both
binaries, and the check was seen red on the code before the fix (malloc #62 in
the mandatory build, #64 in the bonus, each a different map rendered with exit
0).

Reading the suite's code again turned up checks that **could not fail on the
thing their name promised**. Each was shown passing on a planted defect, fixed,
and shown red; every planted file was restored and checked by md5.

| check | why it could not fail | planted defect it now catches |
|---|---|---|
| "a second make does not relink" (00 and the SHEET copy in 90) | whole-second mtimes; a link takes a fraction of one | a Makefile relinking on every make: missed 10/10, now caught 10/10 |
| every "leaks nothing" / descriptor check | the shared helper failed only on valgrind's 97; a crash exits 139/134/127 | a segfault under valgrind (`VG_MAX_RC=1`, opt-in in `tools/tester_lib.sh`) |
| "a closed door blocks the player and an open one does not" (×2, doors and collisions) | the end frames differ anyway: `OD` against `DO` | an open door that blocks; a shut door that does not — read by turning round (`c3_behind`) |
| "no unknown keycode changed the view" | the mash held W A S D and both arrows, which cancel in pairs; only the last frame was compared | an unknown key that moves and another that moves back |
| "the flags" | grepped the Makefile's text | `-Werror` only in a comment (36 of 81 compile commands lack it) |
| the Norm | counted errors; a silent norminette counts none | a norminette that prints nothing (0 of 94 files) |
| the allowed-function list | libft.a was not scanned | a `strdup` inside libft |
| "a 300x300 map costs N ms" (×2), "60 frames in N ms" | a run that failed was timed as a fast one | the big map refused by the parser |
| "arguments [...] are handled" (×12) | exit 0 counted as handled | `main` exiting 0 on a wrong argument count |
| "no frame is drawn after ESC" | zero frames passed | a program that exits before drawing |
| the spawn-face checks (×8), "F and C repaint the same areas" | two empty readings are equal | both frame readers printing nothing |
| `c3_rej_args` | `^Error` on any line | a line printed before `Error` |
| "the minimap scrolls" | an empty reading is "not the door colour" | a minimap pinned to the spawn |
| "space twice closes the door" | a key that does nothing also "returns" | (made consistent with the round-trip checks) |
| "a space diagonally is fine…" | only the refused half was tested | a validator that seals diagonals too |
| "a full 360° mouse turn" | could not fail (a note on mismatch); and 166 × 100 px is 6.225 rad, not 2π | right-then-back now must be pixel-exact: an asymmetric turn |
| the `$(NAME)` rule | not checked at all | the rule removed |

Six checks were added (two allocation-failure checks, the `$(NAME)` rule, the
accepted diagonal space, and the two door checks split into "shut stops" and
"open admits"): **362 → 368**.

### Second-opinion audit — checks a planted defect passed (2026-10-12)

The 2026-10-07/08 Codex audit planted defects the suite did not catch; this
pass fixed the checks and re-planted each defect to see it fail
(`cube3D_audit.md` has the program-side findings).

| check | why it could not fail | planted defect it now catches |
|---|---|---|
| `./tester/run.sh --bonus` | the headless binaries are built by mandatory section 00, which a bonus-only run skips: 14 passed, 74 failed on nothing | (the mode now builds them: 90 / 0) |
| "mouse-look agrees with the arrow keys" | a mismatch was a note followed by ok | a mouse that turns the wrong way |
| "a motion event larger than a quarter-window is ignored" | same note-then-ok | a missing stale-event guard |
| "the frame is redrawn continuously" | counted snapshot files, which the stub writes every tick | a program that draws once (`blits=` from `MLX_REPORT` now) |
| "a wall 2000 cells away is drawn…" | the spawn faced the wall half a cell away (every ray 0.5) | — (the far-wall case is now actually reached) |
| `c3_rej` (every refusal check) | merged stdout into stderr; any exit 1..123 passed; a lone `Error` passed | `Error` on stdout, exit 2, `Error` with no message |
| PARITY (bonus refuses `maps/bad/*`) | every file stopped at the missing `DO` before its map was read | (the files get `DO`/`OD` first and now fail on their real defect) |
| minimap "marker stays near the centre" | measured only x on a northward walk | a marker that tracks the map vertically |

Also: the unknown-key mash excludes `Z`/`Q`, now aliases of `W`/`A`
(515 → 513 keycodes). The count stays 368.

Still open: `tools/x11_probe.c` checks only the final size of a
shrink-and-regrow (a refused shrink repaints nothing and passes), and the flat
stub cannot see texel mirroring or multi-door layering — the 2026-10-12 audit
checked both on a real X server instead.

## Six fixtures that lied

Every one of these produced a **confident red line against correct code**. They
are recorded because the pattern is the point: in a project whose only output
is pixels, a badly chosen fixture is indistinguishable from a bug.

**1. `nm -u --defined-only=no` is not a legal flag combination.** nm printed its
usage to stderr, the redirection swallowed it, the symbol list came back empty,
and the check reported *"the binary imports no function outside the subject's
list"* — green, and measuring nothing. It now fails on an empty measurement,
and the scope moved from the linked binary (which carries X11's `mmap`,
`getenv` and `gethostname`) to the project's own objects.

**2. A flat wall renders at constant height — that is what perpendicular
distance is *for*.** The first perspective check used an empty room, where
every ray of a 66° field of view lands on the wall ahead, and reported *"every
wall strip is the same height — there is no perspective"* against a perfect
implementation. A pillar three cells ahead fixes it. **One cell ahead does
not**: the rays spread only 0.33 cells per cell of depth, so a near pillar
fills the screen and the fixture degenerates back into the flat wall.

**3. Strafing is invisible under flat-colour textures.** A and D slide along a
wall that stays exactly as far away, so every strip keeps its height — and the
only thing a lateral move alters, which texture column is sampled, is
invisible by construction under the stub. Five red lines against a correct
strafe. The pillar fixes this one too: moving sideways changes *which columns*
see the pillar.

**4. `printf '%s,%.0s' 119 $(seq 1 50)` produces `119,2,4,6,…`.** printf reuses
the format until the arguments run out, and that format has *two* conversions,
so it eats the arguments in pairs and prints the seq numbers. Four checks were
replaying keycodes 2, 4 and 6 and passing on them. `c3_repeat` now uses a
format with one conversion and the keycode as a literal.

**5. "No floor or ceiling pixels" does not mean "inside a wall".** A player
resting against one wall of a one-cell-tall corridor has the opposite wall
filling the view, and the ceiling count is legitimately zero. The heuristic
cannot separate *inside* from *pressed up against*, and it failed twice before
being replaced — once by a timeout (a player outside the grid casts rays that
never terminate, so the observable consequence is a **hang**) and once by
counting distinct frames.

**6. Aim at the feature, not next to it.** The door fixture put the `D` at
column 3 and the `N` at column 4; `toggle_door` targets the cell one unit along
the facing direction, so the key correctly did nothing and every door check
reported a working door as broken. The same class of mistake, twice more: two
steps was not close enough for the toggle to reach (it takes five), and the
collision fixture spawned the player in a corner where *both* diagonal
components are legitimately blocked.

The shape is always the same. **A measurement that is wrong in a way you did
not anticipate looks exactly like a finding.** The only defence that worked was
to stop at every red line and ask *"is the program wrong, or is my fixture?"* —
and the answer was the fixture eleven times out of twelve.

---

## Validating the detectors

A green column proves nothing unless the same code can go red.

The allowed-function scan is run against a probe object that calls `strdup` and
`system`, **inside the suite**, and must name both. That check exists because
of failure 1 above: before it, the scan was passing on an empty list.

```
  ✓ the symbol scan detects strdup and system in a probe object (it can say no)
```

The same discipline elsewhere: section 20's closure checks each name the exact
cell that breaks the seal; the colour parser is shown seventeen bad formats
**and four good ones**; section 40's round trips are paired with "A and D go
opposite ways", so a movement that did nothing could not pass; bonus 40's
sliding check is paired with a control that walks straight into the same wall
and must come to rest.

---

## What this suite cannot check

Named rather than silently skipped, because a check whose title claims more
than its body tests converts an unknown into a false green.

- ***"Hide all or part of the window ... minimize and maximize it back"*** is
  now driven for real by section 90, which destroys the window's pixels and
  asks for them back, on both binaries. Two things a script still cannot
  reproduce: a window manager's own iconify path, and a compositor that keeps a
  stale thumbnail of its own. The **mechanism** is still checked alongside it —
  the frame is redrawn by a loop hook, continuously (5 frames from a 5-tick
  loop) and **identically** when nothing moves, so the view does not drift on
  its own.
- ***"Roll your arm or your face on the keyboard"*** is approximated by 513
  unknown keycodes (and the handled ones in sections 40 and 90). A physical keyboard also produces key-repeat and modifier
  combinations this cannot.
- ***"Was the display smooth?"*** is a human judgement. What is measured is the
  per-frame time under the stub, which has no X round-trip — an upper bound on
  the project's own cost, not on what the grader will see.
- **The open door's transparency, as drawn.** This build draws an open door as
  a semi-transparent overlay keyed on `DOOR_ALPHA`; the stub's flat fill never
  matches that key, so the see-through is not observable on screen. The asset it
  depends on is checked directly (key pixels present, no `None`, a visible
  frame), and so are the texture swap, the ray termination and the passability.
- **`toggle_door`'s `in_player_cell` guard.** Its trigger needs the player near
  a cell corner on a diagonal heading, which a scripted key replay cannot reach
  reliably. What is checked is that no sequence of moving and toggling crashes,
  hangs, or makes an invalid access.
- **The bonus score.** The sheet's 0–5 is a human reading the subject's list.
  The suite reports which bonuses work; it does not grade them.

---

## See also

- [`deep_dive/Testing_A_Renderer_Deep_Dive.md`](deep_dive/Testing_A_Renderer_Deep_Dive.md)
  — why a second implementation is the only usable oracle for a picture, what
  the flat-colour stub buys and costs, and the twelve fixtures that lied
- [`../visualizer/README.md`](../visualizer/README.md) — the same arithmetic,
  drawn
- [`../README.md`](../README.md) — the project itself
