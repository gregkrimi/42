#!/usr/bin/env python3
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    expect.py                                          :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
"""A second raycaster, written from the algorithm rather than from the C.

THE POINT OF THIS FILE.  Every other way of checking a raycaster is a
tautology or a guess.  Reading the project's own numbers back and asserting
they are what the project computed proves nothing.  Eyeballing a screenshot
proves that something was drawn.  The only check that can actually fail for a
real reason is a SECOND IMPLEMENTATION of the same specification, written
independently, compared column by column.

So this computes, for every screen column: which wall the ray hits, which
compass face of that wall the player is looking at, how far away it is, and
where the textured strip starts and ends on screen.  The C program must agree.

WHAT IS TAKEN FROM THE PROJECT, AND WHY.  Three numbers are read out of the
project's header and passed in: the window width, the window height, and the
camera-plane length.  None of the three is specified by the subject — a window
may be any size and the field of view is the author's choice — so an oracle
that hard-coded them would be testing a preference, not a requirement.
Everything that IS specified is derived here from scratch:

  * the ray direction for a column (dir + plane * camera_x),
  * the DDA march to the first solid cell,
  * the PERPENDICULAR distance, which is what removes the fisheye,
  * the inverse-distance strip height and its centring,
  * and the face rule: which of N/S/E/W the player is looking at.

That last one is the item the evaluation sheet asks about by name, and it is
the one most cub3D implementations get subtly wrong — usually by mixing up the
side the ray CROSSED with the side the wall PRESENTS.

Usage:
    expect.py columns <map.cub> <win_w> <win_h> <plane_len>
    expect.py faces   <map.cub> <win_w> <win_h> <plane_len>
"""

import sys

#  The four spawn characters, and the direction vector each one means.
#  y grows DOWNWARD (row index), so 'N' is -y.
SPAWN = {
    'N': (0.0, -1.0),
    'S': (0.0, 1.0),
    'E': (1.0, 0.0),
    'W': (-1.0, 0.0),
}


def read_scene(path):
    """Split a .cub into its element lines and its map rows.

    Deliberately simple-minded and independent of the project's parser: the
    map is everything from the first line that is neither blank nor an
    element, to the end of the file, with trailing blank rows dropped.  If
    this disagrees with the project about where the map begins, that
    disagreement is itself worth knowing about.
    """
    ids = ('NO', 'SO', 'WE', 'EA', 'DO', 'OD', 'F', 'C')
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
                if head[0] in ids and len(head) == 2:
                    elements[head[0]] = head[1].strip()
                    continue
                in_map = True
            rows.append(line)
    while rows and rows[-1].strip() == '':
        rows.pop()
    return elements, rows


def find_spawn(rows):
    """The spawn cell and facing, as (x, y, dirx, diry).

    The position is the CENTRE of the cell, which is the only placement that
    makes the first frame independent of which corner you measure from.
    """
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            if ch in SPAWN:
                dx, dy = SPAWN[ch]
                return (x + 0.5, y + 0.5, dx, dy)
    return None


def solid(rows, mx, my):
    """Is cell (mx,my) something a ray stops on?

    Out of bounds, past the end of a ragged row, and any character that is not
    open floor all count.  A spawn character is floor: the player is standing
    on it.  'd' is an OPEN door in the bonus and is floor too; 'D' is a closed
    door and is solid.
    """
    if my < 0 or my >= len(rows):
        return True
    if mx < 0 or mx >= len(rows[my]):
        return True
    return rows[my][mx] not in '0NSEWd'


def cast(rows, px, py, dirx, diry, planex, planey, win_w, win_h):
    """One full frame of rays: yield (column, face, perpdist, start, end).

    The DDA is written from the algorithm's description — step to whichever
    axis has the nearer next grid line, remember which axis that was — not
    from the project's code.
    """
    out = []
    for x in range(win_w):
        camera = 2.0 * x / win_w - 1.0
        rdx = dirx + planex * camera
        rdy = diry + planey * camera
        mx = int(px)
        my = int(py)
        ddx = abs(1.0 / rdx) if rdx != 0 else float('inf')
        ddy = abs(1.0 / rdy) if rdy != 0 else float('inf')
        if rdx < 0:
            stepx, sdx = -1, (px - mx) * ddx
        else:
            stepx, sdx = 1, (mx + 1.0 - px) * ddx
        if rdy < 0:
            stepy, sdy = -1, (py - my) * ddy
        else:
            stepy, sdy = 1, (my + 1.0 - py) * ddy
        side = 0
        guard = 0
        while guard < 10000:
            guard += 1
            if sdx < sdy:
                sdx += ddx
                mx += stepx
                side = 0
            else:
                sdy += ddy
                my += stepy
                side = 1
            if solid(rows, mx, my):
                break
        #  The perpendicular distance, not the ray's own length: dividing by
        #  the euclidean distance is what produces the fisheye bulge the
        #  subject's screenshots do not have.
        perp = (sdx - ddx) if side == 0 else (sdy - ddy)
        if perp <= 0:
            perp = 1e-6
        #  WHICH FACE THE PLAYER SEES.  side 0 means the ray crossed a
        #  vertical grid line, so it struck an east- or west-facing surface.
        #  Travelling EAST (+x) you arrive at the wall's WEST face — the rule
        #  is inverted from the direction of travel, and inverting it wrongly
        #  is the classic cub3D texture bug.
        if side == 0:
            face = 'WE' if rdx > 0 else 'EA'
        else:
            face = 'NO' if rdy > 0 else 'SO'
        height = int(win_h / perp)
        if height < 1:
            height = 1
        start = max(0, -height // 2 + win_h // 2)
        end = min(win_h - 1, height // 2 + win_h // 2)
        out.append((x, face, perp, start, end))
    return out


def load(path, win_w, win_h, plane_len):
    """Parse the scene and set the camera up, or exit with a reason."""
    elements, rows = read_scene(path)
    spawn = find_spawn(rows)
    if spawn is None:
        print('NOSPAWN')
        sys.exit(2)
    px, py, dirx, diry = spawn
    #  The camera plane is dir rotated by -90 degrees, scaled to plane_len.
    #  Its LENGTH is the field of view and is the author's choice; its
    #  perpendicularity is not.
    planex = -diry * plane_len
    planey = dirx * plane_len
    cols = cast(rows, px, py, dirx, diry, planex, planey, win_w, win_h)
    return elements, rows, cols


def main():
    if len(sys.argv) < 6:
        print('usage: expect.py <mode> <map.cub> <win_w> <win_h> <plane>')
        return 1
    mode = sys.argv[1]
    win_w = int(sys.argv[3])
    win_h = int(sys.argv[4])
    plane = float(sys.argv[5])
    elements, _rows, cols = load(sys.argv[2], win_w, win_h, plane)
    if mode == 'columns':
        for x, face, perp, start, end in cols:
            print('%d %s %.6f %d %d' % (x, face, perp, start, end))
    elif mode == 'faces':
        #  One line per face actually visible, with how many columns show it.
        #  This is the shape the texture check needs: it compares a count of
        #  coloured columns, not a per-pixel image.
        seen = {}
        for _x, face, _p, _s, _e in cols:
            seen[face] = seen.get(face, 0) + 1
        for face in sorted(seen):
            print('%s %d %s' % (face, seen[face], elements.get(face, '-')))
    else:
        print('unknown mode: ' + mode)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
