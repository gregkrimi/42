*This project has been created as part of the 42 curriculum by gpelmard.*

# so_long

A small 2D game made with MiniLibX as part of the 42 school curriculum.

The player must collect all collectibles and then reach the exit to win.

---

## 🎮 Gameplay

- Move: WASD or ZQSD (or Arrow keys)
- ESC or window cross: quit
- Collect all Coins
- Reach Exit (green icon) to win
- Move counter displayed in terminal

---

## 📦 Build

### Linux (minilibx-linux)
don't forget to add minilibx in the repo

```bash
make

./so_long maps/test.ber
```
Or

```bash
./so_long maps/big.ber
```
## Map format (.ber)

### Allowed characters:

Char	Meaning
0	floor
1	wall
P	player
E	exit
C	collectible

### Rules:

map must be rectangular

surrounded by walls

exactly 1 player

exactly 1 exit

at least 1 collectible

all collectibles and exit must be reachable (flood fill)

Example:
11111
1P0C1
10001
1C0E1
11111

## Features

### Parsing

rectangle validation

closed walls check

valid characters check

flood fill pathfinding

### Graphics

MiniLibX window

load images

redraw on each move

### Gameplay

wall collisions

collectible pickup

move counter

win condition

---

## How the code works

This section explains the real execution flow of the project, from `./so_long map.ber`
to the game loop.

### 1) Entry point: `main.c`

`main()`:
- check number of arguments
- check `.ber` extension
- initialize the `t_game` struct with safe defaults (`init_game`)
- validate the map (`validate_map`)
- start MLX and the game loop (`start_game`)

If validation fails, the program exits cleanly after freeing the map.

### 2) Map loading: `map_loader.c`

`load_map()` reads the map file line by line with `get_next_line`:
- remove trailing newline (`remove_newline`)
- append each line into a dynamic `char **map` (`push_line`)
- store `height` and `width`

Important checks at this stage:
- file must open
- allocation must succeed
- map must not be empty

### 3) Structural validation: `map_validation_shape.c` + `map_validation_entities.c`

After loading, `validate_map()` runs checks in this order:

`check_rectangle` (`map_validation_shape.c`)
- every row must have the same width

`check_walls` (`map_validation_shape.c`)
- top row full of `1`
- bottom row full of `1`
- first and last column full of `1`

`scan_map` + `check_counts` (`map_validation_entities.c`)
- only valid chars: `0 1 P E C`
- exactly one `P`
- exactly one `E`
- at least one `C`
- store player coordinates (`player_x`, `player_y`)

### 4) Path validation (flood fill): `game_runtime.c` + `map_pathfinding.c`

The project verifies reachability before starting the game:
- duplicate map (`copy_map`)
- flood fill from player start (`flood`)
- ensure every collectible and the exit are reachable (`check_targets_reachable`)

If one target is unreachable, the map is rejected.

### 5) MLX startup and rendering: `game_runtime.c` + `map_render.c`

`start_mlx()`:
- `mlx_init`
- create window with `width * TILE` and `height * TILE`
- load XPM textures (`load_img`)
- first draw (`render_map`)
- register hook event 17 (window cross) -> `close_game`
- register hook event 2 (key press) -> `handle_key`
- enter loop (`mlx_loop`)

`render_map()` draws:
- floor everywhere first
- then walls/collectibles/exit from map content
- then player using current `player_x`, `player_y`

### 6) Input and movement: `player_controls.c`

`handle_key()` maps keyboard input:
- ESC closes the game
- W/Z up, S down, A/Q left, D right

`try_move()` applies game logic:
- compute next cell
- block on wall (`1`)
- collect collectible (`C`) and decrement `nb_c`
- move player and increment move counter
- redraw map
- if player stands on `E` and `nb_c == 0`, win and close

### 7) Resource cleanup

`close_game()` (`game_runtime.c`) destroys:
- images
- window
- MLX display (Linux)
- MLX pointer
- map memory (`free_map`)

Then exits cleanly.

### 8) Project structure (quick map)

- `main.c`: startup flow, extension check, global orchestration
- `map_loader.c`: file parsing and dynamic map creation
- `map_validation_shape.c`: rectangle and wall checks
- `map_validation_entities.c`: character scan and counters (`P`, `E`, `C`)
- `map_pathfinding.c`: flood fill and reachability helpers
- `game_runtime.c`: path check, MLX init, image loading, close logic
- `map_render.c`: drawing helpers and full map render
- `player_controls.c`: keyboard handling and movement logic
- `map_debug.c`: optional debug prints for map content
- `so_long.h`: struct + function prototypes
- `getnextline/`: map file line reading
- `ft_printf/`: custom printf used for logs/errors/move counter

### 9) Suggested reading order

For someone discovering the code, read in this order:
1. `so_long.h`
2. `main.c`
3. `map_loader.c`
4. `map_validation_shape.c` and `map_validation_entities.c`
5. `map_pathfinding.c` then `game_runtime.c`
6. `map_render.c`
7. `player_controls.c`

## AI Assistance

This project was developed by myself.

AI (ChatGPT) was used only as a learning assistant:
- understanding concepts
- debugging compiler errors
- refactoring functions to respect 42 norm (25 lines max)
- improving code structure and readability
- generating placeholder sprites (XPM assets)

All logic, implementation, and decisions were written and understood by me.
