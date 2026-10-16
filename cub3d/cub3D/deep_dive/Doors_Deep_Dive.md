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
character; nothing else moves. Validation treats `'D'` as **solid** — it seals the
map exactly like a wall, so a door in a wall keeps the map closed (see the Scene
Parsing deep dive).

---

## Part 2: Collision — Closed Blocks, Open Passes

`is_wall` is the single source of truth for "does this cell block?", used by both the
DDA (rendering) and `move_player` (collision):

```c
int is_wall(t_game *g, int mapx, int mapy) {
    /* out of bounds → blocks */
    char c = g->map.grid[mapy][mapx];
    return (c == CH_WALL || c == CH_DOOR);   // '1' or 'D' (closed) block
}                                            // '0' and 'd' (open) are passable
```

So a closed door stops rays and the player; an open door is walkable floor and rays
pass straight through it.

| Cell | Char | Blocks ray / player? | Rendered as |
|---|---|---|---|
| wall | `1` | ✅ blocks | NO/SO/WE/EA texture |
| floor | `0` | ❌ passable | (background) |
| closed door | `D` | ✅ blocks (seals map) | door texture |
| open door | `d` | ❌ passable | see-through frame over wall behind |

---

## Part 3: Toggling the Door Ahead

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

## Part 4: Rendering a Closed Door

Trivial: a closed door blocks the DDA like a wall, and `pick_texture` just notices
the hit cell is a door and uses the door texture on every face:

```c
if (is_door(g->map.grid[r->mapy][r->mapx]))   // closed door cell
    return &g->tex[TEX_DOOR];
/* …otherwise the usual NO/SO/WE/EA facing logic… */
```

---

## Part 5: Rendering an Open Door — Transparent-Wall Raycasting

This is the subtle one. An open door is passable, so the ray flows *through* it to
the wall behind — meaning you should **see the next room**. But we still want to draw
an open-door frame so the doorway is visible. That needs two things the basic engine
doesn't do: keep casting past a cell, and draw with transparency.

### 5a. Remember the door, keep going

`is_wall` already lets the ray pass an open door (`'d'` doesn't block), so the DDA
naturally continues to the solid wall behind. We just need to *record* the first open
door the ray crossed. `run_dda` calls `record_door` on each cell:

```c
void record_door(t_game *g, t_ray *r) {
    if (r->dhit) return;                       // keep only the FIRST one
    /* bounds check… */
    if (g->map.grid[r->mapy][r->mapx] != CH_DOOR_OPEN) return;
    r->dhit  = 1;
    r->dside = r->side;
    r->ddist = (r->side == 0) ? r->sidedistx - r->deltadistx   // perp dist to it
                              : r->sidedisty - r->deltadisty;
}
```

So after the march we know: the wall behind (`perpwalldist`) **and** the open door in
front of it (`ddist`, always nearer).

```
   eye ─────[ open door 'd' ]──────────[ wall '1' ]──▶
              ddist (near)              perpwalldist (far)
              draw frame here          draw room wall here
```

### 5b. Draw the wall first, then overlay the door

`cast_column` draws the far wall normally, then overlays the door frame on top:

```c
draw_column(g, x, &r);            // the room behind, full strip
if (r.dhit)
    draw_door_overlay(g, x, &r);  // the door frame, nearer & taller, on top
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

The strip maths mirror the wall code (`door_strip` for the extents, `door_texx` for
the column, `door_texy` to step the rows — see Wall Texturing), just using the
door's `ddist`/`dside` instead of the wall's.

```
   open door column, on screen:
   ┌───────────┐  ← door frame is taller (nearer than the wall behind)
   │█  ▒▒▒▒▒  █│     █ = solid frame/leaf (drawn)
   │█  ▒▒▒▒▒  █│     ▒ = sentinel (skipped) → the room behind shows through
   │█  ▒▒▒▒▒  █│
   └───────────┘
```

---

## Part 6: A Note on the "One-Sided Door" Illusion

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
- `is_wall` blocks `1`/`D`; `toggle_door` flips the cell ahead, never closing on the
  player.
- Closed door → door texture as a normal wall.
- Open door → the ray passes to the wall behind (you see the room); `record_door`
  captures it during the DDA, and `draw_door_overlay` paints the frame on top,
  skipping a magenta sentinel so the opening is see-through.

Related: [Raycasting & DDA](Raycasting_DDA_Deep_Dive.md),
[Wall Texturing](Wall_Texturing_Deep_Dive.md),
[Scene Parsing](Scene_Parsing_Deep_Dive.md).
