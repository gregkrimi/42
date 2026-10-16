# miniLibX & the Render Loop — Deep Dive

How cub3D talks to the screen: the miniLibX primitives it uses, why it draws into an
off-screen image (double buffering), how the event loop and hooks drive everything,
and how the window is torn down cleanly. Code: `init.c`, `textures.c` (+ `xpm_read.c`, `xpm_check.c`), `render.c`,
`events.c`, `main.c`.

---

## Part 1: What miniLibX Gives You

miniLibX is a tiny teaching wrapper over X11. cub3D uses a small slice of it:

| Primitive | What it does |
|---|---|
| `mlx_init()` | connect to the X server → an mlx handle |
| `mlx_new_window(mlx, w, h, title)` | open a window |
| `mlx_new_image(mlx, w, h)` | an off-screen image (pixel buffer) |
| `mlx_get_data_addr(img, …)` | the image's raw bytes + bpp/line_len/endian |
| `mlx_xpm_file_to_image(mlx, path,…)` | load an `.xpm` file into an image |
| `mlx_put_image_to_window(…)` | blit an image into the window |
| `mlx_hook` / `mlx_loop_hook` | register event / per-tick callbacks |
| `mlx_loop(mlx)` | run the event loop forever |
| `mlx_destroy_image / _window / _display` | teardown |
| `mlx_mouse_hide / _move` (bonus) | hide / warp the cursor |

Everything is a handle plus, for images, a raw byte buffer you write yourself —
which is why texturing (the Wall Texturing deep dive) is just pointer arithmetic.

---

## Part 2: Initialisation Order

`init_game` builds the rendering context in dependency order:

```c
game->mlx = mlx_init();                                   // 1. server connection
game->win = mlx_new_window(mlx, WIN_W, WIN_H, WIN_TITLE); // 2. window
init_frame(game);                                         // 3. frame buffer image
```

`init_frame` creates the frame image and stashes its raw buffer + metadata in a
`t_img` so we can write pixels directly. `load_textures` then loads each `.xpm` wall
texture into its own image. Each step can fail (a dead server, a missing texture);
on failure the caller `error_exit`s, and because `t_game` was zeroed, `free_game`
safely skips whatever wasn't created.

**MiniLibX does not always fail politely.** `mlx_xpm_file_to_image` returns NULL
for a missing or plainly wrong file, but it *crashes* on some malformed ones: a
header with fewer than four numbers is read through a NULL token, and a pixel key
byte above 127 becomes a negative index into its colour table. So each texture
first goes through `xpm_is_valid` (`init/xpm_check.c`), which re-reads the file
with MiniLibX's own rules — comments blanked the way `mlx_int_file_get_rid_comment`
does, quoted strings taken the way `mlx_int_get_line` does — and refuses anything
MiniLibX could not parse safely. The library itself is never edited.

---

## Part 3: Double Buffering — Why an Off-Screen Image

We never draw to the window pixel by pixel. Instead we draw the whole frame into an
off-screen image and blit it **once**:

```
   per frame:
     draw_background(frame)         fill ceiling/floor       ┐
     for x in 0..WIN_W: cast_column(frame, x)  textured walls │ all into game->frame
     [bonus] draw_minimap(frame)                              ┘
     mlx_put_image_to_window(mlx, win, frame.ptr, 0, 0)   ← one blit
```

If we drew straight to the window, the user would see it being built (flicker, tears).
Compositing a complete frame off-screen and presenting it atomically is **double
buffering** — the window only ever shows finished frames.

---

## Part 4: The Event Loop & Hooks

`main` registers callbacks, then calls `mlx_loop`, which blocks forever, dispatching
events:

```c
mlx_hook(win, EVT_KEY_PRESS, MASK_KEY_PRESS, on_key_press, &game);   // keyboard
mlx_hook(win, EVT_DESTROY,   MASK_STRUCTURE, on_destroy,   &game);   // window X
mlx_loop_hook(mlx, render_frame, &game);                            // every tick
mlx_loop(mlx);
```

Two kinds of callback:

- **Event hooks** fire on input. `on_key_press` updates the player (move/turn) or
  toggles a door or quits; `on_destroy` tears down and exits. They only mutate
  state — **they must not redraw**.
- **The loop hook** (`render_frame`) runs every tick and redraws from the current
  state. So input and rendering are decoupled: handlers stay cheap, and the latest
  state is always on screen.

> **Resist the urge to add `render_frame(game);` at the end of `on_key_press`.** It
> looks like it makes the view respond faster; it does not. The loop hook is about
> to draw from the same state anyway, so the extra call raycasts all `WIN_W`
> columns a second time and produces a frame that is overwritten immediately. Under
> key auto-repeat that is a doubled render cost for every repeat. The mandatory
> build carried exactly this leftover for a while — the bonus never did — which is
> what makes it a good example of how easily the two halves of a project drift
> apart when a fix is applied to only one of them.

```
   key/mouse ──▶ update t_player / map (door)
                                   │
   loop tick ──▶ render_frame ─────┘ reads current state, draws a fresh frame
```

The bonus adds a mouse-motion hook (`EVT_MOTION`) for look controls — see the
Mouse-look deep dive.

---

## Part 5: Smooth Window Management

The subject requires the window to behave (minimise, refocus, move). Because the
frame is fully redrawn from state every tick via the loop hook, an exposed or
re-focused window simply gets repainted on the next tick — there's no stale content
to manage. The single `mlx_put_image_to_window` per frame keeps each refresh atomic.

---

## Part 6: Teardown

`on_destroy` (red cross or ESC) calls `free_game` then `exit(0)`. `free_game`
releases everything in reverse dependency order, each step NULL-guarded:

```c
free_split(map.grid);              // the grid
free_config(&cfg);                 // texture path strings
if (mlx) {
    free_images(game);             // frame + each texture image
    if (win) mlx_destroy_window(mlx, win);
    mlx_destroy_display(mlx);      // closes the X socket fd
    free(mlx);                     // the handle itself
}
```

`mlx_destroy_display` + `free(mlx)` matter on Linux miniLibX: without them the X
connection (and its socket fd) would linger. With them, valgrind reports **no leaked
fds** (only the 3 std descriptors at exit). The one residual valgrind note — an
"uninitialised bytes" warning from `mlx_new_image`'s XShm path — is internal to
miniLibX/X11 and appears for any program that creates mlx images; it is not project
memory. (See the Memory & FD deep dive.)

---

## Summary

- miniLibX = handles + raw image buffers; cub3D uses init/window/image/xpm/hooks.
- Build the context in order (server → window → frame); zeroed state makes teardown
  safe at any failure point.
- Draw a full frame off-screen, blit once = double buffering (no flicker).
- Event hooks mutate state; the loop hook redraws every tick — decoupled and always
  current.
- Tear down images, window, **display** (frees the fd), and the handle.

Related: [Wall Texturing](Wall_Texturing_Deep_Dive.md),
[Mouse-look](Mouse_Look_Deep_Dive.md),
[Memory & FD Management](Memory_And_Fd_Management_Deep_Dive.md).
