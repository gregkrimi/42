# Minimap (Bonus) — Deep Dive

The top-left 2D overlay that shows the map around the player. This note covers what
it draws, how it scrolls with the player (a viewport centred on you), and how it is
composited on top of the finished 3D frame. Code: `minimap_bonus.c`, called from
`render_frame` in `render_bonus.c`.

---

## Part 1: What & Where

After the 3D view is rendered (but before the frame is blitted), `draw_minimap`
paints a small top-down map in the corner:

```
   ┌─────────────┐
   │ ▓ ▓ ▓ ▓ ▓ ▓ │   ▓ wall      the player sits at the CENTRE tile;
   │ ▓ · · · ▓ ▓ │   · floor     the view scrolls as they move
   │ ▓ · ✚→· ▓ ▓ │   ✚ player + a short line in the facing direction
   │ ▓ · · ▒ ▓ ▓ │   ▒ door
   │ ▓ ▓ ▓ ▓ ▓ ▓ │
   └─────────────┘
```

Colors are constants in `cub3d_bonus.h`:

| Constant | Tile | Constant | Meaning |
|---|---|---|---|
| `MINI_WALL` | grey | `MINI_TILE` | px per cell (10) |
| `MINI_DOOR` | brass | `MINI_RADIUS` | cells shown around player (6) |
| `MINI_FLOOR` | dark | `MINI_MARGIN` | inset from corner (12 px) |
| `MINI_PLAYER` | red | | |
| `MINI_BG` | void / off-map | | |

---

## Part 2: A Viewport, Not the Whole Map

Drawing the entire map would not fit (and would be tiny on big maps). Instead the
minimap is a **fixed window of cells centred on the player** — `MINI_RADIUS` cells
in every direction, each `MINI_TILE` pixels square:

```c
#define MINI_TILE   10     // px per cell
#define MINI_RADIUS 6      // cells shown around the player
#define MINI_MARGIN 12     // px inset from the window corner
```

So it always shows a `(2*RADIUS+1)` square, and because it's centred on the player
it **scrolls** with them — you're always in the middle.

---

## Part 3: Drawing the Cells

`draw_cells` walks the offset `(dx, dy)` from `-RADIUS` to `+RADIUS`, converts each
to a map cell relative to the player's current cell, and fills a tile:

```c
int pcx = (int)player.posx, pcy = (int)player.posy;   // player's cell
for (dy = -MINI_RADIUS; dy <= MINI_RADIUS; dy++)
  for (dx = -MINI_RADIUS; dx <= MINI_RADIUS; dx++)
    fill_tile(g,
        MINI_MARGIN + (dx + MINI_RADIUS) * MINI_TILE,   // screen x
        MINI_MARGIN + (dy + MINI_RADIUS) * MINI_TILE,   // screen y
        cell_color(g, pcx + dx, pcy + dy));             // what's there
```

`cell_color` maps the map character to a color, treating off-map / past-a-ragged-row
/ space as background:

```c
if (cy<0 || cy>=height || cx<0 || cx>=strlen(grid[cy])) return MINI_BG;
char c = grid[cy][cx];
if (c == CH_WALL) return MINI_WALL;
if (c == CH_DOOR) return MINI_DOOR;
if (c == CH_SPACE) return MINI_BG;
return MINI_FLOOR;                       // '0', open door 'd', etc.
```

`fill_tile` is a doubly-nested `put_pixel` loop over `MINI_TILE-1` pixels, leaving a
1-px gap on the right/bottom so adjacent tiles read as a grid.

---

## Part 4: The Player Marker

The player sits at the minimap's centre, but at their **fractional** position within
the centre tile, so the marker moves smoothly inside a cell as you walk:

```c
px = MINI_MARGIN + (int)((MINI_RADIUS + player.posx - (int)player.posx) * MINI_TILE);
py = MINI_MARGIN + (int)((MINI_RADIUS + player.posy - (int)player.posy) * MINI_TILE);
```

Then a small plus marker plus a short **heading line** drawn along `dir`, so you can
read which way you face at a glance:

```c
for (k = -2; k <= 2; k++) {                       // a little '+' cross
    put_pixel(&g->frame, px + k, py, MINI_PLAYER);
    put_pixel(&g->frame, px, py + k, MINI_PLAYER);
}
for (k = 0; k < MINI_TILE * 2; k++)               // direction line
    put_pixel(&g->frame, px + (int)(dirx*k), py + (int)(diry*k), MINI_PLAYER);
```

---

## Part 5: Compositing Order

The minimap is just more pixels written into the **same frame buffer**, after the
walls and before the single blit:

```c
int render_frame(t_game *g) {
    draw_background(g);
    for (x = 0; x < WIN_W; x++) cast_column(g, x);   // 3D world
    draw_minimap(g);                                 // overlay on top
    mlx_put_image_to_window(g->mlx, g->win, g->frame.ptr, 0, 0);
}
```

Because it's drawn last, it always sits on top of the 3D view, and because it's part
of the same off-screen frame it inherits the double-buffering — no separate blit, no
flicker. Its `put_pixel` calls are bounds-checked like everything else, so a tile at
the window edge simply clips.

---

## Summary

- A player-centred viewport (`2*RADIUS+1` cells, `MINI_TILE` px each) that scrolls
  with you.
- `cell_color` maps map characters to wall/door/floor/background colors.
- The player is a plus marker + a heading line, placed at the fractional position in
  the centre tile.
- Drawn into the shared frame buffer *after* the 3D pass, so it overlays cleanly and
  is blitted once.

Related: [miniLibX & the Render Loop](MiniLibX_And_Render_Loop_Deep_Dive.md),
[Wall Texturing](Wall_Texturing_Deep_Dive.md).
