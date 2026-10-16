# Memory & FD Management — Deep Dive

cub3D allocates heap memory (texture paths, the map grid, mlx images) and opens one
file descriptor (the scene file) plus the X display connection. This note covers the
ownership model, the single teardown path, the `get_next_line` leak that a valgrind
audit caught, and how the project was verified leak- and fd-clean. Code:
`cleanup.c`/`cleanup_bonus.c`, `error.c`, `parse.c`, `parse_utils.c`.

---

## Part 1: One Owner — `t_game`

Every heap allocation and every handle the program creates is owned by the single
`t_game` struct:

```mermaid
flowchart TD
    G[t_game] --> A["cfg.tex_path[…]<br/>heap strings (duped at parse)"]
    G --> B["map.grid<br/>array of heap strings (rows)"]
    G --> C["frame, tex[…]<br/>mlx images"]
    G --> D["win<br/>mlx window"]
    G --> E["mlx<br/>handle + X display socket fd"]
    G -.->|free_game, reverse order,<br/>each NULL-guarded| Z([all released])
```

There is no scattered ownership: if it was allocated, `t_game` points at it, and
`free_game` releases it. This is what makes a single teardown path possible.

---

## Part 2: Zero First, So Teardown Is Always Safe

`main` zeroes the struct before anything else:

```c
t_game game;
ft_bzero(&game, sizeof(t_game));
```

Now every pointer is NULL and every handle is 0 until it's really created. `free_game`
NULL-guards each step, so it is correct whether called after a clean exit *or* after a
failure halfway through init (e.g. a texture failed to load — the frame exists, three
textures exist, the fourth doesn't). One teardown function, every code path:

```c
void free_game(t_game *g) {
    if (!g) return;
    free_split(g->map.grid);  g->map.grid = NULL;   // grid (safe on NULL)
    free_config(&g->cfg);                            // path strings (each guarded)
    if (g->mlx) {
        free_images(g);                              // frame + textures (each ptr-guarded)
        if (g->win) mlx_destroy_window(g->mlx, g->win);
        mlx_destroy_display(g->mlx);                 // closes the X socket fd
        free(g->mlx);
    }
}
```

---

## Part 3: The Single Error Path

Every parse failure funnels through `error_exit`, which is the *only* place the
program prints an error and the *only* early exit:

```c
int error_exit(t_game *g, char *msg) {
    write(2, "Error\n", 6);
    if (msg) { write(2, msg, ft_strlen(msg)); write(2, "\n", 1); }
    free_game(g);
    exit(1);
}
```

Because it always calls `free_game`, no error path can leak — *provided* everything
allocated so far is reachable from `t_game`. Which brings us to the one place that
wasn't.

---

## Part 4: The `get_next_line` Leak

`get_next_line` reads a file in `BUFFER_SIZE` chunks and keeps whatever it read past
the current line in a **`static` buffer**, to return on the next call. It frees that
buffer only when it reaches EOF and returns NULL.

The parser, on an error, stops reading **before EOF** — e.g. a duplicate element line
with more file after it. At that moment GNL's static buffer still holds the file's
buffered remainder, and nothing frees it. It isn't "definitely lost" (the static
still points at it), but it is an unfreed allocation that survives to `exit` — a leak.

A valgrind audit surfaced it precisely:

```
   37 bytes in 1 blocks are still reachable
      at malloc
      by ft_strdup
      by gnl_save_rest
      by get_next_line
      by handle_elements      ← stopped reading mid-file on a bad element
      by parse_scene
```

### The fix: drain to EOF

Reading the rest of the file makes GNL hit EOF and free its buffer. `drain_fd` does
exactly that, and `parse_scene` calls it before closing the fd on every error path
that can abort early:

```c
void drain_fd(int fd) {
    char *line;
    while ((line = get_next_line(fd))) free(line);
}
```

```c
if (handle_elements(game, fd, &first))
    return (drain_fd(fd), close(fd), error_exit(game, "invalid or duplicate element"));
```

The success path drains naturally (`read_map` reads to EOF), so `drain_fd` only does
work on the abort paths. The fix lives in both the mandatory and bonus parsers.

---

## Part 5: File Descriptors

cub3D opens two kinds of files directly. The scene file, twice in a row:
`open_scene` first opens it to scan for a NUL byte (and, since 2026-10-12, for a
read error) and closes it before returning, whichever the answer; then it opens
it again for the parse. That second fd is `close`d on **every** path — success and
each error. Each texture file, also twice, by the `.xpm` pre-check (`file_size`,
then `xpm_read_file`): both close their fd before returning, on every path, and
the file buffer is freed by `xpm_is_valid` before it returns — so a refused
texture leaves nothing behind for `error_exit` to clean up. MiniLibX then opens
the texture a third time itself and closes it. The other descriptor is the X display socket, opened by
`mlx_init` and closed by `mlx_destroy_display` in `free_game`.

`valgrind --track-fds=yes` confirms only the three standard descriptors (0/1/2)
remain open at exit — no fd is leaked, on any path.

---

## Part 6: The Verification Sweep

The project was audited with several complementary tools:

| Tool | Coverage | Result |
|---|---|---|
| `valgrind --leak-check=full --track-fds=yes` | error paths + full render, both binaries, all maps | 0 lost / 0 indirect / 0 still-reachable (project); only 3 std fds |
| AddressSanitizer (`-fsanitize=address`) | runtime | no overflow / use-after-free |
| UBSan (`-fsanitize=undefined,float-cast-overflow`) | raycaster maths | no UB (GCC leaves `float-cast-overflow` out of `undefined`; it is the one that catches the `(int)` of an out-of-range wall height) |
| ASan leak detection | error paths | clean |
| `cc -Wall -Wextra -Wshadow -Wpedantic` | compile | no warnings |
| norminette | style | clean |

### The one residual note

valgrind still prints, on the render path, an "uninitialised bytes" warning from
`writev` deep inside `mlx_new_image`'s XShm code (sending the shared-memory image to
the X server). The entire stack is `libxcb` / `libX11` / miniLibX — no project
function appears. It reproduces with *any* program that creates enough mlx images
(confirmed with plain wall textures and no door code), so it is a miniLibX/X11
artifact, not project memory. **0 bytes are lost from project code.**

---

## Summary

- `t_game` owns everything; zero it first so the single, NULL-guarded `free_game`
  works after success *or* mid-init failure.
- All errors funnel through `error_exit` → `free_game` → `exit`.
- `get_next_line`'s static buffer would leak on an aborted parse — `drain_fd` reads
  to EOF before closing so it's freed.
- One scene file (opened once for the NUL scan, once for the parse), closed everywhere; the X socket closed by `mlx_destroy_display`.
- Verified clean by valgrind (mem + fds), ASan, UBSan, strict warnings, and
  norminette; the only residual valgrind note is a miniLibX/X11 XShm artifact.

Related: [Scene Parsing](Scene_Parsing_Deep_Dive.md),
[miniLibX & the Render Loop](MiniLibX_And_Render_Loop_Deep_Dive.md).
