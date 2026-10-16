# Drawing a raycaster — deep dive

The program already draws something. That is the whole point of it. So what is
a *visualizer* for a renderer even supposed to add?

The answer took a while to find, and it is not "draw the maze again, worse".
It is that the picture the program produces is the **end** of a long chain of
arithmetic, and every interesting question is about a link in the middle:

- Is this map even legal — and if not, *which cell*?
- Where does the player stand, and which way is "north"?
- How wide does a 0.66 camera plane actually reach?
- Why is this wall drawn with the *south* texture when I am facing north?
- Why did that ray stop in that cell?

None of those is answerable by looking at the finished frame. Several are not
answerable by looking at the source either, because they depend on numbers the
scene file does not contain.

---

## Contents

- [The rule: draw what the reader cannot compute](#the-rule-draw-what-the-reader-cannot-compute)
- [The leak marking, which is the most useful thing here](#the-leak-marking-which-is-the-most-useful-thing-here)
- [Making the field of view a shape](#making-the-field-of-view-a-shape)
- [The number that does not vary](#the-number-that-does-not-vary)
- [The face rule, printed as a derivation](#the-face-rule-printed-as-a-derivation)
- [Independence, and a third opinion](#independence-and-a-third-opinion)
- [Two small things that were wrong](#two-small-things-that-were-wrong)
- [What transfers](#what-transfers)

---

## The rule: draw what the reader cannot compute

Every visualizer in this repository is built on one decision, and getting it
right is most of the work: **what is the thing that is true, matters, and is
invisible?**

For a raycaster the candidates sort themselves quickly.

*The maze from above* — the program does not show it, but a `.cub` file already
does, more or less, in plain text. Redrawing it as a grid of block characters
is a small improvement in legibility and nothing more.

*The first-person view* — the program shows exactly this, in colour, with real
textures. A terminal version is strictly worse.

*Which cell each ray ends in; which face that cell presents; how far away it
is; whether any walkable cell touches the void; how wide the fan is* — none of
these appears anywhere, in the file or on screen, and every one of them is the
answer to a question you actually have while debugging.

So four of the five modes draw things that exist nowhere else, and `--view`
exists for one narrow reason: it works over SSH, where a window cannot open at
all. It is honest about being an approximation.

---

## The leak marking, which is the most useful thing here

The subject's map rule is one sentence:

> *"The map must be closed/surrounded by walls, if not the program must return
> an error."*

A correct program prints `Error` and a message. That is exactly what the
subject asks for and it is nearly useless to the person holding a 40×25 map
with one cell wrong.

`--map` marks it:

```
    ████
    █N !
    ████

    1 cell(s) marked ! are open to the void
```

The `!` is a walkable cell with a neighbour that is out of bounds, past the end
of a shorter row, or a space. Four orthogonal neighbours only — a ray cannot
leave through a corner, so diagonals do not count, and marking them would
produce false alarms on every legal staircase-shaped wall.

Two things about this are worth stating.

**The structure carries the finding.** The reader does not parse a sentence and
then go hunting; the answer is at the coordinates their eye is already on. This
is the same design rule as NetPractice's subnet grouping: when the layout *is*
the result, a mistake is noticed rather than read.

**It says why it matters.** The explanatory line under the grid is not padding:

> *a ray that escapes never hits anything, so the DDA loop never terminates and
> the program hangs.*

An unsealed map sounds like a tidiness complaint until you know that. It is the
difference between "the validator is being fussy" and "this is the difference
between a program and an infinite loop", and a student who knows the second
thing will never be tempted to relax the check.

The ragged-row case is the one that catches people, and it is why `leaks`
tests `nx >= len(rows[ny])` separately from `nx >= width`. A row that is merely
*shorter* than its neighbour leaves a hole in the side of the map with nothing
visibly wrong on the line above it.

---

## Making the field of view a shape

`--rays` casts a fan and shades every cell a ray ends on, coloured by the face
it presents.

The camera plane is the least intuitive object in the whole project. It is a
vector perpendicular to the facing direction, and its **length** is the field
of view — not an angle anywhere in the code, just a number, 0.66, that
everybody copies from the same tutorial without ever seeing what it does.

Drawn, it is obvious. The fan is as wide as the plane is long. Set it to 0.3
and the walls loom; set it to 1.2 and the room goes fish-eyed. The mode prints
the equivalent angle (`about 67 degrees`) next to the number so the two are
tied together once and for all.

It also answers a question that comes up constantly while writing test
fixtures: *does the player standing here actually see that wall?* Three of the
tester's fixture mistakes — an empty room with no depth in it, a pillar so
close it filled the screen, a door one column out of reach — would have been
caught in seconds by looking at this picture first. That is not a hypothetical;
it is what the mode ended up being used for.

---

## The number that does not vary

```
    col    face  distance   rows
    0      SO    1.5000     120..600
    640    SO    1.5000     120..600
    1120   SO    1.5000     120..600
```

The first time this output appeared it looked broken. Every column the same
distance, every strip the same height — surely a raycaster that returns one
number for the whole screen has failed?

It has not. The player is facing a flat wall square-on, and the **perpendicular
distance** to a flat wall is the same from every column by definition. That is
the entire purpose of taking the perpendicular rather than the ray's own
length: the euclidean distance to the corners of the view *is* longer, and
projecting with it bows the wall outward into the fisheye.

So the constant column is not the absence of a computation. It is the visible
evidence that the fisheye correction is present — and a renderer that got this
wrong would show a *curve* here, longest at the edges, which is immediately
recognisable in a table of numbers and nearly invisible in a screenshot.

This is a case where the least dramatic output is the most informative one, and
the README says so explicitly, because the natural reaction is to assume a bug.

---

## The face rule, printed as a derivation

`--dda` ends with this:

> WHY THAT FACE. The ray crossed a horizontal grid line, so it struck a
> north/south-facing surface; travelling north (−y) along that axis means
> arriving at the SO face.

Not "face: SO". The reasoning.

The face rule is the requirement the evaluation sheet names, and it is the one
most cub3Ds get subtly wrong, because it is **inverted from the direction of
travel**:

| ray travels | crosses | you are looking at |
|---|---|---|
| east (+x) | a vertical line | the wall's **west** face |
| west (−x) | a vertical line | the wall's **east** face |
| south (+y) | a horizontal line | the wall's **north** face |
| north (−y) | a horizontal line | the wall's **south** face |

Walking north you see the **south** side of the wall ahead. Obvious once said,
easy to write backwards, and a version with two faces swapped renders a maze
that looks entirely fine — the textures are all present, the perspective is
right, the walls are solid. You would have to know which wall you were facing
and remember which texture belonged to it.

Printing the derivation rather than the answer means a reader can check the
**rule**, not just compare two programs that might both be wrong. That matters
here more than usual, because the tester's oracle is a second implementation of
this same rule: if I had misunderstood it, both would be confidently,
identically wrong, and 1280 columns of agreement would prove nothing. A written
derivation is the only part of the chain a human can audit.

### The infinity that looks like a crash

```
    step  cell      crossed sideDistX    sideDistY
    1     ( 4, 1)   y-line  inf          1.50000
```

`sideDistX = inf` is the ray travelling straight up: with `rayDirX = 0` the
distance to the next vertical grid line is infinite, so `1.0 / rayDirX` is
infinity and the march is all y-steps.

It is correct, it is alarming the first time, and it is printed rather than
hidden because the alternative — quietly substituting a large finite number —
would be a lie about what the arithmetic does. The comparison `sideDistX <
sideDistY` is false forever, which is exactly the right behaviour for a
vertical ray. (In the C the same situation can produce `0 * inf = NaN` if the
player sits exactly on a grid line; `NaN < NaN` is also false, so the DDA still
steps y, and still correctly.)

---

## Independence, and a third opinion

`cubview.py` shares no code with the project and none with the tester. It
parses the scene itself, walks its own DDA, computes its own faces.

The first half of the reason is the standard one: **a picture generated from
the implementation agrees with the implementation, including where the
implementation is wrong.** A drawing that asked the program what it computed
could not show you a mistake; it would show you the mistake, beautifully
rendered, and you would nod.

The second half is specific to this project. The tester already contains a
second raycaster (`lib/expect.py`), so the visualizer is a **third**. Three
independent implementations of the same specification, written at different
times, expected to agree — and if they ever do not, one of them has a bug and
finding out which is worth doing.

Sharing the DDA between the visualizer and the oracle would have saved perhaps
sixty lines and destroyed that property. It was not close.

---

## Two small things that were wrong

**`--no-color` worked everywhere except the map.** The glyph table was built at
module level:

```python
GLYPH = {'1': (paint('█', C_DIM), ...)}
```

`paint` reads `USE_COLOR`, and the table is built at *import* time — before
`--no-color` has been parsed. So the flag suppressed every heading and every
message and left escape codes in the grid itself, which is the one part anybody
would actually pipe to a file. Making it a function fixed it.

The general shape: **anything that captures a setting at import time cannot be
configured at run time.** Easy to write, invisible until someone uses the flag
for its intended purpose.

**A door is drawn with its own texture from every side.** The face rule gives
one of NO/SO/WE/EA, but a door is not a wall face — it has a single texture
regardless of which side the ray hits. `cast` overrides the face to `DO` when
the cell it stopped in holds a `D`, and without that the `--rays` tally reports
doors as whichever wall face they happen to present, which is a category error
in a picture whose whole job is to say what will be drawn.

---

## What transfers

**Draw what is true, matters, and is invisible.** The finished frame is
visible; the chain of arithmetic behind it is not. Four of the five modes draw
links in that chain, and the fifth is honest about being a fallback for when no
window can open.

**Let the structure carry the finding.** A marked cell in a grid is found
instantly; the same fact as a coordinate in a sentence has to be hunted down.

**Say why it matters, not just what it is.** "This cell is open to the void" is
a rule. "A ray that escapes never terminates, so the program hangs" is a
reason, and a reader who has the reason will never be tempted to weaken the
check.

**Print the derivation when the rule is the hard part.** For anything inverted,
counter-intuitive, or easy to write backwards, the answer is worth less than
the reasoning — especially when a second implementation elsewhere depends on
the same understanding being right.

**Independence is worth more than sixty shared lines.** Three implementations
that agree are evidence. One implementation quoted three times is not.

---

## See also

- [`../README.md`](../README.md) — the five modes and how to run them
- [`../../tester/README.md`](../../tester/README.md) — the suite, and the
  second raycaster it checks against
- [`../../tester/deep_dive/Testing_A_Renderer_Deep_Dive.md`](../../tester/deep_dive/Testing_A_Renderer_Deep_Dive.md)
  — the oracle problem, and six fixtures that lied
- [`../../deep_dive/Raycasting_DDA_Deep_Dive.md`](../../deep_dive/Raycasting_DDA_Deep_Dive.md)
  — the algorithm itself
- [`../../README.md`](../../README.md) — the project
