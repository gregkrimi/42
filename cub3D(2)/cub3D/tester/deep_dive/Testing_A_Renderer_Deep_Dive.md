# Testing a renderer — deep dive

cub3D prints nothing. It opens a window, casts 1280 rays, paints them, and
waits for a key. A correct run and a subtly broken run produce the same exit
status, the same empty stdout, the same silence.

So how do you test it?

The honest answer took this audit three false starts, and the thing that
finally worked is the same thing that worked for minishell and NetPractice, in
a third disguise: **find a second source of truth, and compare.** What is
specific to a renderer is how much work it takes to get to a place where a
comparison is even possible — and how many ways a *badly chosen comparison*
can produce a confident, detailed, entirely wrong accusation.

---

## Contents

- [What is actually being claimed](#what-is-actually-being-claimed)
- [Getting to a place where comparison is possible](#getting-to-a-place-where-comparison-is-possible)
- [The flat-colour trick](#the-flat-colour-trick)
- [The second raycaster](#the-second-raycaster)
- [The face rule](#the-face-rule)
- [What the oracle refuses to know](#what-the-oracle-refuses-to-know)
- [Fifteen fixtures that lied](#fifteen-fixtures-that-lied)
- [The defect, and why the validator could not see it](#the-defect-and-why-the-validator-could-not-see-it)
- [Measuring a claim valgrind cannot see](#measuring-a-claim-valgrind-cannot-see)
- [Leaving the stub, once](#leaving-the-stub-once)
- [What transfers](#what-transfers)

---

## What is actually being claimed

Before writing a check it is worth being precise about what a correct cub3D
asserts. The evaluation sheet's "Walls" block is the sharp end:

> *"The wall's texture vary depending on which compass point the wall is facing
> (north, south, east, west). Check that the textures on the walls and
> perspective are visible and correct."*

Unpack "correct" and there are exactly three claims, and they are all
arithmetic:

1. For each screen column, the ray hits **that** cell and not another one.
2. The wall it hits presents **that** compass face to the player.
3. The strip is drawn **that** tall, at **that** place on the screen.

All three are decidable. None is visible in the program's output in any form a
script can read — and the third one is the only one a human can even
approximate by eye, which is why (1) and (2) are where cub3Ds quietly ship
broken.

Being explicit about this rules out a whole family of tempting checks. "Does
the frame look like a maze" is not one of the claims. "Are there walls in it"
is not one. Those pass on a program that computes the wrong cell, the wrong
face and the wrong height, as long as it does so consistently.

---

## Getting to a place where comparison is possible

There is no X server here, and even with one, a real MiniLibX makes the
program untestable in three separate ways:

- **`mlx_loop` never returns.** The program's own teardown is unreachable, so
  a leak in the exit path cannot be measured — the process is killed before it
  gets there.
- **Nothing can be replayed.** A key press is a human pressing a key.
- **Pixels go into X's shared memory.** A write past the end of an image
  corrupts someone else's memory silently. valgrind sees nothing.

`tools/mlx_stub.c` — shared with fdf, fract'ol and so_long — replaces all of
it. The project's sources link against it **unchanged**; nothing in `srcs/`
knows the difference. The frame buffer becomes a `malloc`'d array, `mlx_loop`
becomes a scripted replay that fires the destroy hook at the end, and
`MLX_SNAP` dumps a PPM per frame boundary.

That last one is what makes *"each key press must render a visible result on
the window"* a `cmp` instead of a conversation.

### Two things the stub was missing

cub3D's bonus binary **would not link against it**: no `mlx_mouse_hide`, no
`mlx_mouse_move`. So the mouse-look bonus was outside the harness entirely —
not badly tested, *untestable*.

Adding them was easy; the interesting part was making the warp **observable**.
An FPS mouse-look hides the cursor and warps it back to the window centre after
every motion, and that recentring is not decoration: without it the cursor
reaches the window edge and turning stalls. So the stub counts warps and
reports them, and the suite asserts the count.

The other addition is an `m<x>:<y>` item in `MLX_EVENTS`, firing an X11
MotionNotify (event 6). Mouse-look is driven entirely by motion events, and a
harness that could only replay keys and buttons could not reach the feature at
all.

---

## The flat-colour trick

The stub does not decode XPM files. It reads the real width and height out of
the values line — projects lay out their sampling from those numbers, and a
stub that guessed 32×32 would hide a real mismatch — and then fills the image
with **one flat colour hashed from the file's path**.

This looks like a shortcut and is the single most valuable thing in the
harness.

Because each of the four wall textures is its own unmistakable colour, the
question *"which compass face is drawn in screen column 640"* stops being an
aesthetic judgement and becomes a lookup:

```python
tint = 0x111111
for byte in path.encode():
    tint = (tint * 31 + byte) & 0xFFFFFFFF
tint = (tint & 0xFFFFFF) | 0x010101
```

`lib/frame.py` reproduces that hash from the paths in the `.cub` and reads the
face straight off the pixel. The final `| 0x010101` matters more than it looks:
it stops a texture ever being pure black, which is also what `tex_pixel`
returns for an out-of-range read — so a strip drawn from a bad texture
coordinate can never be mistaken for a real one.

**Decoding XPM properly would give prettier frames and weaker tests.**

It costs something, and the cost has to be named rather than tested around:
anything whose only visible effect is *within* a texture is invisible. Two of
those turned up, and both are recorded as limitations rather than faked:

- **the open door's transparency**, which is keyed on a magenta alpha value the
  flat fill never produces;
- **lateral movement against a flat wall**, which changes only which texture
  column is sampled.

The second one cost five false failures before it was understood. More on that
[below](#fifteen-fixtures-that-lied).

There is a third cost, and it only showed once the assets changed: **the stub
cannot see the textures at all.** Its colour is a hash of the path, so "change
a texture path and the render changes" is guaranteed under the stub — even when
the old and new files hold the *same image*. The grader's version of that test
uses the real files. When the textures were swapped for Wolfenstein's
(2026-10-06), a first draft had `east.xpm` and `brick.xpm` both red brick; the
suite stayed green. The answer was not to make the stub decode XPM — that would
cost the flat-colour lookup — but to read the **assets** separately:
`lib/xpm.py` decodes the shipped files and checks that every pair differs, that
each graded map shows four different face images, that nothing uses an XPM
`None` pixel, and that the open door has real see-through key pixels. A harness
that measures the program and a check that measures the data are different
instruments; this one needed both.

---

## The second raycaster

With frames readable, the question becomes: *readable against what?*

Three answers are available and two are worthless.

**Read the project's own numbers back.** A tautology. A tester that asks the
program what it computed and asserts that the picture matches will agree with
the program, including everywhere the program is wrong.

**Compare against a stored golden frame.** Slightly better, and still
circular: the golden frame was produced by this program. It detects a
*regression* and can never detect an *original* error. Worse, it would have
locked in the blank-line defect this audit found.

**Write a second implementation.** `lib/expect.py` computes, from the scene
file and from the DDA algorithm, what every column should show. It shares no
code with the project. When the two agree on 1280 columns, they agree because
they are both right, not because one was copied from the other.

The result:

```
✓ all 1280 columns draw the face the oracle predicts
✓ every wall strip starts and ends where the oracle says (worst: 0 rows)
```

Zero rows of disagreement across the whole screen, on a comparison the check
was willing to allow one row of slack for.

---

## The face rule

This is the requirement the sheet asks about by name, and it is worth spelling
out because it is the one that is wrong in most cub3Ds.

The DDA remembers which axis it last stepped along: `side == 0` for a vertical
grid line, `side == 1` for a horizontal one. That tells you the **orientation**
of the surface — vertical grid line means an east- or west-facing wall. It does
not tell you **which** of the two.

For that you need the direction of travel, and the relationship is inverted:

| ray travels | crosses | you are looking at |
|---|---|---|
| east (+x) | a vertical line | the wall's **west** face |
| west (−x) | a vertical line | the wall's **east** face |
| south (+y) | a horizontal line | the wall's **north** face |
| north (−y) | a horizontal line | the wall's **south** face |

Walking north, you see the **south** side of the wall in front of you. Obvious
once said, and easy to write backwards — and a version with two faces swapped
renders a maze that looks completely fine. The textures are all there, the
perspective is right, the walls are solid. You would have to know which wall
you were facing and remember which texture that was.

So the suite states it three ways: as a summary per spawn direction, as a
single named check (*"looking north, the wall straight ahead shows its SOUTH
face"*), and as 1280 independent column comparisons. And the visualizer's
`--dda` mode prints the derivation for one ray so a reader can check the rule
itself rather than trusting either implementation.

---

## What the oracle refuses to know

An oracle that knows too much stops being independent. Three numbers are read
out of the project and handed to `expect.py`: `WIN_W`, `WIN_H`, and the
camera-plane length.

The reason is a line the subject does not contain. Nowhere does it say a cub3D
window is 1280×720, and nowhere does it fix the field of view — 0.66 is a
convention from a well-known tutorial, not a requirement. An oracle with those
values baked in would be testing **a preference**, would fail against a
perfectly valid 800×600 cub3D, and would have to be edited whenever the author
changed their mind.

Everything the subject *does* specify is derived from scratch: the ray
direction, the DDA, the perpendicular distance, the projection, the face rule.

The same reasoning, inverted, governs the keycodes. Those are **copied**, not
read from `includes/cub3d.h`, because the subject *does* specify them — "the
left and right arrow keys", "the W, A, S and D keys" — and a tester that read
the project's own constants could not notice a keymap that no longer matches
what the subject asks for. It would press whatever the program listens for and
report success.

> Read what the project is free to choose. Copy what the subject fixes.

---

## Fifteen fixtures that lied

The first six produced a confident red line against correct code; the last nine,
found by the audits of 2026-09-28 to 2026-10-06, lied the other way. They are
the real content of this document, because in a project whose only output is
pixels, **a badly chosen fixture is indistinguishable from a bug**.

### 1. A tool failure that looked like a clean bill of health

The allowed-function check ran `nm -u --defined-only=no`, which is not a legal
flag combination. nm printed its usage to stderr, `2>/dev/null` swallowed it,
the symbol list came back empty, the loop over it ran zero times, and the check
reported:

```
✓ the binary imports no function outside the subject's list
```

Green, and measuring nothing at all. This is the fourth instance of this exact
shape in this campaign (valgrind under a wrapper, `command -v` with a broken
PATH, `mawk` lacking `strtonum`, `grep` eating a leading hyphen), and the
defence is now a rule: **an empty measurement is a failure, not a pass.**

Fixing the flag revealed a second problem. `nm -u ./cub3D` lists 72 symbols
including `calloc`, `getenv`, `gethostname`, `lseek`, `mmap` and `munmap` —
every one pulled in by MiniLibX and X11, none of them the project's. Judging
the student on those would be a fabricated failure. The scope moved to the
project's **own object files**, with the symbols they define among themselves
subtracted so a cross-file call is not mistaken for an import. That leaves
nine libc names: `close cos exit floor free malloc open sin write`. All
allowed.

### 2. A correct renderer failing a perspective check

The first perspective fixture was an empty rectangular room. Every ray of a 66°
field of view lands on the wall straight ahead, so the frame showed **one face
at one distance** — and the check *"wall strips take more than one height"*
failed.

It was right to fail, and the program was right too. A flat wall perpendicular
to the view renders at **constant height**, because that is precisely what the
perpendicular distance is *for*. The fixture had no depth in it to measure.

A pillar three cells ahead fixes it: rays down the middle hit it close, rays
either side reach the far wall. **One cell ahead does not** — the rays spread
only about 0.33 cells sideways per cell of depth, so a near pillar fills the
screen and the fixture degenerates back into the flat wall it was meant to
replace. That was the second attempt, and it failed the same way.

### 3. Five failures from an invisible movement

A and D strafe. In an empty room facing a flat wall, they slide along a wall
that stays exactly as far away — every strip keeps its height, and the only
thing that changes is which texture column is sampled, which the flat-colour
stub cannot show. So the suite reported that A and D *"had no visible result"*,
that A-then-D *"did not return"*, and that A and D *"strafe the same way"*.

Five red lines against a strafe that is correct. Under a real MiniLibX a human
would see the texture slide; the measurement was blind, not the program.

The pillar fixes this one too, and for a reason worth noticing: it gives the
frame **structure that survives flat colouring**. Moving sideways changes which
columns see the pillar and which see the far wall, and that is visible in any
renderer at all.

### 4. printf eating its own arguments

```sh
printf '%s,%.0s' 119 $(seq 1 50)     # "119,2,4,6,8,..."
```

printf reuses the format until the arguments run out, and that format has
**two** conversions — so after the first iteration it is printing the seq
numbers, not the keycode. Four checks were replaying keycodes 2, 4 and 6 and
passing on them: *"50 presses of W"* was one press of W and twenty-four presses
of nothing.

It passed, which is why it survived. The checks it broke were of the form "this
must not crash", and replaying garbage keycodes does not crash. It only
surfaced when a door check *needed* six real presses to reach the door and got
one.

### 5. An inference that does not hold

`toggle_door` refuses to close a door the player is standing in, because a
player inside a wall makes every ray start on solid geometry. The obvious way
to check that from outside is to look for the symptom: a frame that is all
wall, with no floor and no ceiling.

That inference is false. A player standing 0.2 cells from an ordinary wall
**also** fills the screen with wall, correctly. The heuristic cannot separate
*inside geometry* from *pressed right up against it*, and it failed twice
before being abandoned.

What replaced it is the actual observable consequence. `is_wall` is what
terminates the DDA; a player outside the grid casts rays that never hit
anything, so the program **hangs**. A timeout is the check, and it is sound
because it tests the consequence rather than a proxy for it.

### 6. Aiming next to the feature

Three separate times, a fixture aimed at something adjacent to the thing being
tested:

- the door was at column 3 and the player at column 4, and `toggle_door` looks
  at the cell one unit along the facing direction — so the key correctly did
  nothing;
- the player was two steps from the door when the toggle needs five;
- the collision fixture spawned the player in a corner, where *both* components
  of a diagonal are legitimately blocked, so "the player sticks" was the right
  answer.

### 7. A name that promised a border

The first lie on this list that was **green against broken code** — the expensive
direction. Bonus section 10 had a check whose fixture was named `door_border`,
whose comment said *"a closed door on the border is fine"*, and whose door was
not on the border:

```
   1111111
   100D001      <- floor on three sides of the D: an interior door
   100N001
   1111111
```

So the suite asserted, in words, a policy it never exercised, and the policy was
wrong: the validator skipped a door's own neighbours, a door on the real edge was
accepted, and opening it made the bonus `pick_texture` read `grid[-1]` — a segfault
on the real binary. A name is a claim about the fixture, and nothing checked the
claim. The replacement puts a door on each of the four edges and asserts each is
refused, and those checks were run against the old tree first to watch them fail.

### 8. A probe too straight to be human

To show the bonus pointer was trapped, a probe dragged it 600 px up in steps of
`(0, −10)`. Once it escaped, once it did not — and the difference was two pixels.
The handler recentres only when `dx != 0`; the probe's start column happened to
equal `mouse_x` in one run and sit 2 px off it in the other. A perfectly vertical
drag is never recentred, so it reports "the pointer escapes" — the opposite of a
person, whose hand always drifts sideways. Rerun with `(+3, −10)` steps, it was
trapped every time before the fix and free after it. **Synthetic input is often
too clean to hit the code path real input takes.**

### 9. A one-pixel sliver counted as a wall

A partner's audit showed that, before the distance floor, walking straight into
a wall made it **vanish**: spawn facing W at `x = 4.5` in a one-row corridor,
press W fifty times, and 50 × 0.07 leaves the player at
`x = 1.0000000000000016`. `WIN_H / 1.6e-15` does not fit in an `int`, and the
conversion is undefined.

The first check written for it asked *"is a wall face drawn in the centre
column?"* — and it was **green on the broken build**. The broken frame still had
a wall-coloured pixel in that column, and one pixel is "a face drawn". The check
now requires the centre strip to span at least 90% of the window height, which a
wall 1e-15 cells away must fill; it is red on the pre-fix tree, green on the
fix. The rule: **assert the size of the thing, not its presence.**

### 10. "No warnings" read from a build that compiled nothing

The fresh-clone check was meant to catch compiler warnings in the first build.
Its first version grepped the output of the *second* `make` — which, now that
the Makefile no longer relinks, prints nothing at all. An empty log contains no
warnings. The check reads the first build's log now. Same shape as number 1:
**an empty measurement is a failure, not a pass.**

### 11. A benchmark on the suite's own map

*"Was the display smooth?"* was answered by timing 60 frames on a 9×7 map:
~9 ms a frame, green. On a 300×300 room the same binary took 264 ms a frame, and
the bonus 507 — `is_wall` called `ft_strlen` on the row at every DDA step, so a
frame cost row length × ray length per column. A 9×7 map has rows of 9 and rays
of at most 9; the cost was there, multiplied by numbers too small to see.

The check now times a 300×300 room too, and compares it with the small map
rather than with a fixed budget, so a slower machine slows both sides. **A
performance check must use the size the user will bring, not the size the
fixture happened to be.**

### 12. A check that deleted its own evidence

"A closed door blocks the player and an open one does not" walked the player
into a door twice — once shut, once opened — and compared the two final frames.
It saved the first as `db_shut.ppm`, then cleared the run's frames with
`rm -f "$T/db"*.ppm` before the second run. The glob matched `db_shut.ppm`.
The comparison therefore always met a missing file, and `cmp` reports a missing
file the same way it reports a difference: the branch that says "the door
blocks" ran every time. With the door **removed from the map**, it still passed.

It was one of a family found the same day by reading the suite's code rather
than its output: disagreement counts over a reader that might print nothing,
"came to rest" over a replay that might deliver no keys, "the frame changed"
over frames that might not exist, an "accepted" scene that might have crashed
after rendering. Every one passes on **no measurement at all**. The fix is a
small helper with three answers instead of two — differ, identical, *missing* —
and the rule that the third is always a failure. **A comparison that cannot
tell "different" from "absent" will report success on an empty run.**

### 13. A clock too coarse to see a relink

"A second make does not relink" compared the binary's modification time before
and after — `stat -c %Y`, whole seconds. Linking cub3D takes a fraction of
one. A Makefile planted to relink on **every** `make` passed this check ten
times out of ten, because both links landed in the same second; the
evaluation sheet's own copy of the check, the one whose failure ends the
defence, had the same hole. `%.9Y` reads nanoseconds and caught the planted
relink ten times out of ten. **Measure at the resolution of the thing you are
looking for**, and when the thing is "nothing happened", ask how small a
something would be.

### 14. A crash that valgrind called clean

Every "leaks nothing" line went through a shared helper that failed only on
valgrind's own error status, 97. A program killed by a signal never gets
there: valgrind hands the signal on and exits 139 for a segfault, 134 for an
abort, 127 when the binary is missing — and in `-q` mode an abort prints
nothing at all. So the check "walking into a corner writes no pixel outside the
image" passed on a run that **segfaulted**, which is the most likely ending of
the very bug it is about. The exit status alone cannot tell a crash from a
deliberate `exit 139` — a shell under test may do exactly that — so the fix is
a declaration: a tester sets the highest status its program can return
(`VG_MAX_RC=1` here), and anything above it fails.

### 15. A difference that was always there

"A closed door blocks the player and an open one does not" walked at a door
twice, shut and opened, and required the two final frames to differ. They
always do: an opened door is drawn with the `OD` texture and a shut one with
`DO`. So an open door that stopped the player like a wall still passed — the
property in the check's name was never what it measured. The fix reads
**where the player is**: turned half a circle, someone who walked through sees
the door behind them (`OD`); someone stopped short sees the wall behind them
(`NO`). **Before trusting "these differ", ask what else differs between the
two runs.**

### The shape

Twelve red lines, eleven of them the fixture's fault and one a real defect. The
only thing that separated them was stopping at every single one and asking
*"is the program wrong, or am I?"* — and then doing the arithmetic by hand:
where is the player, how far does 0.105 cells per press get them, what does a
66° fan reach at three cells.

A suite that trusted its own failures would have filed eleven bugs against
working code, and the twelfth — the real one — would have been lost in the
noise.

---

## The defect, and why the validator could not see it

One real defect, in both builds.

```
1111
1001
1111
        <- an empty line
1111
1N01
1111
```

was accepted. The subject reserves the empty line as an element separator and
names the map as the exception, so this is a misconfiguration and must be an
error.

The interesting part is **why the existing validator could not catch it**.
`validate_map` scans every cell:

```c
while (game->map.grid[i][j])
    ...
```

A zero-length row has no cells, so the inner loop never runs and the row is
stepped straight over — while still counting toward `map.height`. Then
`is_wall` reports every column of that row as a wall, because `j` is past the
row's end.

So the blank line became an invisible, full-width, solid slab. The map split in
two, the half with the player rendered perfectly, and every check the validator
performs passed — because a rule expressed as *"every walkable cell must have
sealed neighbours"* simply has nothing to say about a row with no cells in it.

The fix is a separate pass (`has_inner_gap`) after the trailing-blank trim,
because the property is about the row's *existence*, not about any cell in it.
A row of **spaces** stays legal: spaces are valid map cells standing for void,
and such a row is only void the map already permits anywhere else.

The general lesson: **a per-element rule cannot see an empty element.** Any
validator written as "for each X, check P(X)" is blind to the case where there
are no X.

---

## Measuring a claim valgrind cannot see

The evaluation sheet asks about memory twice, and the second time it asks
something different from the first:

> *"You can use the top or leaks command in another shell to monitor that the
> memory use is stable. The memory used must not increase each time an action
> is made."*

That is **not** a leak. A program can free everything at exit and still
allocate a frame's worth of memory on every key press; the grader watching
`top` sees the number climb, and valgrind's leak report — which looks only at
what is still held when the process ends — says nothing at all. It reports the
same total whether one frame was drawn or a thousand.

The measurement that *can* see it is the total number of allocations:

```
1 frame:      96 allocations
200 frames:   96 allocations
1 key press:  96 allocations
50 key presses: 96 allocations
```

Identical. The render loop and the event handler allocate nothing at all; every
allocation in the program happens during parsing and setup. That is a stronger
statement than "no leak", and it is the one the sheet is actually asking for.

Two other things valgrind cannot see are covered the same way:

- **File descriptors.** A leaked descriptor costs no memory and the leak report
  is silent about it. `--track-fds=yes` and an expected count of exactly three
  is the check, run on four different abort paths.
- **X resources.** An image the project never destroys leaks nothing on the
  heap under the stub, and nothing valgrind can name under the real library
  either — but it is a resource the server holds. The stub counts
  created/destroyed. And **the count itself is asserted**: `images=0/0`
  satisfies "created equals destroyed" while proving nothing, and this campaign
  has been caught by exactly that before.

---

## Leaving the stub, once

Every check above runs against `tools/mlx_stub.c`, which is what lets the suite
run on a machine with no display. The price is that the suite can only see the
events someone taught the stub to send, and three items on cub3D's sheet are
about events nobody can send from inside the program under test:

> *"Hide all or part of the window either by using another window or by using
> the screen's borders, then minimize the windows and maximize it back. In all
> cases, the content of the window must remain consistent."*

For a long time this was handled by checking the **mechanism** instead: cub3D
repaints from `mlx_loop_hook`, continuously and identically when nothing moves,
therefore an expose would repaint consistently. That is a sound argument, and an
argument is not a check. The sibling project made the cost of that distinction
concrete — miniRT passed 319 checks with no `Expose` hook at all, because its
own mechanism argument ("it blits an image, so it must be fine") was wrong in a
way nothing exercised.

So there is now exactly one check that leaves the stub behind.
`tools/x11_resize_check.sh` builds cub3D the ordinary way, against the real
MiniLibX, and `tools/x11_probe` acts as a second X client: it finds the window by
name, fingerprints a 120x120 patch at the image centre, shrinks the window to a
third of each dimension, grows it back, and fingerprints the same patch again.

### Why shrink first

Growing a window is not a test. X11 keeps the existing pixels on a resize and
places them by the window's bit gravity; with the default `NorthWestGravity`
only the **new** margin is undefined. A program that never repaints looks
completely correct everywhere the picture already was.

Shrinking is destructive. The pixels outside the new size are discarded and the
server keeps no copy, so growing back leaves that region undefined unless the
program puts something there itself:

```
  1280x720            426x240                1280x720
 +-------------+      +----+                +----+---------+
 |    wall     |      |wall|      --->      |wall|         |
 |   ######    |      |### |                |### |   ??    |
 |             |      +----+                +----+         |
 +-------------+       ^ everything         |     ??       |
                         else is gone       +--------------+
```

The patch is sampled at the image centre rather than a corner: the centre is
outside the shrunk third (so it really was discarded) and contains wall texture
(so "identical" is a claim about a picture). A corner of a raycast view is
usually flat floor, where two uniform samples matching says nothing.

### Two programs, two reasons to pass

cub3D and miniRT both pass this, and they pass it differently, which is the part
worth keeping:

| | why the content comes back |
|---|---|
| cub3D | `mlx_loop_hook(render_frame)` repaints every frame regardless of events |
| miniRT | an `Expose` hook re-blits the image it already traced |

cub3D never needed an `Expose` handler, and the check confirms that rather than
assuming it. Both binaries are driven — mandatory and bonus — because each has
its own `main` and its own hook registration, and a fix applied to one half only
is the asymmetry the parity rule exists to catch.

### The display is somebody's desktop

On this machine `:1` is Xwayland on the user's live session, not a virtual
framebuffer. Twice the bonus resize check reported *content LOST* for a window
that repaints perfectly: the bonus warps the pointer into its own window at
launch and turns the view on any motion, so a person moving the mouse during the
sweep rotated the view between the two samples. The probe was measuring the
person. It now presses `m` first (`X11_PROBE_KEY=m`), which releases mouse-look;
with pointer moves injected during the probe it reports LOST without the key and
identical with it. **A check that leaves the stub inherits everything else on
the display, including a hand.**

### It is allowed to skip

No `$DISPLAY`, no X11 headers, a window that never appears, or a window manager
that refuses the resize: all of these exit 2 and the tester reports a **skip**.
Not a pass. The whole point of the section listing what this suite cannot check
is that an unknown recorded as green is worse than an absent check, and that
applies to the check that closed two of those unknowns as much as to any other.

---

## What transfers

**The oracle question comes before the code question.** For a renderer the
answer is always "write it again" — there is no bash to diff against, no
`sim.js` in the box. The only thing that makes it affordable is choosing to
reimplement the *specification* (the DDA, the projection, the face rule) and
not the *program* (its window size, its FOV, its file layout).

**Read what the project chooses; copy what the subject fixes.** The window
size is read from the header, so the oracle tests a requirement rather than a
preference. The keycodes are copied, so a keymap that drifted from the subject
would be caught rather than followed.

**A harness that cannot see something must say so, not test around it.** The
flat-colour stub cannot show texture-internal effects. Two features fall into
that gap, and both are named in the output rather than approximated by a check
that would claim more than it measures.

**An empty measurement is a failure.** Zero symbols, zero images, zero
examined rows — every one of those satisfies a naive assertion while measuring
nothing. This is the fourth distinct instance in this campaign and the rule is
now unconditional.

**A per-element rule is blind to an empty element.** "For each X, check P(X)"
says nothing when there are no X, and that is exactly where the one real defect
lived.

**Measure at the resolution of the event.** A whole-second clock cannot see a
link that takes a tenth of one, and a "no change" check built on it passes on
any change fast enough.

**Give the program a chance to fail.** No check in this suite ever made an
allocation fail, so the one real defect found on 2026-10-06 — `get_next_line`
dropping rows when a malloc inside it failed, and the bonus rendering a map
that was not the file's — sat where nothing could reach it. Failing every
allocation in turn, and requiring each run to end in `Error` or in the
unchanged frame, found it in minutes.

**Stop at every red line and ask who is wrong.** Eleven of twelve failures in
this suite were the fixture's fault. A suite that trusted itself would have
filed eleven bugs against working code and buried the real one.

---

## See also

- [`../README.md`](../README.md) — the suite, its sections, and how to run it
- [`../../visualizer/README.md`](../../visualizer/README.md) — the same
  arithmetic, drawn
- [`../../deep_dive/Raycasting_DDA_Deep_Dive.md`](../../deep_dive/Raycasting_DDA_Deep_Dive.md)
  — the algorithm itself
- [`../../README.md`](../../README.md) — the project
