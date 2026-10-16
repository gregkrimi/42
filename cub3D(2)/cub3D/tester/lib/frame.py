#!/usr/bin/env python3
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    frame.py                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
"""Read a rendered frame back into the facts a check can assert on.

HOW A FACE BECOMES VISIBLE.  tools/mlx_stub.c does not decode XPM files.  It
reads the real width and height out of the values line and then fills the
image with a single colour hashed from the file's PATH.  That sounds like a
loss and is the opposite: it means each of the four wall textures renders as
its own flat, unmistakable colour, so "which compass face is drawn in screen
column 640" — the question the evaluation sheet asks and the hardest one to
answer by eye — becomes a lookup in a colour table.

Decoding XPM properly would give prettier frames and weaker tests.

The hash is reproduced here rather than exported from the stub, because a
tester that imported the stub's own answer would agree with it by
construction, including if the stub's tinting ever broke.

Modes:
    dims    <ppm>                        W H
    colors  <ppm>                        one "RRGGBB count" per distinct colour
    faces   <ppm> <scene.cub>            per-column face, as expect.py prints
    strip   <ppm> <col>                  first and last wall row of one column
    bands   <ppm>                        ceiling / wall / floor row counts
"""

import sys


def tint(path):
    """The colour tools/mlx_stub.c gives a texture loaded from `path`.

        tint = 0x111111;  for each byte: tint = tint * 31 + byte
        tint = (tint & 0xFFFFFF) | 0x010101

    The final OR is what stops a texture ever being pure black, which is also
    the value tex_pixel returns for an out-of-range read — so a strip drawn
    from a bad texture coordinate could not be mistaken for a real one.
    """
    value = 0x111111
    for byte in path.encode():
        value = (value * 31 + byte) & 0xFFFFFFFF
    return (value & 0xFFFFFF) | 0x010101


def read_ppm(path):
    """(width, height, bytes) from a binary P6 written by the stub."""
    data = open(path, 'rb').read()
    parts = data.split(b'\n', 3)
    if len(parts) < 4 or parts[0] != b'P6':
        raise ValueError('not a P6 ppm: ' + path)
    width, height = (int(n) for n in parts[1].split())
    return width, height, parts[3]


def pixel(px, width, x, y):
    off = (y * width + x) * 3
    return (px[off] << 16) | (px[off + 1] << 8) | px[off + 2]


def scene_elements(path):
    """The element lines of a .cub, as {identifier: value}."""
    ids = ('NO', 'SO', 'WE', 'EA', 'DO', 'OD', 'F', 'C')
    out = {}
    with open(path, 'r', errors='replace') as fh:
        for raw in fh:
            head = raw.strip().split(None, 1)
            if len(head) == 2 and head[0] in ids:
                out.setdefault(head[0], head[1].strip())
            elif head and head[0] not in ids and head[0].strip():
                break
    return out


def face_table(scene):
    """{colour: identifier} for every texture the scene names.

    Two identifiers pointing at the SAME file share a colour and become
    indistinguishable — several of this project's own maps reuse one texture
    for all four faces on purpose.  Such a colour is reported as a collision
    rather than silently attributed to whichever identifier was seen last: a
    check must not claim to have identified a face it cannot tell apart.
    """
    elements = scene_elements(scene)
    table = {}
    for name in ('NO', 'SO', 'WE', 'EA', 'DO', 'OD'):
        if name not in elements:
            continue
        colour = tint(elements[name])
        if colour in table:
            table[colour] = table[colour] + '|' + name
        else:
            table[colour] = name
    return table


def rgb_of(value):
    """'220,100,0' -> 0xDC6400, or None."""
    parts = value.split(',')
    if len(parts) != 3:
        return None
    try:
        r, g, b = (int(p.strip()) for p in parts)
    except ValueError:
        return None
    if min(r, g, b) < 0 or max(r, g, b) > 255:
        return None
    return (r << 16) | (g << 8) | b


def mode_faces(ppm_path, scene):
    """Per column: which face is drawn, and the strip's first and last row.

    A column is scanned from the vertical centre outward, because the centre
    row is inside the wall strip for every wall the player can see: a strip is
    always centred on the horizon, so any wall at all covers the middle pixel.
    Scanning from the top would find the ceiling first on every column.
    """
    width, height, px = read_ppm(ppm_path)
    table = face_table(scene)
    elements = scene_elements(scene)
    floor = rgb_of(elements.get('F', ''))
    ceil = rgb_of(elements.get('C', ''))
    for x in range(width):
        middle = pixel(px, width, x, height // 2)
        if middle == floor or middle == ceil or middle not in table:
            print('%d - - -' % x)
            continue
        top = height // 2
        while top > 0 and pixel(px, width, x, top - 1) == middle:
            top -= 1
        bottom = height // 2
        while bottom < height - 1 and pixel(px, width, x, bottom + 1) == middle:
            bottom += 1
        print('%d %s %d %d' % (x, table[middle], top, bottom))


def mode_bands(ppm_path, scene):
    """How many pixels are ceiling colour, floor colour, and neither.

    The floor/ceiling requirement is "two different colours", and this is what
    makes that checkable: if the two were equal, or if one were never painted,
    the counts say so directly.
    """
    width, height, px = read_ppm(ppm_path)
    elements = scene_elements(scene)
    floor = rgb_of(elements.get('F', ''))
    ceil = rgb_of(elements.get('C', ''))
    nf = nc = nw = 0
    for y in range(height):
        for x in range(width):
            value = pixel(px, width, x, y)
            if value == ceil:
                nc += 1
            elif value == floor:
                nf += 1
            else:
                nw += 1
    print('ceiling %d' % nc)
    print('floor %d' % nf)
    print('other %d' % nw)
    print('total %d' % (width * height))


def mode_colors(ppm_path):
    width, height, px = read_ppm(ppm_path)
    counts = {}
    for i in range(0, width * height * 3, 3):
        value = (px[i] << 16) | (px[i + 1] << 8) | px[i + 2]
        counts[value] = counts.get(value, 0) + 1
    for value in sorted(counts, key=lambda k: -counts[k]):
        print('%06x %d' % (value, counts[value]))


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 1
    mode = sys.argv[1]
    try:
        if mode == 'dims':
            width, height, _ = read_ppm(sys.argv[2])
            print('%d %d' % (width, height))
        elif mode == 'colors':
            mode_colors(sys.argv[2])
        elif mode == 'faces':
            mode_faces(sys.argv[2], sys.argv[3])
        elif mode == 'bands':
            mode_bands(sys.argv[2], sys.argv[3])
        elif mode == 'tint':
            print('%06x' % tint(sys.argv[2]))
        else:
            print('unknown mode: ' + mode)
            return 1
    except (OSError, ValueError) as exc:
        print('ERROR %s' % exc)
        return 2
    return 0


if __name__ == '__main__':
    sys.exit(main())
