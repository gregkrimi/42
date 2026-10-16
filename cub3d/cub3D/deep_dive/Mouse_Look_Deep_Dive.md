# Mouse-look (Bonus) — Deep Dive

Turning the view by moving the mouse — the way an FPS does it. This note explains the
trap of using absolute cursor position, why the fix is to rotate by *travelled
delta*, and how hiding + centre-pinning the cursor stops it from ever sticking at a
window edge. Code: `mouse_bonus.c`, `init_bonus.c`, plus `rotate_player` from
`events_bonus.c`.

---

## Part 1: The Hook

The bonus registers a motion hook alongside the keyboard one:

```c
mlx_hook(win, EVT_MOTION, MASK_POINTER, on_mouse_move, &game);
```

`EVT_MOTION` (X11 `MotionNotify`, code 6) fires on every cursor movement over the
window, handing us the cursor's `(x, y)`. We only care about horizontal motion (a
raycaster has no vertical look), so `y` is ignored.

---

## Part 2: The Trap — Absolute Position

The first instinct is to rotate by how far the cursor sits from the window centre:

```c
dx = x - WIN_W / 2;            // ✗ absolute offset from centre
rotate_player(&player, dx * MOUSE_SENS);
```

This is **wrong**, and the bug is subtle: as long as the cursor is left of centre,
`dx < 0` *every event*, so the view keeps turning left even while you push the mouse
right — it only reverses once the cursor crosses the centre. The rotation tracks
*where the cursor is*, not *which way it moved*.

| cursor x | absolute `dx = x − 640` | result | wanted? |
|---|---|---|---|
| 400 (left of centre) | −240 | turn left | — |
| move right to 500 | −140 | **still** turn left | ❌ wrong |
| past 640 | +… | finally turns right | — |

Absolute offset tracks *where the cursor is*, not *which way it moved* — that's the
bug. The delta-since-last-event approach (next part) fixes it.

---

## Part 3: The Fix — Travelled Delta

Rotate by how far the cursor moved **since the last event**:

```c
dx = x - game->mouse_x;        // ✓ travel since the previous report
game->mouse_x = x;
rotate_player(&player, dx * MOUSE_SENS);
```

Now moving right always yields `dx > 0` (turn right) and left always `dx < 0`,
regardless of absolute position. Direction is correct by construction. `mouse_x` is
a new field in `t_game`, seeded to the window centre in `init_game`.

---

## Part 4: The Edge Problem — and Centre-Pinning

Delta-from-last fixes direction, but the cursor still physically travels — and when
it reaches a window edge the OS clamps it, motion events stop, and turning stalls.
Real FPS games solve this by **hiding the cursor and warping it back to the centre**
every frame, so it never reaches an edge. cub3D does the same:

```c
// init_bonus.c
mlx_mouse_hide(g->mlx, g->win);
mlx_mouse_move(g->mlx, g->win, WIN_W/2, WIN_H/2);   // start at centre
```

```c
// mouse_bonus.c — on each motion event
int dx = x - game->mouse_x;
game->mouse_x = x;
if (dx > WIN_W/4 || dx < -WIN_W/4)   // reject warp/stale-event artifacts
    return (0);
if (dx != 0) {
    rotate_player(&g->player, dx * MOUSE_SENS);
    mlx_mouse_move(g->mlx, g->win, WIN_W/2, WIN_H/2);  // re-centre
    game->mouse_x = WIN_W/2;                           // …and track it
}
```

The cursor is kept near the centre, so deltas are always small and real, and turning
never stalls. (Verified on this build: `mlx_mouse_move` does warp the pointer here —
`mlx_mouse_get_pos` confirms it.)

```
   without pinning: cursor drifts ─────────────▶│edge (stuck)
   with pinning:    move ▶ warp back ● move ▶ warp back ● …  never reaches edge
```

---

## Part 5: The Artifact Guard

Warping the cursor itself generates a `MotionNotify`. Normally that warp event lands
at the centre, so `dx = centre - centre = 0` and nothing happens — no feedback loop.
But event queues can deliver a *stale* pre-warp coordinate right after a re-centre,
producing a huge bogus `dx` (a sudden view jerk). The guard rejects any single
"movement" larger than a quarter-window:

```c
if (dx > WIN_W/4 || dx < -WIN_W/4) return (0);   // not a real mouse move
```

Real per-event motion is small (tens of px); a delta of hundreds is an artifact, so
dropping it is safe and kills the occasional edge jump.

---

## Part 6: Sensitivity

`MOUSE_SENS` converts pixels of travel into radians of rotation:

```
   rotation ≈ pixels_moved * MOUSE_SENS
```

This is linear, so tuning is intuitive: double the constant, double the turn speed.
Note it means something *different* from the absolute model — there, a fixed offset
re-applied every tick spun continuously, so a tiny constant felt fast; here you only
turn as far as you actually move the mouse, so the constant is larger. The value was
dialed in interactively (`0.00075` was a good middle; lower = slower/precise).

---

## Summary

- Motion hook gives cursor `(x, y)`; only `x` matters.
- Rotating by absolute offset is the classic direction bug — rotate by **delta since
  last event** instead.
- Hide the cursor and warp it to centre every motion, so it never hits an edge and
  turning never stalls.
- Guard against oversized deltas (stale/warp events) to avoid jerks.
- `rotation ≈ pixels * MOUSE_SENS` — linear, easy to tune.

Related: [Camera & Projection](Camera_And_Projection_Deep_Dive.md),
[miniLibX & the Render Loop](MiniLibX_And_Render_Loop_Deep_Dive.md).
