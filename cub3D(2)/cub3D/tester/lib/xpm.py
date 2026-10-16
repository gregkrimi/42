#!/usr/bin/env python3
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    xpm.py                                             :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/10/05 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/10/05 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
"""
xpm.py -- read the SHIPPED textures themselves, which the stub never does.

WHY THIS EXISTS
    tools/mlx_stub.c fills every texture with one flat colour hashed from its
    PATH.  That is what makes faces readable column by column, and it is also
    blind to two things that decide sheet items:

    * "Check that if you modify the path of a wall texture ... it modifies the
      rendered texture."  Under the stub a new path is a new colour even if the
      two files hold the SAME image -- so the suite's swap checks pass on
      duplicate files, which is exactly the mistake a texture swap invites
      (2026-10-05: a first draft of the Wolfenstein set had east.xpm and
      brick.xpm both red brick).
    * the open door's see-through pixels.  The overlay skips DOOR_ALPHA; an XPM
      pixel declared "None" -- what most converters write for transparency --
      loads as 0xFF000000 instead and draws black.

    So these modes decode the XPM pixels in Python and judge the files.

USAGE
    xpm.py distinct <min_share> <file>...   least-different pair; exit 1 if below
    xpm.py faces <scene.cub>                 distinct images among NO/SO/WE/EA
    xpm.py key <hex> <file>                  "<key> <none> <other>" pixel counts
    xpm.py none <file>...                    files that declare a "None" colour
"""
import itertools
import re
import sys

# Two pixels "differ visibly" when their channels differ by more than this in
# total -- enough to ignore dithering noise, small enough to catch a recolour.
VISIBLE_DELTA = 60


def load(path):
    """Return (width, height, [colour per pixel]); colour is an int, or None."""
    lines = open(path, encoding="latin1").read().split("\n")
    head = next(i for i, l in enumerate(lines)
                if re.match(r'^\s*"\s*\d+\s+\d+\s+\d+\s+\d+', l))
    w, h, ncol, cpp = map(int, lines[head].strip().strip('",').split()[:4])
    cmap = {}
    for line in lines[head + 1:head + 1 + ncol]:
        body = line.strip().rstrip(",").strip('"')
        key, spec = body[:cpp], body[cpp:].split()
        value = spec[spec.index("c") + 1] if "c" in spec else spec[-1]
        cmap[key] = None if value.lower() == "none" else (
            int(value[1:], 16) if value.startswith("#") else -1)
    rows = [l.strip().rstrip(",").rstrip("};").strip('"')
            for l in lines[head + 1 + ncol:head + 1 + ncol + h]]
    return w, h, [cmap[r[x * cpp:(x + 1) * cpp]] for r in rows for x in range(w)]


def rgb(c):
    if c is None or c < 0:
        return (0, 0, 0)
    return ((c >> 16) & 255, (c >> 8) & 255, c & 255)


def share_different(a, b):
    """Fraction of pixels that differ visibly; different sizes count as 1.0."""
    if (a[0], a[1]) != (b[0], b[1]):
        return 1.0
    diff = sum(sum(abs(x - y) for x, y in zip(rgb(p), rgb(q))) > VISIBLE_DELTA
               for p, q in zip(a[2], b[2]))
    return diff / len(a[2])


def main():
    mode, args = sys.argv[1], sys.argv[2:]
    if mode == "distinct":
        floor, files = float(args[0]), args[1:]
        imgs = {f: load(f) for f in files}
        worst = min(((share_different(imgs[a], imgs[b]), a, b)
                     for a, b in itertools.combinations(files, 2)),
                    default=(1.0, "-", "-"))
        print(f"{worst[0]:.2f} {worst[1]} {worst[2]}")
        sys.exit(0 if worst[0] >= floor else 1)
    if mode == "faces":
        text = open(args[0], encoding="latin1").read()
        paths = [re.search(rf"^[ \t]*{k}[ \t]+(\S+)", text, re.M).group(1)
                 for k in ("NO", "SO", "WE", "EA")]
        imgs = [load(p) for p in paths]
        groups = []
        for img in imgs:
            if not any(share_different(img, g) == 0.0 for g in groups):
                groups.append(img)
        print(len(groups))
        return
    if mode == "key":
        key = int(args[0], 16)
        pix = load(args[1])[2]
        print(pix.count(key), pix.count(None),
              sum(1 for p in pix if p is not None and p != key))
        return
    if mode == "none":
        for f in args:
            if None in load(f)[2]:
                print(f)
        return
    sys.exit(f"unknown mode {mode}")


if __name__ == "__main__":
    main()
