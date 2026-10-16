# Raycasting & the DDA — Deep Dive

The heart of cub3D. This note explains how a flat 2D grid becomes a 3D-looking
view: how one ray per screen column is cast, how the **DDA** (Digital Differential
Analyzer) marches that ray through the grid to find the wall it hits, and why we
use the *perpendicular* distance to size each wall strip. Code: `raycast.c`.

---

## Part 1: The Idea — One Ray Per Column

There is no 3D model in cub3D. The world is a 2D grid of cells, each either a wall
(`1`) or empty (`0`). The 3D illusion is built **column by column**: the screen is
`WIN_W` pixels wide, and for each column `x` we cast a single ray from the player
out into the map until it hits a wall. The closer that wall, the taller we draw the
column's wall strip. That's it — depth is just "how tall do I draw this stripe."

```
   player looks across the map        the screen, one strip per column
   ┌───────────────┐                  ┌──────────────────────────────┐
   │ . . . # . . . │   rays fan out   │        ▓▓▓                    │
   │ . . # # . . . │   ╲ │ ╱          │      ▓▓▓▓▓▓▓                  │
   │ P────────────▶│ ◀──┼──           │    ▓▓▓▓▓▓▓▓▓▓▓                │
   │ . . # # . . . │   ╱ │ ╲          │      ▓▓▓▓▓▓▓                  │
   │ . . . # . . . │                  │        ▓▓▓                    │
   └───────────────┘                  └──────────────────────────────┘
```

So the engine's job per frame is: for `x` in `0..WIN_W`, find the wall distance,
turn it into a strip height, and texture it.

---

## Part 2: The Ray's Direction

The player has a facing direction `dir` and a **camera plane** `plane`, a vector
perpendicular to `dir`. Think of the camera plane as the screen held in front of
the eye: points along it are the columns of the view.

For column `x`, we compute a normalised offset along the plane:

```
   cameraX = 2 * x / WIN_W - 1        // -1 at the left edge, 0 centre, +1 right
   rayDir  = dir + plane * cameraX
```

At `x = WIN_W/2`, `cameraX = 0`, so the ray points straight along `dir`. At the
edges it tilts by `±plane`. The *length* of `plane` (0.66 here) sets the field of
view — longer plane, wider FOV. (See the Camera & Projection deep dive.)

```c
r->camerax = 2.0 * x / WIN_W - 1;
r->raydirx = g->player.dirx + g->player.planex * r->camerax;
r->raydiry = g->player.diry + g->player.planey * r->camerax;
```

---

## Part 3: Why Not Step in Tiny Increments?

A naïve ray-march moves the ray a little bit at a time (`pos += rayDir * 0.01`) and
checks the cell at each step. That works but is wasteful and can *miss* thin walls
or land slightly inside a cell, smearing the texture.

cub3D uses the **DDA** instead: it jumps directly from one grid line to the next.
Because the map is a grid, a ray only changes cells when it crosses a vertical
(`x = integer`) or horizontal (`y = integer`) line. The DDA always advances to the
**nearest** such crossing, so it visits exactly the cells the ray passes through —
no more, no less — and lands precisely on cell boundaries.

```
   ╲  every time the ray crosses a grid line it enters a new cell
   ┌───┬───┬───┬───┐     • = the crossings the DDA jumps between
   │   │   │   │ # │
   ├───┼───┼───•───┤
   │   │   •───┘   │
   ├───•───┼───────┤
   │ P │   │       │
   └───┴───┴───────┘
```

---

## Part 4: DDA Setup

Two quantities drive the march:

- **deltaDist** — how far along the ray you travel to cross one full cell in `x`
  (and separately in `y`). Derived from the ray direction:

  ```c
  r->deltadistx = fabs(1.0 / r->raydirx);
  r->deltadisty = fabs(1.0 / r->raydiry);
  ```

  (A ray nearly parallel to an axis crosses the *other* axis' lines rarely, so its
  delta is large — `1/near-zero`. `fabs` because we track distance, not sign.)

- **sideDist** — the distance from the player to the *first* grid line on each axis.
  Together with the **step** direction (±1 per axis), this is set from where the
  player sits inside their starting cell:

```c
if (r->raydirx < 0) { r->stepx = -1; r->sidedistx = (posx - mapx) * deltadistx; }
else                { r->stepx =  1; r->sidedistx = (mapx + 1.0 - posx) * deltadistx; }
// …same for y…
```

---

## Part 5: The March

Each iteration advances along whichever axis has the **nearer** next grid line,
records which kind of line was crossed (`side`), and stops when the new cell is a
wall:

```c
while (!hit)
{
    if (sidedistx < sidedisty) { sidedistx += deltadistx; mapx += stepx; side = 0; }
    else                       { sidedisty += deltadisty; mapy += stepy; side = 1; }
    if (is_wall(g, mapx, mapy))
        hit = 1;
}
```

```mermaid
flowchart TD
    S["sideDistX, sideDistY from player pos<br/>stepX/Y, deltaDistX/Y"] --> L{sideDistX < sideDistY?}
    L -->|yes| X["sideDistX += deltaDistX<br/>mapX += stepX · side = 0"]
    L -->|no| Y["sideDistY += deltaDistY<br/>mapY += stepY · side = 1"]
    X --> W{is_wall mapX,mapY?}
    Y --> W
    W -->|no| L
    W -->|yes| H["hit! perpDist = sideDist − deltaDist<br/>(of the axis just stepped)"]
```

- `side = 0` → we crossed a vertical line, so we hit a wall facing east/west.
- `side = 1` → we crossed a horizontal line, a wall facing north/south.

`is_wall` treats out-of-bounds, past-a-row's-end, and any non-`0` cell as a wall,
which guarantees the loop always terminates and the player can never escape the
map. (The bonus extends `is_wall` so closed doors block too — see the Doors deep
dive.)

`is_wall` runs on **every step** of every ray, so it must be O(1). It reads the
row's length from `map.row_len`, filled once by the parser. An earlier version
called `ft_strlen` on the row here, which made a frame cost *row length × ray
length* per column: invisible on a 9×7 test map, 4 fps on a 300×300 one.

---

## Part 6: Perpendicular Distance (No Fisheye)

It is tempting to use the ray's true length to the wall. **Don't** — rays at the
screen edges are longer than the centre ray even for a flat wall, which bulges the
wall toward you like a fish-eye lens.

The fix: use the distance measured **along the camera direction**, i.e. the
component perpendicular to the camera plane. Conveniently, the DDA already has it —
it's the `sideDist` of the last step minus one `deltaDist`:

```c
if (r.side == 0) r.perpwalldist = r.sidedistx - r.deltadistx;
else             r.perpwalldist = r.sidedisty - r.deltadisty;
```

```
   true ray length (fisheye)        perpendicular distance (correct)
        wall                              wall
   ─────┬─────┬─────                 ─────┬─────┬─────
        │    ╱                            │     │
        │   ╱  longer at edges            │     │  equal for a flat wall
        │  ╱                              │     │
        P                                 P─────┘
```

Subtracting one delta is exactly the "back up to the cell boundary we just
crossed" correction.

---

## Part 7: From Distance to Strip

A single division turns distance into the on-screen wall height, centred
vertically:

```c
r.lineheight = (int)(WIN_H / r.perpwalldist);
if (r.lineheight < 1)                           // see "both ends" below
    r.lineheight = 1;
r.drawstart  = -r.lineheight / 2 + WIN_H / 2;   // clamped to >= 0
r.drawend    =  r.lineheight / 2 + WIN_H / 2;   // clamped to < WIN_H
```

Close wall → small `perpDist` → tall strip. Far wall → short strip. That inverse
relationship *is* the perspective. The clamps on `drawstart`/`drawend` keep a very
near wall (whose strip is taller than the screen) within the frame buffer.

### Guard this division at BOTH ends

The obvious end is a *near* wall. Guarding only `perpDist <= 0` avoids the
divide-by-zero, but not the overflow just above it:

```
   perpDist = 1e-7   (collision has no margin, so the player can creep this close)
      -> WIN_H / perpDist = 7.2e9  >  INT_MAX (2.1e9)
      -> (int) of an out-of-range double   ->  UNDEFINED BEHAVIOUR
```

So the floor is `perpDist < 1e-6 → 1e-6` (height 7.2e8, which fits) — the same floor
the bonus `set_strip` applies to doors too. With the floor, a wall that close simply fills the
whole column.

This end is not theoretical. Spawn facing W at `x = 4.5` in a one-row corridor and
press W fifty times: 50 × 0.07 lands the player at `x = 1.0000000000000016`, a
distance of 1.6e-15 from the wall. Without the floor the cast produced garbage and
**the wall vanished from the screen**; in the bonus, 500 presses along a longer
corridor reach 5.2e-13 the same way. The tester now walks both straight into a wall
and requires the centre strip to cover at least 90% of the window height (a check
that only asked "is some wall drawn?" passed on the broken build, because a 1-pixel
sliver still counts as drawn).

The easy one to miss is the *far* end, and it is the more dangerous of the two:

```
   perpDist > WIN_H  (a wall more than 720 cells away)
      -> WIN_H / perpDist  is  < 1.0
      -> (int) truncates it to  0
      -> lineheight == 0
```

A zero looks harmless — the strip is just "nothing" — but `draw_column` divides *by*
it to get the texture step:

```
   step  = (double)tex->h / lineheight   ->  64 / 0    ->  +inf
   pos   = (drawstart - WIN_H/2.0 + lineheight/2.0) * step
         = (360 - 360 + 0) * inf         ->  0 * inf   ->  NaN
   texy  = (int)pos                      ->  (int)NaN  ->  UNDEFINED BEHAVIOUR
```

Converting a NaN to `int` is undefined in C. In practice x86 yields `INT_MIN`, which
the `texy < 0` clamp then quietly turns into row 0 — so the picture looks fine and
nothing crashes, which is exactly why this kind of bug survives testing. A sanitizer
finds it immediately:

```
$ cc -fsanitize=undefined,float-cast-overflow ...
srcs/render/draw.c:91: runtime error: -nan is outside the range of
                        representable values of type 'int'
```

Reaching it only needs a map wider than `WIN_H` cells — and the subject requires
parsing *any* map that respects the map rules, so a 1000-wide one is fair game.
Pinning `lineheight` to a minimum of 1 is both the correct picture (a wall that far
away really is one pixel tall) and the thing that keeps every later division finite.

**The transferable lesson:** whenever a division result gets truncated to an integer
and then *divided by* later, ask what happens when the numerator is smaller than the
denominator. The zero it produces is not a harmless zero.

`cast_column` then hands the filled `t_ray` to `draw_column`, covered in the Wall
Texturing deep dive.

---

## Summary

1. Map each screen column to a ray: `dir + plane * cameraX`.
2. DDA-march the ray cell to cell, always to the nearest grid line, until a wall.
3. Take the **perpendicular** distance (no fisheye).
4. `lineHeight = WIN_H / dist`, centred — the whole 3D illusion in one division.
5. Texture and draw the strip.

Related: [Camera & Projection](Camera_And_Projection_Deep_Dive.md),
[Wall Texturing](Wall_Texturing_Deep_Dive.md).
