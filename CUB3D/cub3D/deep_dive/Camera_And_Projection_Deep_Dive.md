# Camera & Projection — Deep Dive

How cub3D models "where the player is and which way they look", how that produces
the field of view, and how turning works. Code: `parse_player.c` (spawn → camera)
and `events.c` (`rotate_player`).

---

## Part 1: The Camera Is Three Vectors

The player/camera is described by a position and two 2D vectors:

```c
typedef struct s_player {
    double posx, posy;     // position in map coordinates (float: cell + fraction)
    double dirx, diry;     // unit vector: the direction the player faces
    double planex, planey; // the camera plane, perpendicular to dir
} t_player;
```

- **pos** — `(4.5, 5.5)` means "middle of the cell at column 4, row 5". The integer
  part is the cell, the fraction is where inside it the player stands.
- **dir** — a unit vector pointing where the player looks.
- **plane** — a vector *perpendicular* to `dir`. Picture the screen as a line
  segment floating in front of the eye: `plane` is half of that segment.

```
                 dir
                  ▲
                  │
       plane ◀────P────▶ plane
      (left edge)   (right edge of view)
```

Every column's ray is `dir + plane * cameraX` with `cameraX ∈ [-1, 1]`, so the
view spans from `dir - plane` (left edge) to `dir + plane` (right edge).

---

## Part 2: The Field of View Is the Plane's Length

The ratio `|plane| / |dir|` sets the field of view. With `|dir| = 1`:

```
   FOV = 2 * atan(|plane|)
```

cub3D uses `|plane| = 0.66`, giving `2 * atan(0.66) ≈ 66°` — the comfortable,
classic Wolfenstein FOV. A longer plane widens the view (and exaggerates
perspective); a shorter one zooms in. Keeping `dir` and `plane` perpendicular and
`dir` unit-length keeps the projection consistent.

```
   |plane| small → narrow FOV       |plane| large → wide FOV (fisheye-ish)
        ╲│╱                              ╲   │   ╱
         P                                 ╲ │ ╱
                                            P
```

---

## Part 3: Spawn → Camera

The map contains exactly one of `N`/`S`/`E`/`W`. `find_player` locates it,
`place_player` records the cell centre as the position, and `set_player_dir` sets
`dir` and `plane` from the letter:

```c
game->player.posx = j + 0.5;   // centre of column j
game->player.posy = i + 0.5;   // centre of row i
set_player_dir(&game->player, c);
game->map.grid[i][j] = '0';    // the spawn cell becomes plain floor
```

For each facing, `plane` is `dir` rotated 90° and scaled to 0.66:

| Facing | `dir` | `plane` |
|---|---|---|
| **N** | (0, −1) | (0.66, 0) |
| **S** | (0, 1) | (−0.66, 0) |
| **E** | (1, 0) | (0, 0.66) |
| **W** | (−1, 0) | (0, −0.66) |

Why those signs? Screen `x` grows left→right, and the camera plane must point from
the *left* edge of the view to the right. The pairs above make "column 0 = the
player's left", consistently for every facing. Clearing the spawn cell to `0`
means the raycaster treats it as ordinary floor.

---

## Part 4: Turning — Rotating Both Vectors

Turning rotates **both** `dir` and `plane` by the same angle, with the standard 2D
rotation matrix. Rotating both together keeps them perpendicular, so the FOV stays
constant as you spin:

```c
void rotate_player(t_player *p, double a)
{
    double old_dirx = p->dirx;
    p->dirx = p->dirx * cos(a) - p->diry * sin(a);
    p->diry = old_dirx  * sin(a) + p->diry * cos(a);
    double old_planex = p->planex;
    p->planex = p->planex * cos(a) - p->planey * sin(a);
    p->planey = old_planex * sin(a) + p->planey * cos(a);
}
```

The `old_*` temporaries matter: the new `diry` needs the *old* `dirx`, so we must
stash it before overwriting. `a > 0` turns one way, `a < 0` the other. Arrow keys
call this with `±ROT_SPEED`; the bonus mouse-look calls it with a delta scaled by
`MOUSE_SENS` (see the Mouse-look deep dive).

```
   rotate dir by a:                 plane follows by the same a, so:
       dir'                              dir' ⟂ plane'  still holds
        ▲   a                            → FOV unchanged while turning
         ╲ ↻
          ╲
       ────P────
```

---

## Part 5: Moving — and Sliding Along Walls

Movement adds a scaled vector to the position. Forward/back move along `dir`;
strafing moves perpendicular to it:

```c
W: move(+dir * MOVE_SPEED)        A: move(+(diry,-dirx) * MOVE_SPEED)
S: move(-dir * MOVE_SPEED)        D: move(-(diry,-dirx) * MOVE_SPEED)
```

`move_player` applies the two axes **independently**, each gated by a wall check:

```c
nx = posx + mvx;  ny = posy + mvy;
if (!is_wall(g, (int)nx, (int)posy)) posx = nx;   // x only if x-target is free
if (!is_wall(g, (int)posx, (int)ny)) posy = ny;   // y only if y-target is free
```

Checking each axis separately is what lets the player **slide** along a wall: if
you walk diagonally into a wall, the blocked axis is rejected while the free axis
still moves, instead of stopping dead. This is the mandatory wall-collision
behaviour (also one of the bonus items).

---

## Part 6: How the Camera Feeds the Raycaster

Everything the raycaster needs comes from these vectors:

```
   cameraX = 2*x/WIN_W - 1
   rayDir  = dir + plane * cameraX        ← Part 1
   …DDA…                                  ← Raycasting deep dive
   texX from posx/posy + dist * rayDir    ← Wall Texturing deep dive
```

So the camera model is small — six doubles — but it is the single source of truth
for direction, FOV, turning, and movement.

---

## Summary

- The camera is `pos` + perpendicular vectors `dir` and `plane`.
- `|plane|` sets the FOV (0.66 ≈ 66°).
- Spawn letter → position (cell centre) + the right `dir`/`plane` pair.
- Turning rotates both vectors together (FOV preserved); stash the old component.
- Movement is per-axis with a wall check, giving wall-sliding for free.

Related: [Raycasting & DDA](Raycasting_DDA_Deep_Dive.md),
[Mouse-look](Mouse_Look_Deep_Dive.md).
