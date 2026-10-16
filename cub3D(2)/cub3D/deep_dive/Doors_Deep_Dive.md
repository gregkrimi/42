# Doors (Bonus) — Deep Dive

How cub3D's doors work: the map representation, opening/closing the one ahead of
you, and the interesting part — rendering an **open** door as a *see-through*
doorway (you see the room beyond) via transparent-wall raycasting. Code:
`doors_bonus.c`, `raycast_bonus.c`, `draw_bonus.c`, `door_bonus.c`.

---

## Part 1: A Door Is a Map Cell with Two States

The bonus extends the scene format with one map character and two texture elements:

```
   D                       a door cell (closed in the file)
   DO ./textures/door.xpm        closed-door texture
   OD ./textures/door_open.xpm   open-door frame (with a transparent passage)
```

Internally a door cell is `'D'` (closed) or `'d'` (open). Opening just rewrites the
character; nothing else moves. For validation a door plays **both** roles: as a
*neighbour* of floor it seals like a wall (it is closed when the map is read), but
as a *cell* it must itself be enclosed like floor, because the player can open it.
Part 3 is why that second half matters — getting it wrong was a segfault.

---

## Part 2: Collision — Closed Blocks, Open Passes

`is_wall` is the single source of truth for "does this cell block?", used by both the
DDA (rendering) and `move_player` (collision):

```c
int is_wall(t_game *g, int mapx, int mapy) {
    /* out of bounds → blocks */
    char c = g->map.grid[mapy][mapx];
    return (c != CH_EMPTY && c != CH_DOOR_OPEN);  // ONLY '0' and 'd' pass
}
```

So a closed door stops rays and the player; an open door is walkable floor and rays
pass straight through it.

### Whitelist what passes, not what blocks

Note the shape of that return. The tempting way to write it is to list the blockers:

```c
return (c == CH_WALL || c == CH_DOOR);   /* WRONG — and subtly so */
```

Both versions agree on `1`, `D`, `0` and `d`. They disagree on the fifth legal map
character: **a space**. The blocker-list version says a space does *not* block, and
spaces are legal map content.

In the mandatory build that never mattered, because `validate_map` rejects any map
where a walkable `0` touches a space — so the player could never reach one. The
bonus broke that reasoning by adding a character the validator did not check the
neighbours of. `check_cell` only ran the "must be sealed" test for `0` and player
cells; a `D` cell was exempt. So this map passed validation (it no longer does —
see Part 3):

```
   11111
   10ED       <- door at column 3, space at column 4
   11111
```

and the moment the player opens that door, the escape route is complete: `d` is
passable, and with the blocker-list `is_wall` the space is passable too. The player
walks straight out of the sealed map into the void. Verified before the fix:

```
after toggle_door, row 1 = "100d "
after walking forward: player (4.92,1.50) -> cell (4,1)
RESULT: player is standing ON A SPACE cell (outside the walls)
```

Whitelisting the two passable characters closes this off *by construction*: any
character the code does not explicitly know how to walk on blocks. It also puts the
bonus back in step with the mandatory build, whose `is_wall` was always written as
`c != CH_EMPTY` — a whitelist of one.

**The transferable lesson:** for a safety check, enumerate the safe cases and deny
everything else. A list of dangerous cases silently grows stale the moment someone
adds a new case — which is exactly what adding doors did here.

| Cell | Char | Blocks ray / player? | Rendered as |
|---|---|---|---|
| wall | `1` | ✅ blocks | NO/SO/WE/EA texture |
| floor | `0` | ❌ passable | (background) |
| closed door | `D` | ✅ blocks (seals its neighbours) | door texture |
| open door | `d` | ❌ passable | see-through frame over wall behind |

---

## Part 3: Validation — a Door Must Be Enclosed Like Floor

The whitelist in Part 2 fixed *movement*. It did not fix the premise underneath, and
that premise was still in the validator: **"a door is solid, so it needs no neighbour
check."** A door is solid only while it is closed, and the map is only ever
validated with every door closed. The state the validator never sees — open — is
exactly the state in which a door is floor.

The 2026-09-28 audit put the door where the Part 2 example could not: on the **edge**.

```
   111D111        row -1  (does not exist)
   100N001        row  0  <- the door is here, in the outer wall
   1111111
```

This was accepted. Facing north, `E` opens it, and on the next frame:

```
   DDA from the player, straight up:
     row 1  '0'   passable, keep stepping
     row 0  'd'   passable (an open door), keep stepping
     row -1       is_wall(): out of range -> "hit"      (is_wall IS bounds-checked)
   cast_column -> draw_column -> pick_texture(r):
     is_door(grid[r->mapy][r->mapx])  ==  grid[-1][3]   <- NOT bounds-checked
```

`pick_texture` peeks at the hit cell to decide whether to use the door texture, and
it is the one grid read in the renderer that trusts its coordinates. `grid[-1]` is
the malloc header before the row array, reinterpreted as a pointer: **SIGSEGV** on
the real binary, under real MiniLibX, from a real X key event. Each edge fails
through a different read — `grid[-1]`, `grid[height]` (the NULL terminator),
`row[-1]`, and past a row's `'\0'` — but all four come from the same exemption.

The fix is one condition in `check_cell` — a door is checked exactly like a `0`:

```c
if ((c == CH_EMPTY || c == CH_DOOR || is_player(c))
    && (leaky(map, i - 1, j) || leaky(map, i + 1, j)
        || leaky(map, i, j - 1) || leaky(map, i, j + 1)))
    return (-1);
```

and it restores an invariant the renderer silently depended on:

```
   every cell a ray can pass through (0, player, door in either state) has four
   in-range, non-space neighbours
   + a ray only ever steps to an orthogonal neighbour
   => the DDA can only stop on a real cell, so pick_texture's read is always in range
```

That invariant is now written above `pick_texture`, so the next change to the
validator knows what it would break. Doors set in a wall run still work — all seven
in the shipped bonus maps pass unchanged — because a closed door next to floor still
counts as sealing it.

**The transferable lesson, one level up from Part 2's:** a rule validated in one
state must hold in every state the program can reach. Part 2's whitelist enumerated
the safe *cells*; this fix had to enumerate the safe *states* of a cell.

---

## Part 4: Toggling the Door Ahead

`toggle_door` (on `SPACE`/`E`) acts on the cell **one unit ahead** along the facing
direction (`dir` is unit length, so `pos + dir` lands in the next cell):

```c
void toggle_door(t_game *g) {
    int tx = (int)(g->player.posx + g->player.dirx);
    int ty = (int)(g->player.posy + g->player.diry);
    /* bounds check… */
    if      (g->map.grid[ty][tx] == CH_DOOR)      g->map.grid[ty][tx] = CH_DOOR_OPEN;
    else if (g->map.grid[ty][tx] == CH_DOOR_OPEN
             && !in_player_cell(g, tx, ty))        g->map.grid[ty][tx] = CH_DOOR;
}
```

The `in_player_cell` guard refuses to *close* a door on top of the player (you can't
trap yourself in a doorway). Off-map and non-door targets are ignored.

---

## Part 5: Rendering a Closed Door

Trivial: a closed door blocks the DDA like a wall, and `pick_texture` just notices
the hit cell is a door and uses the door texture on every face:

```c
if (is_door(g->map.grid[r->mapy][r->mapx]))   // closed door cell
    return &g->tex[TEX_DOOR];
/* …otherwise the usual NO/SO/WE/EA facing logic… */
```

---

## Part 6: Rendering an Open Door — Transparent-Wall Raycasting

This is the subtle one. An open door is passable, so the ray flows *through* it to
the wall behind — meaning you should **see the next room**. But we still want to draw
an open-door frame so the doorway is visible. That needs two things the basic engine
doesn't do: keep casting past a cell, and draw with transparency.

### 5a. Remember the door, keep going

`is_wall` already lets the ray pass an open door (`'d'` doesn't block), so the DDA
naturally continues to the solid wall behind. We just need to *record* every open
door the ray crossed, nearest first. `run_dda` sets `r->dcount = 0`, then calls
`record_door` on each cell:

```c
void record_door(t_game *g, t_ray *r) {
    if (r->dcount >= DOOR_LAYERS) return;      // list full (16 doors deep)
    /* bounds check… */
    if (g->map.grid[r->mapy][r->mapx] != CH_DOOR_OPEN) return;
    r->dsides[r->dcount] = r->side;
    r->ddists[r->dcount] = (r->side == 0) ? r->sidedistx - r->deltadistx
                                          : r->sidedisty - r->deltadisty;
    r->dcount++;                               // perp distance to its entry face
}
```

So after the march we know: the wall behind (`perpwalldist`) **and** every open door
in front of it (`ddists[0..dcount-1]`, nearest first, all nearer than the wall).

> **Why a list, not just the first door (fixed 2026-10-12).** The first version kept
> only the first open door. Look through an open doorway at a second open door
> behind it, and the far frame was never drawn: the ceiling showed where its lintel
> should be. Keeping every door (up to `DOOR_LAYERS`) and drawing them back to front
> is the painter's algorithm, one column at a time.

```
   eye ─────[ open door 'd' ]──────────[ wall '1' ]──▶
              ddist (near)              perpwalldist (far)
              draw frame here          draw room wall here
```

### 5b. Draw the wall first, then overlay the door

`cast_column` draws the far wall normally, then overlays the door frames on top,
**farthest first**, so each nearer frame is painted over the ones behind it:

```c
draw_column(g, x, &r);              // the room behind, full strip
while (r.dcount > 0)                // last recorded = farthest
{
    r.dcount--;
    r.dside = r.dsides[r.dcount];
    r.ddist = r.ddists[r.dcount];
    draw_door_overlay(g, x, &r);    // this frame, nearer & taller, on top
}
```

### 5c. Transparency via a sentinel color

The open-door texture (`door_open.xpm`) paints its frame/leaves in wood colors and
its **passage** in a single magenta sentinel, `DOOR_ALPHA = 0xFF00FF`. The overlay
draws the door strip (sized from `ddist`) but **skips** sentinel texels, so the wall
already drawn shows through the opening:

```c
int color = tex_pixel(tex, texx, door_texy(tex, &pos, r));
if (color != DOOR_ALPHA)                       // skip the transparent passage
    put_pixel(&g->frame, x, y, color);
```

The strip maths mirror the wall code — literally for the extents: wall and door
both call `set_strip(r, dist)` — then `door_texx` for the column and `door_texy` to
step the rows (see Wall Texturing), using the door's `ddist`/`dside` instead of the
wall's.

```
   open door column, on screen:
   ┌───────────┐  ← door frame is taller (nearer than the wall behind)
   │█  ▒▒▒▒▒  █│     █ = solid frame/leaf (drawn)
   │█  ▒▒▒▒▒  █│     ▒ = sentinel (skipped) → the room behind shows through
   │█  ▒▒▒▒▒  █│
   └───────────┘
```

---

## Part 7: A Note on the "One-Sided Door" Illusion

A door is a **single 1-cell-wide opening**. The overlay is direction-independent (it
draws identically whether you approach from either room — verified by dumping both
views). What *can* look one-sided is alignment: a player spawning on the door's row
sees it dead-ahead, but after walking into the next room and drifting off that row,
the narrow slit falls to the side of the view. The fix is map design (wider or
better-placed doors), not engine code. The open-door texture is left–right symmetric
so it reads as a door from either side and at an angle.

---

## Summary

- A door cell is `'D'` (closed, solid, blocks) or `'d'` (open, passable).
- Validation checks a door like floor: all four neighbours in range and not a space.
  It is closed when the map is read, but open is floor — skipping it accepted a
  door on the outer wall, and opening that door made `pick_texture` read `grid[-1]`.
- `is_wall` passes ONLY `0`/`d` and blocks everything else (a whitelist — listing
  the blockers instead would let a space through); `toggle_door` flips the cell
  ahead, never closing on the player.
- Closed door → door texture as a normal wall.
- Open door → the ray passes to the wall behind (you see the room); `record_door`
  captures it during the DDA, and `draw_door_overlay` paints the frame on top,
  skipping a magenta sentinel so the opening is see-through.

Related: [Raycasting & DDA](Raycasting_DDA_Deep_Dive.md),
[Wall Texturing](Wall_Texturing_Deep_Dive.md),
[Scene Parsing](Scene_Parsing_Deep_Dive.md).
