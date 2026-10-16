#!/usr/bin/env python3
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    cubview.py                                         :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
"""See what a cub3D scene means before running it.

A .cub file answers none of the questions you actually have about it.  Is the
map sealed?  Where does the player start and which way do they face?  What
does one ray do on its way to a wall?  Which compass face will each screen
column show?  All of that is decided by arithmetic the file does not contain.

Five modes, each drawing one of those:

    --map        the grid, with the player, and every leak marked
    --rays       a top-down fan of rays from the player to the walls
    --columns    the screen, column by column: which face, how far, how tall
    --view       the rendered first-person view, in the terminal
    --dda        one ray's march, step by step, as a table

This re-derives everything from the scene file.  It shares no code with the
project, for the reason every visualizer here does: a picture generated from
the implementation agrees with the implementation, including where the
implementation is wrong.
"""

import os
import sys

#  run.sh reads the project's own values from its sources and passes them
#  in the environment; a w=/h=/plane= on the command line still wins.
WIN_W = int(os.environ.get('CUBVIEW_W') or 1280)
WIN_H = int(os.environ.get('CUBVIEW_H') or 720)
PLANE = float(os.environ.get('CUBVIEW_PLANE') or 0.66)

SPAWN = {'N': (0.0, -1.0), 'S': (0.0, 1.0),
         'E': (1.0, 0.0), 'W': (-1.0, 0.0)}

C_OFF = '\033[0m'
C_DIM = '\033[2m'
C_BOLD = '\033[1m'
C_RED = '\033[31m'
C_GREEN = '\033[32m'
C_YELL = '\033[33m'
C_BLUE = '\033[34m'
C_MAG = '\033[35m'
C_CYAN = '\033[36m'

USE_COLOR = True

#  One colour per compass face, so the three modes that mention faces agree
#  with each other at a glance.
FACE_COLOR = {'NO': C_CYAN, 'SO': C_YELL, 'WE': C_MAG, 'EA': C_GREEN,
              'DO': C_BLUE, 'OD': C_BLUE}


def paint(text, colour):
    if not USE_COLOR:
        return text
    return colour + text + C_OFF


def section(title):
    print()
    print('  ' + paint(title.upper(), C_BOLD))
    print('  ' + paint('─' * (len(title) + 2), C_DIM))
    print()


# ============================================================================
#  Reading the scene
# ============================================================================

IDS = ('NO', 'SO', 'WE', 'EA', 'DO', 'OD', 'F', 'C')


def read_scene(path):
    """Split a .cub into {identifier: value} and the map rows.

    Deliberately independent of the project's parser.  If the two disagree
    about where the map starts, that is worth seeing rather than hiding.
    """
    elements = {}
    rows = []
    in_map = False
    with open(path, 'r', errors='replace') as fh:
        for raw in fh:
            line = raw.rstrip('\n')
            if not in_map:
                stripped = line.strip()
                if stripped == '':
                    continue
                head = stripped.split(None, 1)
                if head[0] in IDS and len(head) == 2:
                    elements[head[0]] = head[1].strip()
                    continue
                in_map = True
            rows.append(line)
    while rows and rows[-1].strip() == '':
        rows.pop()
    return elements, rows


def find_spawn(rows):
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            if ch in SPAWN:
                dx, dy = SPAWN[ch]
                return (x + 0.5, y + 0.5, dx, dy, ch)
    return None


def solid(rows, mx, my):
    """Does a ray stop here?  Open floor, a spawn cell and an open door do not."""
    if my < 0 or my >= len(rows):
        return True
    if mx < 0 or mx >= len(rows[my]):
        return True
    return rows[my][mx] not in '0NSEWd'


def leaks(rows):
    """Every walkable cell that touches the void, as a set of (x,y).

    This is the "map must be closed/surrounded by walls" rule, and the reason
    it is drawn rather than merely reported: an unsealed map is usually one
    cell wrong out of hundreds, and a list of coordinates is no help finding
    it.  A marked grid is.
    """
    bad = set()
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            #  A door is enclosed like floor: the map is checked with every
            #  door closed, but any of them can be opened.
            if ch not in '0NSEWDd':
                continue
            for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                if ny < 0 or ny >= len(rows) \
                        or nx < 0 or nx >= len(rows[ny]) \
                        or rows[ny][nx] == ' ':
                    bad.add((x, y))
    return bad


# ============================================================================
#  The DDA, re-derived
# ============================================================================


def cast(rows, px, py, dirx, diry, planex, planey, x, win_w, trace=False):
    """One ray.  Returns (face, perpdist, steps) — and the steps if asked.

    Written from the algorithm's description, not from the project's C: step
    to whichever axis has the nearer next grid line, remember which axis that
    was, and take the PERPENDICULAR distance at the end.  That last part is
    what removes the fisheye, and taking the ray's own length instead is the
    single most common cub3D mistake.
    """
    camera = 2.0 * x / win_w - 1.0
    rdx = dirx + planex * camera
    rdy = diry + planey * camera
    mx, my = int(px), int(py)
    ddx = abs(1.0 / rdx) if rdx else float('inf')
    ddy = abs(1.0 / rdy) if rdy else float('inf')
    if rdx < 0:
        stepx, sdx = -1, (px - mx) * ddx
    else:
        stepx, sdx = 1, (mx + 1.0 - px) * ddx
    if rdy < 0:
        stepy, sdy = -1, (py - my) * ddy
    else:
        stepy, sdy = 1, (my + 1.0 - py) * ddy
    side = 0
    steps = []
    #  No step limit: solid() is true outside the grid, so every ray stops
    #  within width + height steps. A cap of 10 000 used to report a floor
    #  cell as the wall in a corridor longer than that.
    while True:
        if sdx < sdy:
            sdx += ddx
            mx += stepx
            side = 0
        else:
            sdy += ddy
            my += stepy
            side = 1
        if trace:
            steps.append((mx, my, side, sdx, sdy))
        if solid(rows, mx, my):
            break
    perp = (sdx - ddx) if side == 0 else (sdy - ddy)
    if perp <= 0:
        perp = 1e-6
    if side == 0:
        face = 'WE' if rdx > 0 else 'EA'
    else:
        face = 'NO' if rdy > 0 else 'SO'
    #  A door is drawn with its own texture whichever side it is hit from.
    if 0 <= my < len(rows) and 0 <= mx < len(rows[my]) \
            and rows[my][mx] == 'D':
        face = 'DO'
    return face, perp, (mx, my), steps, (rdx, rdy)


def camera(dirx, diry, plane_len):
    """The camera plane: dir rotated a quarter turn, scaled to the FOV."""
    return (-diry * plane_len, dirx * plane_len)


# ============================================================================
#  MODE: map
# ============================================================================

#  Built by a function rather than as a module-level table: paint() reads
#  USE_COLOR, and a table built at import time would bake in the colours before
#  --no-color has been parsed — so --no-color worked everywhere except the map
#  glyphs, which is the one place it is most wanted (piping to a file).
GLYPH_SPEC = {'1': ('█', C_DIM), '0': (' ', C_OFF), ' ': ('·', C_DIM),
              'D': ('D', C_BLUE), 'd': ('d', C_BLUE)}


def glyph(ch):
    if ch not in GLYPH_SPEC:
        return None
    text, colour = GLYPH_SPEC[ch]
    if text == ' ':
        return ' '
    return paint(text, colour)


def draw_map(elements, rows):
    section('the map, as the file spells it')
    bad = leaks(rows)
    spawn = find_spawn(rows)
    width = max((len(r) for r in rows), default=0)
    print('    ' + paint('%d x %d cells' % (width, len(rows)), C_DIM))
    print()
    for y, row in enumerate(rows):
        out = []
        for x in range(width):
            ch = row[x] if x < len(row) else ' '
            if (x, y) in bad:
                out.append(paint('!', C_RED))
            elif ch in SPAWN:
                out.append(paint(ch, C_RED + C_BOLD))
            elif glyph(ch) is not None:
                out.append(glyph(ch))
            else:
                out.append(paint('?', C_RED))
        print('    ' + ''.join(out))
    print()
    if bad:
        print('    ' + paint('%d cell(s) marked ! are open to the void'
                             % len(bad), C_RED))
        print('      ' + paint('a walkable cell touching a space, a shorter '
                               'row, or the edge of the grid. The subject: '
                               '"The map must be closed/surrounded by walls, '
                               'if not the program must return an error."',
                               C_DIM))
        print('      ' + paint('it is not a cosmetic complaint: a ray that '
                               'escapes never hits anything, so the DDA loop '
                               'never terminates and the program hangs.',
                               C_DIM))
    else:
        print('    ' + paint('every walkable cell is sealed by walls',
                             C_GREEN))
    print()
    if spawn is None:
        print('    ' + paint('no player: the map has no N, S, E or W',
                             C_RED))
    else:
        px, py, dx, dy, ch = spawn
        n = sum(row.count(c) for row in rows for c in 'NSEW')
        arrow = {'N': '↑', 'S': '↓', 'E': '→', 'W': '←'}[ch]
        if n == 1:
            print('    ' + paint('player at cell (%d,%d), facing %s %s'
                                 % (int(px), int(py), ch, arrow), C_GREEN))
            print('      ' + paint('stands at the cell CENTRE (%.1f,%.1f); '
                                   'the spawn character becomes ordinary '
                                   'floor once read.' % (px, py), C_DIM))
        else:
            print('    ' + paint('%d spawn characters: there must be exactly '
                                 'one' % n, C_RED))
    print()
    for name in ('NO', 'SO', 'WE', 'EA', 'DO', 'OD'):
        if name in elements:
            here = os.path.exists(elements[name])
            mark = paint('✓', C_GREEN) if here else paint('✗ missing', C_RED)
            print('    %s  %-28s %s'
                  % (paint(name, FACE_COLOR.get(name, C_OFF)),
                     elements[name], mark))
    for name in ('F', 'C'):
        if name in elements:
            print('    %s   %s' % (paint(name, C_BOLD), elements[name]))


# ============================================================================
#  MODE: rays
# ============================================================================


def draw_rays(rows, spawn, plane_len, nrays):
    """A top-down fan: where each ray ends, drawn on the grid.

    This is the picture that makes the field of view concrete.  The camera
    plane's LENGTH is the FOV and nothing else: 0.66 is about 66 degrees, and
    the fan visibly widens or narrows if it changes.
    """
    section('what the rays do, seen from above')
    px, py, dx, dy, ch = spawn
    plx, ply = camera(dx, dy, plane_len)
    width = max((len(r) for r in rows), default=0)
    hits = {}
    for i in range(nrays):
        x = int(i * (WIN_W - 1) / max(nrays - 1, 1))
        face, perp, cell, _s, _d = cast(rows, px, py, dx, dy, plx, ply,
                                        x, WIN_W)
        hits.setdefault(cell, []).append(face)
    for y, row in enumerate(rows):
        out = []
        for x in range(width):
            cell = row[x] if x < len(row) else ' '
            if (x, y) == (int(px), int(py)):
                out.append(paint({'N': '↑', 'S': '↓', 'E': '→',
                                  'W': '←'}[ch], C_RED + C_BOLD))
            elif (x, y) in hits:
                face = hits[(x, y)][len(hits[(x, y)]) // 2]
                out.append(paint('▓', FACE_COLOR.get(face, C_OFF)))
            elif glyph(cell) is not None:
                out.append(glyph(cell))
            else:
                out.append(' ')
        print('    ' + ''.join(out))
    print()
    print('    ' + paint('%d rays from the player; a shaded cell is one a ray '
                         'ends on,' % nrays, C_DIM))
    print('    ' + paint('coloured by the compass face it presents.', C_DIM))
    print()
    counts = {}
    for cell, faces in hits.items():
        for f in faces:
            counts[f] = counts.get(f, 0) + 1
    for face in sorted(counts):
        print('      %s  %d ray(s)'
              % (paint(face, FACE_COLOR.get(face, C_OFF)), counts[face]))
    print()
    print('    ' + paint('the fan is as wide as the camera plane is long '
                         '(%.2f here, about %d degrees).'
                         % (plane_len, round(2 * 180 / 3.14159265
                                             * __import__('math')
                                             .atan(plane_len))), C_DIM))


# ============================================================================
#  MODE: columns
# ============================================================================


def draw_columns(rows, spawn, plane_len, win_w, win_h, step):
    """One line per sampled screen column: face, distance, strip extent."""
    section('the screen, column by column')
    px, py, dx, dy, _ch = spawn
    plx, ply = camera(dx, dy, plane_len)
    print('    %-6s %-5s %-10s %-14s %s'
          % ('col', 'face', 'distance', 'rows', 'height'))
    print('    ' + paint('-' * 52, C_DIM))
    for x in range(0, win_w, step):
        face, perp, _cell, _s, _d = cast(rows, px, py, dx, dy, plx, ply,
                                         x, win_w)
        height = max(1, int(win_h / perp))
        start = max(0, -(height // 2) + win_h // 2)
        end = min(win_h - 1, height // 2 + win_h // 2)
        bar = '#' * min(30, max(1, height * 30 // win_h))
        print('    %-6d %s  %-10.4f %-14s %s'
              % (x, paint('%-4s' % face, FACE_COLOR.get(face, C_OFF)),
                 perp, '%d..%d' % (start, end),
                 paint(bar, FACE_COLOR.get(face, C_OFF))))
    print()
    print('    ' + paint('height = WIN_H / perpendicular distance. Using the '
                         'ray\'s OWN length instead is the fisheye bug: the '
                         'walls bow outward and the edges of the screen look '
                         'further away than they are.', C_DIM))


# ============================================================================
#  MODE: view
# ============================================================================

SHADE = ' .:-=+*#%@'


def draw_view(rows, spawn, plane_len, cols, lines):
    """The first-person view, rendered as text.

    Not a substitute for running the program — it is the same arithmetic the
    program does, drawn where a window cannot open.  Nearer walls are brighter,
    and each face keeps its colour, so the four textures are distinguishable
    without any texture at all.
    """
    section('the first-person view')
    px, py, dx, dy, _ch = spawn
    plx, ply = camera(dx, dy, plane_len)
    grid = [[' '] * cols for _ in range(lines)]
    colours = [[C_OFF] * cols for _ in range(lines)]
    for cx in range(cols):
        face, perp, _cell, _s, _d = cast(rows, px, py, dx, dy, plx, ply,
                                         cx, cols)
        height = max(1, int(lines / perp))
        start = max(0, -(height // 2) + lines // 2)
        end = min(lines - 1, height // 2 + lines // 2)
        shade = SHADE[min(len(SHADE) - 1,
                          max(0, int(len(SHADE) - 1 - perp)))]
        for cy in range(lines):
            if cy < start:
                grid[cy][cx] = '`'
                colours[cy][cx] = C_BLUE
            elif cy > end:
                grid[cy][cx] = ','
                colours[cy][cx] = C_YELL
            else:
                grid[cy][cx] = shade
                colours[cy][cx] = FACE_COLOR.get(face, C_OFF)
    for cy in range(lines):
        line = []
        for cx in range(cols):
            line.append(paint(grid[cy][cx], colours[cy][cx]))
        print('    ' + ''.join(line))
    print()
    print('    ' + paint('` ceiling   , floor   shading by distance, colour '
                         'by compass face', C_DIM))


# ============================================================================
#  MODE: dda
# ============================================================================


def draw_dda(rows, spawn, plane_len, win_w, col):
    """One ray's march, step by step.

    The DDA is four lines of code and completely opaque until you watch it
    take steps.  Each row here is one iteration: which axis had the nearer
    grid line, which cell that moved into, and what the two running distances
    were afterwards.
    """
    section('one ray, step by step (column %d)' % col)
    px, py, dx, dy, _ch = spawn
    plx, ply = camera(dx, dy, plane_len)
    face, perp, cell, steps, (rdx, rdy) = cast(rows, px, py, dx, dy,
                                               plx, ply, col, win_w,
                                               trace=True)
    print('    ' + paint('player  (%.3f, %.3f)   facing (%.3f, %.3f)'
                         % (px, py, dx, dy), C_DIM))
    print('    ' + paint('ray     (%.5f, %.5f)   camera x = %.4f'
                         % (rdx, rdy, 2.0 * col / win_w - 1.0), C_DIM))
    print()
    print('    %-5s %-9s %-7s %-12s %s'
          % ('step', 'cell', 'crossed', 'sideDistX', 'sideDistY'))
    print('    ' + paint('-' * 52, C_DIM))
    for i, (mx, my, side, sdx, sdy) in enumerate(steps):
        print('    %-5d (%2d,%2d)   %-7s %-12.5f %.5f'
              % (i + 1, mx, my, 'x-line' if side == 0 else 'y-line',
                 sdx, sdy))
    print()
    print('    ' + paint('stopped in cell (%d,%d) after %d step(s)'
                         % (cell[0], cell[1], len(steps)), C_GREEN))
    print('    ' + paint('perpendicular distance %.5f  ->  face %s'
                         % (perp, face), C_GREEN))
    print()
    #  The face from the geometry, not from `face`: a door overwrites that
    #  with DO, and the explanation below needs the axis actually crossed.
    side = steps[-1][2] if steps else 0
    geo = ('WE' if rdx > 0 else 'EA') if side == 0 \
        else ('NO' if rdy > 0 else 'SO')
    print('    ' + paint('WHY THAT FACE. The ray crossed a %s, so it struck '
                         'a %s surface; travelling %s along that axis means '
                         'arriving at the %s face.'
                         % ('vertical grid line' if geo in ('WE', 'EA')
                            else 'horizontal grid line',
                            'east/west-facing' if geo in ('WE', 'EA')
                            else 'north/south-facing',
                            'east (+x)' if geo == 'WE'
                            else 'west (-x)' if geo == 'EA'
                            else 'south (+y)' if geo == 'NO' else 'north (-y)',
                            geo), C_DIM))
    if face == 'DO':
        print('    ' + paint('It is a closed door, so it is drawn with the DO '
                             'texture whichever face it presents.', C_DIM))
    print('    ' + paint('The rule is INVERTED from the direction of travel, '
                         'and inverting it wrongly is the classic cub3D '
                         'texture bug: the picture still looks plausible and '
                         'two of the four faces are swapped.', C_DIM))


# ============================================================================
#  main
# ============================================================================


def usage():
    print(__doc__)
    return 1


def option(arg, conv=int, low=1):
    """The value of a name=value option, refused (ValueError) below low."""
    name, value = arg.split('=', 1)
    number = conv(value)
    if number < low:
        raise ValueError('%s must be at least %s' % (name, low))
    return number


def main():
    global USE_COLOR
    args = [a for a in sys.argv[1:]]
    if '--no-color' in args:
        USE_COLOR = False
        args.remove('--no-color')
    if not args or '--help' in args or '-h' in args:
        return usage()
    mode = 'map'
    for name in ('map', 'rays', 'columns', 'view', 'dda'):
        if '--' + name in args:
            mode = name
            args.remove('--' + name)
    if not args:
        return usage()
    path = args[0]
    extra = args[1:]
    plane = PLANE
    win_w, win_h = WIN_W, WIN_H
    for a in extra:
        if a.startswith('plane='):
            plane = option(a, float, 0.0)
        elif a.startswith('w='):
            win_w = option(a)
        elif a.startswith('h='):
            win_h = option(a)
    try:
        elements, rows = read_scene(path)
    except OSError as exc:
        print(paint('  cannot read %s: %s' % (path, exc), C_RED))
        return 2
    print()
    print('  ' + paint('cub3D — %s' % os.path.basename(path), C_BOLD))
    if mode == 'map':
        draw_map(elements, rows)
        print()
        return 0
    spawn = find_spawn(rows)
    if spawn is None:
        print()
        print('  ' + paint('this scene has no player, so there is no camera '
                           'to draw from. Try --map.', C_RED))
        print()
        return 2
    if mode == 'rays':
        n = 41
        for a in extra:
            if a.startswith('n='):
                n = option(a)
        draw_rays(rows, spawn, plane, n)
    elif mode == 'columns':
        step = max(1, win_w // 32)
        for a in extra:
            if a.startswith('step='):
                step = option(a)
        draw_columns(rows, spawn, plane, win_w, win_h, step)
    elif mode == 'view':
        cols, lines = 100, 28
        for a in extra:
            if a.startswith('cols='):
                cols = option(a)
            elif a.startswith('lines='):
                lines = option(a)
        draw_view(rows, spawn, plane, cols, lines)
    elif mode == 'dda':
        col = win_w // 2
        for a in extra:
            if a.startswith('col='):
                col = option(a, int, 0)
        draw_dda(rows, spawn, plane, win_w, col)
    print()
    return 0


if __name__ == '__main__':
    try:
        sys.exit(main())
    except ValueError as exc:
        print('  bad option: %s' % exc, file=sys.stderr)
        sys.exit(2)
