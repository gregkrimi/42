# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    20_minimap.sh                                      :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Bonus section 20 — "A minimap system."
#
#  The minimap is drawn with fixed colours the header names, in a fixed corner,
#  over the already-rendered 3D frame.  That makes it the one part of this
#  project whose pixels can be predicted exactly without a raycaster: the tile
#  at minimap position (dx,dy) shows map cell (player + dx, player + dy), in a
#  colour determined only by that cell's character.
#
#  So the checks here are precise rather than "something appears in the
#  corner": the right colours, in the right tiles, scrolling the right way.

#  The constants the minimap is laid out from, read from the bonus header.
#  Read rather than copied because they are the author's layout choice, not a
#  requirement — the same reasoning as the window size in lib/common.sh.
C3_MTILE=$(grep -oE '^# define MINI_TILE [0-9]+' includes/cub3d_bonus.h \
	| grep -oE '[0-9]+')
C3_MRAD=$(grep -oE '^# define MINI_RADIUS [0-9]+' includes/cub3d_bonus.h \
	| grep -oE '[0-9]+')
C3_MMARG=$(grep -oE '^# define MINI_MARGIN [0-9]+' includes/cub3d_bonus.h \
	| grep -oE '[0-9]+')
C3_MWALL=$(grep -oE '^# define MINI_WALL 0x[0-9A-Fa-f]+' \
	includes/cub3d_bonus.h | grep -oE '[0-9A-Fa-f]{6}' | tr 'A-F' 'a-f')
C3_MFLOOR=$(grep -oE '^# define MINI_FLOOR 0x[0-9A-Fa-f]+' \
	includes/cub3d_bonus.h | grep -oE '[0-9A-Fa-f]{6}' | tr 'A-F' 'a-f')
C3_MDOOR=$(grep -oE '^# define MINI_DOOR 0x[0-9A-Fa-f]+' \
	includes/cub3d_bonus.h | grep -oE '[0-9A-Fa-f]{6}' | tr 'A-F' 'a-f')
C3_MPLAYER=$(grep -oE '^# define MINI_PLAYER 0x[0-9A-Fa-f]+' \
	includes/cub3d_bonus.h | grep -oE '[0-9A-Fa-f]{6}' | tr 'A-F' 'a-f')

section "The minimap is drawn, in its own colours"

c3_bscene()
{
	printf '%s\n%s' "$C3_HDR_BONUS" "$2" > "$T/$1.cub"
}

#  A room big enough that the minimap's 13x13 window (radius 6) is filled with
#  real cells rather than off-map background — otherwise most tiles would be
#  MINI_BG and the checks below would be measuring the padding.
#  THE PLAYER SITS AT COLUMN 6, NOT 7, AND THAT IS ON PURPOSE.
#
#  MINI_RADIUS is 6, so the leftmost tile the minimap draws is six cells left
#  of the player.  With the player at column 7 that tile is column 1 — floor —
#  and a check expecting the outer wall there fails against a correct minimap.
#  Putting the player at column 6 makes the leftmost tile column 0, which is
#  the wall, so the edge of the map is actually inside the view being tested.
c3_bscene mini '111111111111111
100000000000001
100000000000001
100000000000001
100000000000001
100000D00000001
100000000000001
100000N00000001
100000000000001
100000000000001
100000000000001
100000000000001
111111111111111
'
c3_snap "mm" "$T/mini.cub" "" 1 "$CUBB"

c3_pix()
{
	python3 - "$T/mm000.ppm" "$1" "$2" <<'PY'
import sys
sys.path.insert(0, __import__('os').environ['C3_LIB'])
from frame import read_ppm, pixel
w, h, px = read_ppm(sys.argv[1])
print('%06x' % pixel(px, w, int(sys.argv[2]), int(sys.argv[3])))
PY
}
export C3_LIB="$TESTER_DIR/lib"

#  The centre of a tile, not its corner: fill_tile leaves a one-pixel gap on
#  the right and bottom edges so the tiles read as a grid, and sampling a
#  corner could land in that gap.
c3_tile()
{
	c3_pix $((C3_MMARG + ($1 + C3_MRAD) * C3_MTILE + C3_MTILE / 2 - 1)) \
		$((C3_MMARG + ($2 + C3_MRAD) * C3_MTILE + C3_MTILE / 2 - 1))
}

c3_mcolors=$(c3_frame colors "$T/mm000.ppm" | awk '{print $1}')
for c3_c in "$C3_MWALL:MINI_WALL" "$C3_MFLOOR:MINI_FLOOR" \
	"$C3_MDOOR:MINI_DOOR" "$C3_MPLAYER:MINI_PLAYER"; do
	c3_hex="${c3_c%%:*}"
	c3_name="${c3_c##*:}"
	if printf '%s\n' "$c3_mcolors" | grep -qx "$c3_hex"; then
		ok "$c3_name (#$c3_hex) appears in the frame"
	else
		ko "$c3_name (#$c3_hex) never appears" \
			"the minimap does not draw this cell kind"
	fi
done

section "Each minimap tile shows the right map cell"

#  The player is at map column 6, row 7, facing north, and the minimap centres
#  on the player's cell — so tile (0,0) is the player's own cell (floor), tile
#  (0,-2) is the door two rows above, and tile (-6,0) is column 0, the left
#  wall.
c3_want()
{
	local got
	got=$(c3_tile "$2" "$3")
	if [ "$got" = "$4" ]; then
		ok "$1"
	else
		ko "$1" "tile ($2,$3) is #$got, expected #$4"
	fi
}

c3_want "the tile above-left of the player is floor" -1 -1 "$C3_MFLOOR"
c3_want "the door two rows above the player is drawn as a door" 0 -2 \
	"$C3_MDOOR"
c3_want "the left wall six columns away is drawn as a wall" -6 0 "$C3_MWALL"
c3_want "the cell right of the player is floor" 1 0 "$C3_MFLOOR"
c3_want "a cell below the player is floor" 0 2 "$C3_MFLOOR"

section "The minimap scrolls with the player"

#  Moving must move the map under the marker, not the marker over the map: the
#  player's cell stays at the centre.  Twenty steps north (2.1 cells) walk the
#  player into the closed door two rows up, and they stop in the row below
#  it: the door must come one row closer, from tile (0,-2) to tile (0,-1).
c3_snap "mm2" "$T/mini.cub" "$(c3_repeat "$C3_W" 20)" 1 "$CUBB"
c3_before=$(c3_tile 0 -2)

#  Read the AFTER frame at a tile: (0,-2) must have lost the door, and the
#  door must now be one row closer, at (0,-1) — the player walks straight at
#  it and stops in the row below.  This only asked that (0,-2) was no longer
#  door-coloured, which an EMPTY reading satisfies: with no after-frame at
#  all the check passed (2026-10-06).
c3_mm2=$(ls "$T/mm2"*.ppm 2>/dev/null | tail -1)
c3_tile_in()
{
	[ -n "$1" ] || return
	python3 - "$1" \
		$((C3_MMARG + ($2 + C3_MRAD) * C3_MTILE + C3_MTILE / 2 - 1)) \
		$((C3_MMARG + ($3 + C3_MRAD) * C3_MTILE + C3_MTILE / 2 - 1)) <<'PY'
import sys, os
sys.path.insert(0, os.environ['C3_LIB'])
from frame import read_ppm, pixel
w, h, px = read_ppm(sys.argv[1])
print('%06x' % pixel(px, w, int(sys.argv[2]), int(sys.argv[3])))
PY
}
c3_after=$(c3_tile_in "$c3_mm2" 0 -2)
c3_after1=$(c3_tile_in "$c3_mm2" 0 -1)
if [ "$c3_before" = "$C3_MDOOR" ] && [ "$c3_after" = "$C3_MFLOOR" ] \
	&& [ "$c3_after1" = "$C3_MDOOR" ]; then
	ok "walking north scrolls the door from tile (0,-2) to (0,-1)"
else
	ko "the minimap does not scroll with the player" \
		"tile (0,-2): #$c3_before -> #${c3_after:-none}, tile (0,-1) after: \
#${c3_after1:-none} (the door should have moved one row closer)"
fi

#  ...and the player marker must stay put, which is the other half of "the map
#  scrolls, not the marker".  The marker is drawn at the player's FRACTIONAL
#  position inside the centre tile, so it moves within one tile and never
#  leaves it.
c3_marker_box()
{
	python3 - "$1" "$C3_MMARG" "$C3_MRAD" "$C3_MTILE" "$C3_MPLAYER" <<'PY'
import sys, os
sys.path.insert(0, os.environ['C3_LIB'])
from frame import read_ppm, pixel
ppm, marg, rad, tile, colour = sys.argv[1:6]
marg, rad, tile = int(marg), int(rad), int(tile)
want = int(colour, 16)
w, h, px = read_ppm(ppm)
xs, ys = [], []
#  Search the whole minimap area plus a margin: the heading line can reach
#  two tiles out from the centre.
for y in range(0, marg + (2 * rad + 1) * tile + tile):
    for x in range(0, marg + (2 * rad + 1) * tile + tile):
        if y < h and x < w and pixel(px, w, x, y) == want:
            xs.append(x)
            ys.append(y)
print('%d %d %d %d' % (min(xs), min(ys), max(xs), max(ys)) if xs else '- - - -')
PY
}
c3_box1=$(c3_marker_box "$T/mm000.ppm")
c3_box2=$(c3_marker_box "$(ls "$T/mm2"*.ppm | tail -1)")
if [ "$c3_box1" = "- - - -" ]; then
	ko "the player marker is not drawn" "MINI_PLAYER pixels were not found"
else
	ok "the player marker is drawn at $c3_box1"
fi

#  The marker must stay inside the centre tile plus the heading line's reach.
#  MINI_TILE is 10 and the heading line is 2 tiles long, so anything beyond
#  about three tiles from the centre means the marker is tracking the map
#  instead of staying put.
c3_cx=$((C3_MMARG + C3_MRAD * C3_MTILE))
c3_x1=$(printf '%s' "$c3_box1" | awk '{print $1}')
c3_x2=$(printf '%s' "$c3_box2" | awk '{print $1}')
c3_y1=$(printf '%s' "$c3_box1" | awk '{print $2}')
c3_y2=$(printf '%s' "$c3_box2" | awk '{print $2}')
#  Both axes: the walk is northward, so a marker that tracked the map would
#  move in y, and only x used to be measured (2026-10-12).
c3_shift=$(( c3_x1 > c3_x2 ? c3_x1 - c3_x2 : c3_x2 - c3_x1 ))
c3_yshift=$(( c3_y1 > c3_y2 ? c3_y1 - c3_y2 : c3_y2 - c3_y1 ))
[ "$c3_yshift" -gt "$c3_shift" ] && c3_shift=$c3_yshift
if [ "$c3_shift" -le "$((C3_MTILE * 2))" ]; then
	ok "the marker stays near the minimap centre after 20 steps \
(moved ${c3_shift}px, under $((C3_MTILE * 2)))"
else
	ko "the player marker travels across the minimap" \
		"moved ${c3_shift}px — the map should scroll, not the marker"
fi

section "The minimap is an overlay, not a replacement"

#  The 3D view must still be underneath: the minimap occupies a corner, and
#  the rest of the frame must still hold walls, floor and ceiling.
c3_mb=$(c3_frame bands "$T/mm000.ppm" "$T/mini.cub")
c3_mnc=$(printf '%s\n' "$c3_mb" | awk '$1=="ceiling"{print $2}')
c3_mnf=$(printf '%s\n' "$c3_mb" | awk '$1=="floor"{print $2}')
if [ "${c3_mnc:-0}" -gt 0 ] && [ "${c3_mnf:-0}" -gt 0 ]; then
	ok "the 3D view is still rendered under the minimap"
else
	ko "the minimap covers the whole frame" "$c3_mb"
fi

#  The minimap's footprint must be small: a 13x13 grid of 10px tiles plus a
#  12px margin is about 142x142 out of 1280x720, roughly 2.2% of the frame.
c3_area=$(( (2 * C3_MRAD + 1) * C3_MTILE * (2 * C3_MRAD + 1) * C3_MTILE ))
c3_pct=$(( c3_area * 100 / (C3_WIN_W * C3_WIN_H) ))
if [ "$c3_pct" -le 10 ]; then
	ok "the minimap covers about ${c3_pct}% of the window (it is a MINI map)"
else
	ko "the minimap covers ${c3_pct}% of the window" "that is not a minimap"
fi

section "The minimap leaks nothing and draws inside the frame"

#  put_pixel is bounds-checked, but the minimap is the one part of the program
#  that computes screen coordinates from map coordinates — an off-by-one in
#  the tile arithmetic would write outside the image, which valgrind sees as an
#  invalid write because the frame buffer is plain heap memory under the stub.
c3_vg "the minimap writes no pixel outside the frame buffer" \
	"$(c3_repeat "$C3_W" 10),$C3_LEFT,$C3_LEFT,$C3_A,$C3_A" 5 \
	"$CUBB" "$T/mini.cub"

#  A map SMALLER than the minimap window is the interesting case: the tile
#  loop runs over cells that do not exist, and cell_color must answer for them
#  rather than read off the end of a row.
c3_bscene tiny '111
1N1
111
'
c3_vg "a 3x3 map smaller than the minimap window is drawn safely" "" 3 \
	"$CUBB" "$T/tiny.cub"

#  ...and a ragged map, where rows have different lengths, so the column index
#  can be past the end of one row and inside another.
c3_bscene ragged '1111
1001
100111
1N00001
1111111
'
c3_vg "a ragged map is drawn safely on the minimap" \
	"$(c3_repeat "$C3_D" 8)" 3 "$CUBB" "$T/ragged.cub"
