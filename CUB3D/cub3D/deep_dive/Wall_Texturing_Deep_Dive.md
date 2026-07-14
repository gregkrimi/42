# Wall Texturing — Deep Dive

Turning a bare wall strip into a textured one. This note covers how the engine
chooses *which* texture (the wall's facing), *which column* of that texture to
sample, and how it maps the on-screen strip onto the texture vertically so the
image scales with distance. Code: `draw.c` (`pick_texture`, `wall_texx`,
`draw_column`, `tex_pixel`) and the frame-buffer helper `put_pixel` in `render.c`.

---

## Part 1: Images as Raw Pixel Buffers

Both the frame buffer and every texture are mlx images. Once created, mlx hands us
a raw byte buffer plus the numbers needed to index it:

```c
typedef struct s_img {
    void *ptr;        // the mlx image handle
    char *addr;       // raw pixel memory
    int   bpp;        // bits per pixel (32 here → 4 bytes)
    int   line_len;   // bytes per row (may be padded, so don't assume w*4)
    int   w, h;       // dimensions
} t_img;
```

A pixel at `(x, y)` lives at byte offset `y * line_len + x * (bpp/8)`:

```c
void put_pixel(t_img *img, int x, int y, int color) {
    if (x < 0 || x >= img->w || y < 0 || y >= img->h) return;   // clip
    *(unsigned int *)(img->addr + y * img->line_len + x * (img->bpp/8)) = color;
}
int tex_pixel(t_img *tex, int x, int y) {
    if (x < 0 || x >= tex->w || y < 0 || y >= tex->h) return 0; // safe read
    return *(unsigned int *)(tex->addr + y * tex->line_len + x * (tex->bpp/8));
}
```

Both are bounds-checked: strip maths can compute coordinates a hair outside the
image, and clipping there is cheaper and safer than getting the arithmetic exactly
on the edge.

---

## Part 2: Which Texture? — The Wall Facing

A wall cell has four faces. The DDA already told us which kind of grid line we
crossed (`side`) and the ray direction tells us from which way we approached, so
the facing is a two-way decision:

```c
static t_img *pick_texture(t_game *g, t_ray *r) {
    if (r->side == 0) {                 // vertical wall (east/west face)
        if (r->raydirx > 0) return &g->tex[TEX_WE];   // moving +x → see WEST face
        return &g->tex[TEX_EA];                       // moving -x → see EAST face
    }
    if (r->raydiry > 0) return &g->tex[TEX_NO];        // moving +y → NORTH face
    return &g->tex[TEX_SO];                            // moving -y → SOUTH face
}
```

| `side` | line crossed | ray sign | face seen | texture |
|---|---|---|---|---|
| 0 | vertical | `raydirx > 0` | WEST | `TEX_WE` |
| 0 | vertical | `raydirx < 0` | EAST | `TEX_EA` |
| 1 | horizontal | `raydiry > 0` | NORTH | `TEX_NO` |
| 1 | horizontal | `raydiry < 0` | SOUTH | `TEX_SO` |

(The bonus adds: if the hit cell is a closed door, use the door texture instead —
see the Doors deep dive.)

---

## Part 3: Which Column? — `wallX`

We need the exact point where the ray met the wall, to pick a texture *column*.
That point's offset *along the wall* is the fractional part of the hit coordinate
on the non-stepping axis:

```c
if (r->side == 0) wallx = posy + perpwalldist * raydiry;  // hit on a vertical wall
else              wallx = posx + perpwalldist * raydirx;  // hit on a horizontal wall
wallx -= floor(wallx);            // keep only the fraction: where along the cell
texx = (int)(wallx * tex->w);     // scale to texture width
```

`wallX ∈ [0,1)` is "how far along this wall cell did we hit", and multiplying by
the texture width gives the column.

Two of the four faces must be **mirrored** so the texture reads the same way around
a cell (otherwise text/patterns would appear flipped on opposite faces):

```c
if (r->side == 0 && r->raydirx > 0) texx = tex->w - texx - 1;
if (r->side == 1 && r->raydiry < 0) texx = tex->w - texx - 1;
```

---

## Part 4: Which Rows? — Vertical Texture Mapping

The strip on screen spans `[drawStart, drawEnd]`; the texture is `tex->h` pixels
tall. We need to map each screen row in the strip to a texture row, and crucially
**keep the mapping correct even when the strip is taller than the screen** and gets
clipped.

The trick is a fixed step. As we move one pixel down the screen, we move
`tex->h / lineHeight` pixels down the texture:

```c
double step = (double)tex->h / r->lineheight;
double pos  = (r->drawstart - WIN_H/2.0 + r->lineheight/2.0) * step;
```

`pos` is the texture row for the *first drawn* screen row. The formula derives `pos`
from `drawStart` relative to the strip's true (unclipped) centre, so when the strip
is clipped at the top (`drawStart` forced to 0) `pos` already accounts for the
chopped-off portion — no separate clamp needed.

```
   screen strip            texture (tex->h tall)
   drawStart ─┐  pixel 0  →  pos
              │  pixel 1  →  pos + step
   (clipped)  │  pixel 2  →  pos + 2·step
              │     …            …
   drawEnd  ──┘  last     →  near tex->h-1
```

---

## Part 5: Drawing the Strip

Putting it together, `draw_column` walks the strip top to bottom, samples the
texture, and writes each pixel into the frame buffer:

```c
void draw_column(t_game *g, int x, t_ray *r) {
    t_img *tex = pick_texture(g, r);
    int   texx = wall_texx(g, r, tex);
    double step = (double)tex->h / r->lineheight;
    double pos  = (r->drawstart - WIN_H/2.0 + r->lineheight/2.0) * step;
    for (int y = r->drawstart; y <= r->drawend; y++) {
        int texy = (int)pos;
        if (texy < 0) texy = 0;
        if (texy >= tex->h) texy = tex->h - 1;
        pos += step;
        put_pixel(&g->frame, x, y, tex_pixel(tex, texx, texy));
    }
}
```

Floor and ceiling are *not* drawn here — `draw_background` filled the whole frame
with the ceiling color (top half) and floor color (bottom half) before any rays
were cast, and the wall strips simply paint over the middle, leaving the visible
floor/ceiling showing.

---

## Part 6: Why Off-Screen Drawing?

All of this writes into the **frame buffer** image, not the window. Only after every
column is drawn does `render_frame` blit the whole image once
(`mlx_put_image_to_window`). Drawing pixel-by-pixel directly to the window would
flicker badly; compositing a full frame off-screen and showing it in one call is
**double buffering**. (More in the miniLibX deep dive.)

---

## Summary

1. Images are raw buffers indexed by `y*line_len + x*(bpp/8)`; reads/writes are
   bounds-checked.
2. `side` + ray sign pick the wall facing (NO/SO/WE/EA).
3. `wallX` (fractional hit position) → texture column; mirror two faces.
4. A fixed `tex->h / lineHeight` step maps screen rows to texture rows and survives
   clipping.
5. Strips paint over a pre-filled floor/ceiling background, all into an off-screen
   frame blitted once per frame.

Related: [Raycasting & DDA](Raycasting_DDA_Deep_Dive.md),
[miniLibX & the Render Loop](MiniLibX_And_Render_Loop_Deep_Dive.md),
[Doors](Doors_Deep_Dive.md).
