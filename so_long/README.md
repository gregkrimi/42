# so_long

A small 2D game made with MiniLibX as part of the 42 school curriculum.

The player must collect all collectibles and then reach the exit to win.

---

## 🎮 Gameplay

- Move: WASD or ZQSD
- ESC or window cross: quit
- Collect all Coins
- Reach Exit (green icon) to win
- Move counter displayed in terminal

---

## 📦 Build

### Linux (minilibx-linux)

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

## AI Assistance

This project was developed by myself.

AI (ChatGPT) was used only as a learning assistant:
- understanding concepts
- debugging compiler errors
- refactoring functions to respect 42 norm (25 lines max)
- improving code structure and readability
- generating placeholder sprites (XPM assets)

All logic, implementation, and decisions were written and understood by me.
