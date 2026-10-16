# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    30_render.sh                                       :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Section 30 — the picture.
#
#  The sheet's "Walls" block, which is all-or-nothing:
#
#    "The wall's texture vary depending on which compass point the wall is
#     facing (north, south, east, west).  Check that the textures on the walls
#     and perspective are visible and correct."
#    "Check that if you modify the path of a wall texture in the configuration
#     file, it modifies the rendered texture when the program is re-executed.
#     Also check that if you set a non-existent path it raises an error."
#    "Check that the floor and ceiling colors are well handled when you modify
#     them in the configuration file."
#
#  EVERY GEOMETRIC CLAIM BELOW IS CHECKED AGAINST lib/expect.py, a second
#  raycaster written from the algorithm rather than from this project's C.
#  Reading the project's own numbers back and asserting they are what it
#  computed is a tautology; comparing a screenshot by eye proves only that
#  something was drawn.  A disagreement between two independent implementations
#  is the only signal here that can mean something.
#
#  What makes the comparison possible at all: tools/mlx_stub.c fills each
#  texture with a flat colour hashed from its PATH instead of decoding the XPM,
#  so "which compass face is drawn in column 640" is a colour lookup.

section "A frame is produced, at the size the project declares"

c3_scene r30 '11111
10001
10N01
10001
11111
' >/dev/null

if c3_snap "r" "$T/r30.cub"; then
	ok "the program renders a frame"
else
	ko "the program rendered no frame" "no PPM was written"
fi

c3_dims=$(c3_frame dims "$T/r000.ppm" 2>/dev/null)
if [ "$c3_dims" = "$C3_WIN_W $C3_WIN_H" ]; then
	ok "the frame is ${C3_WIN_W}x${C3_WIN_H}, as includes/cub3d.h declares"
else
	ko "the frame is not the declared window size" \
		"header says $C3_WIN_W $C3_WIN_H, frame is ${c3_dims:-unreadable}"
fi

#  A frame that is entirely one colour is a frame that did not raycast. The
#  subject asks for "an image representing the inside of a maze"; a flat fill
#  satisfies "a window opened" and nothing else.
c3_ncol=$(c3_frame colors "$T/r000.ppm" | wc -l)
if [ "${c3_ncol:-0}" -ge 3 ]; then
	ok "the frame contains $c3_ncol distinct colours (ceiling, floor, walls)"
else
	ko "the frame has only $c3_ncol colour(s)" \
		"a flat fill is not a rendered maze"
fi

section "Floor and ceiling are two different colours"

#  "Your program must be able to set the floor and ceiling colors to two
#   different ones."  So both must be PAINTED, and they must differ.
c3_bands=$(c3_frame bands "$T/r000.ppm" "$T/r30.cub")
c3_nc=$(printf '%s\n' "$c3_bands" | awk '$1=="ceiling"{print $2}')
c3_nf=$(printf '%s\n' "$c3_bands" | awk '$1=="floor"{print $2}')
c3_nw=$(printf '%s\n' "$c3_bands" | awk '$1=="other"{print $2}')

if [ "${c3_nc:-0}" -gt 0 ]; then
	ok "the ceiling colour from the scene appears in the frame ($c3_nc px)"
else
	ko "the ceiling colour never appears" "C is declared but not painted"
fi
if [ "${c3_nf:-0}" -gt 0 ]; then
	ok "the floor colour from the scene appears in the frame ($c3_nf px)"
else
	ko "the floor colour never appears" "F is declared but not painted"
fi
if [ "${c3_nw:-0}" -gt 0 ]; then
	ok "wall pixels are drawn between them ($c3_nw px)"
else
	ko "no wall pixels" "the whole frame is floor and ceiling"
fi

#  Changing the colours in the scene must change the frame — otherwise they are
#  hard-coded and the "well handled when you modify them" item fails.
sed 's/^F 220,100,0/F 1,2,3/; s/^C 30,30,80/C 4,5,6/' "$T/r30.cub" \
	> "$T/r30b.cub"
c3_snap "rb" "$T/r30b.cub"
c3_bands2=$(c3_frame bands "$T/rb000.ppm" "$T/r30b.cub")
c3_nc2=$(printf '%s\n' "$c3_bands2" | awk '$1=="ceiling"{print $2}')
c3_nf2=$(printf '%s\n' "$c3_bands2" | awk '$1=="floor"{print $2}')
#  Two empty readings are equal too, so the areas must have been MEASURED:
#  a band reader that printed nothing made this pass (2026-10-06).
if [ "${c3_nc:-0}" -gt 0 ] && [ "${c3_nf:-0}" -gt 0 ] \
	&& [ "$c3_nc2" = "$c3_nc" ] && [ "$c3_nf2" = "$c3_nf" ]; then
	ok "editing F and C repaints the same areas in the new colours"
else
	ko "editing F and C changed the painted areas" \
		"was ceiling=$c3_nc floor=$c3_nf, now ceiling=$c3_nc2 floor=$c3_nf2"
fi

#  ...and the frames must not be IDENTICAL, which is the actual assertion:
#  same shape, different colours.
c3_differ "$T/r000.ppm" "$T/rb000.ppm"
case $? in
	0) ok "editing F and C changes the rendered frame" ;;
	1) ko "editing F and C did not change the frame at all" \
		"the colours are ignored or hard-coded" ;;
	*) ko "editing F and C changes the rendered frame" \
		"a frame is missing — nothing was measured" ;;
esac

section "Which compass face is drawn, column by column"

#  THE SHEET'S HARDEST ITEM, AND THE ONE MOST OFTEN WRONG.
#
#  Side 0 means the ray crossed a VERTICAL grid line, so it struck an east- or
#  west-facing surface — and travelling EAST you arrive at a wall's WEST face.
#  The rule is inverted from the direction of travel, and inverting it wrongly
#  produces a picture that looks perfectly plausible and is wrong on two of the
#  four faces.  Only a second implementation can catch that.
#
#  THE ROOM HAS A PILLAR IN IT, AND THAT IS NOT DECORATION.
#
#  An empty room is the wrong fixture, and the first version of this section
#  used one.  Standing in the middle of a rectangular room, every ray of a 66
#  degree field of view still lands on the wall straight ahead — so the frame
#  shows ONE face at ONE distance, and "the renderer agrees with the oracle"
#  means only that both got the same easy answer.
#
#  Worse, it made a correct renderer look broken: a flat wall perpendicular to
#  the view renders at CONSTANT height, because that is precisely what the
#  perpendicular distance is for.  A "strips vary in height" check on that map
#  fails against a perfect implementation.
#
#  A pillar fixes both: rays down the middle hit it close, rays either side
#  miss it and reach the far wall, and rays grazing its corners hit its east
#  and west faces.  Several faces, several distances, one frame.
#
#  The DISTANCE to the pillar is chosen, not arbitrary.  At a 66 degree field
#  of view the rays spread about 0.33 cells sideways per cell of depth, so a
#  pillar one cell ahead fills the entire screen and the fixture degenerates
#  back into the flat wall it was meant to replace — which is what the first
#  attempt did.  Three cells of separation spreads the extreme rays about 1.6
#  cells each way, comfortably past a one-cell pillar.
c3_room='111111111
100000001
100010001
100000001
100000001
1000N0001
111111111
'

for c3_dir in N S E W; do
	c3_scene "face_$c3_dir" "$(printf '%s' "$c3_room" | tr 'N' "$c3_dir")" \
		>/dev/null
	c3_snap "f_$c3_dir" "$T/face_$c3_dir.cub"
	c3_got=$(c3_faces "$T/f_${c3_dir}000.ppm" "$T/face_$c3_dir.cub")
	c3_want=$(c3_faces_expected "$T/face_$c3_dir.cub")
	#  An empty prediction equals an empty frame: with the oracle or the
	#  frame reader broken, all four passed on nothing (2026-10-06).
	if [ -z "$c3_want" ]; then
		ko "spawning $c3_dir shows exactly the faces the oracle predicts" \
			"the oracle predicted nothing — nothing was measured"
	elif [ "$c3_got" = "$c3_want" ]; then
		ok "spawning $c3_dir shows exactly the faces the oracle predicts \
($c3_got)"
	else
		ko "spawning $c3_dir shows the wrong faces" \
			"oracle says [$c3_want], the frame shows [$c3_got]"
	fi
done

#  Facing north, the wall AHEAD presents its south face. That is the whole
#  convention in one sentence, and stating it as its own check means a future
#  reader does not have to re-derive it from the table above.
c3_snap "ahead" "$T/face_N.cub"
c3_mid=$(c3_frame faces "$T/ahead000.ppm" "$T/face_N.cub" \
	| awk -v c="$((C3_WIN_W / 2))" '$1 == c {print $2}')
if [ "$c3_mid" = "SO" ]; then
	ok "looking north, the wall straight ahead shows its SOUTH face"
else
	ko "the wall ahead of a north-facing player is not the south texture" \
		"column $((C3_WIN_W / 2)) drew: ${c3_mid:-nothing}"
fi

#  EVERY column, not a sample. 1280 independent agreements is the check that
#  makes the four summary lines above worth trusting.
c3_disagree=0
c3_cols=0
c3_first=""
while read -r c3_x c3_face _ _; do
	c3_cols=$((c3_cols + 1))
	c3_exp=$(sed -n "$((c3_x + 1))p" "$T/oracle_N.txt" | awk '{print $2}')
	if [ "$c3_face" != "$c3_exp" ]; then
		c3_disagree=$((c3_disagree + 1))
		[ -z "$c3_first" ] && c3_first="column $c3_x: drew $c3_face, \
oracle says $c3_exp"
	fi
done < <(c3_expect columns "$T/face_N.cub" "$C3_WIN_W" "$C3_WIN_H" \
	"$C3_PLANE" > "$T/oracle_N.txt"; \
	c3_frame faces "$T/f_N000.ppm" "$T/face_N.cub")

#  A count of disagreements over ZERO columns is zero too: if the frame reader
#  printed nothing (a crash, a missing snapshot) this check used to report all
#  1280 columns correct.  Seen on 2026-10-06 by silencing lib/frame.py.  Every
#  column must actually have been compared.
if [ "$c3_cols" -ne "$C3_WIN_W" ]; then
	ko "only $c3_cols of $C3_WIN_W columns could be compared with the oracle" \
		"the frame reader produced no per-column data — nothing was measured"
elif [ "$c3_disagree" -eq 0 ]; then
	ok "all $C3_WIN_W columns draw the face the oracle predicts"
else
	ko "$c3_disagree of $C3_WIN_W columns draw the wrong face" "$c3_first"
fi

section "Perspective: strip height falls with distance"

#  "Check that the textures on the walls and perspective are visible and
#   correct."  Perspective in a raycaster is one equation — strip height is
#   inversely proportional to the PERPENDICULAR distance — and it has one
#   classic failure: using the ray's own length instead, which bows the walls
#   outward (the fisheye).  Comparing the height profile against the oracle
#   catches that, because the two differ by exactly the cosine the perpendicular
#   distance removes.
c3_bad_rows=0
c3_hcols=0
c3_worst=0
c3_first_h=""
c3_expect columns "$T/face_N.cub" "$C3_WIN_W" "$C3_WIN_H" "$C3_PLANE" \
	> "$T/oracle_h.txt"
while read -r c3_x _ c3_top c3_bot; do
	[ "$c3_top" = "-" ] && continue
	c3_hcols=$((c3_hcols + 1))
	c3_line=$(sed -n "$((c3_x + 1))p" "$T/oracle_h.txt")
	c3_et=$(printf '%s' "$c3_line" | awk '{print $4}')
	c3_eb=$(printf '%s' "$c3_line" | awk '{print $5}')
	c3_dt=$(( c3_top > c3_et ? c3_top - c3_et : c3_et - c3_top ))
	c3_db=$(( c3_bot > c3_eb ? c3_bot - c3_eb : c3_eb - c3_bot ))
	[ "$c3_dt" -gt "$c3_worst" ] && c3_worst=$c3_dt
	[ "$c3_db" -gt "$c3_worst" ] && c3_worst=$c3_db
	#  One row of slack: the project rounds with a cast to int and the oracle
	#  with Python's floor division, and on a boundary those differ by one.
	#  A fisheye error is tens of rows, not one, so the tolerance cannot hide
	#  the bug this check exists for.
	if [ "$c3_dt" -gt 1 ] || [ "$c3_db" -gt 1 ]; then
		c3_bad_rows=$((c3_bad_rows + 1))
		[ -z "$c3_first_h" ] && c3_first_h="column $c3_x: drew rows \
$c3_top..$c3_bot, oracle says $c3_et..$c3_eb"
	fi
done < <(c3_frame faces "$T/f_N000.ppm" "$T/face_N.cub")

#  Same trap as above: the fixture is a closed room, so every column hits a
#  wall — fewer compared columns means the measurement failed, not the program.
if [ "$c3_hcols" -ne "$C3_WIN_W" ]; then
	ko "only $c3_hcols of $C3_WIN_W wall strips could be compared" \
		"the frame reader produced no per-column data — nothing was measured"
elif [ "$c3_bad_rows" -eq 0 ]; then
	ok "every wall strip starts and ends where the oracle says \
(worst disagreement: $c3_worst row)"
else
	ko "$c3_bad_rows columns have a strip in the wrong place" "$c3_first_h"
fi

#  The strips must not all be the same height either — a renderer that ignored
#  distance entirely would agree with nothing, but it is worth asserting that
#  the picture actually has depth in it.
c3_heights=$(c3_frame faces "$T/f_N000.ppm" "$T/face_N.cub" \
	| awk '$2 != "-" {print $4 - $3}' | sort -un | wc -l)
if [ "${c3_heights:-1}" -gt 1 ]; then
	ok "wall strips take $c3_heights distinct heights (the view has depth)"
else
	ko "every wall strip is the same height" "there is no perspective"
fi

section "Changing a texture path changes the picture"

#  "Check that if you modify the path of a wall texture in the configuration
#   file, it modifies the rendered texture when the program is re-executed."
#
#  The stub hashes the PATH into the colour, so swapping north.xpm for
#  brick.xpm must repaint every north-facing strip a different colour — and
#  must leave the other three faces alone, which is the half of the item that
#  distinguishes "the texture changed" from "everything changed".
c3_scene sw '111111111
100000001
1000S0001
100000001
111111111
' >/dev/null
c3_snap "sw1" "$T/sw.cub"
sed 's|^NO ./textures/north.xpm|NO ./textures/brick.xpm|' "$T/sw.cub" \
	> "$T/sw2.cub"
c3_snap "sw2" "$T/sw2.cub"

c3_no_before=$(c3_frame faces "$T/sw1000.ppm" "$T/sw.cub" \
	| awk '$2 == "NO"' | wc -l)
c3_no_after=$(c3_frame faces "$T/sw2000.ppm" "$T/sw2.cub" \
	| awk '$2 == "NO"' | wc -l)

c3_differ "$T/sw1000.ppm" "$T/sw2000.ppm"
case $? in
	0) ok "changing NO's path changes the rendered frame" ;;
	1) ko "changing NO's path did not change the frame" \
		"the texture path is ignored" ;;
	*) ko "changing NO's path changes the rendered frame" \
		"a frame is missing — nothing was measured" ;;
esac
if [ "$c3_no_before" -gt 0 ] && [ "$c3_no_before" = "$c3_no_after" ]; then
	ok "the same $c3_no_before columns are north-facing before and after \
(only the texture changed, not the geometry)"
else
	ko "the north-facing column count changed with the texture" \
		"$c3_no_before before, $c3_no_after after"
fi

section "The shipped textures are really different images"

#  The swap checks above are honest about the PROGRAM but blind to the ASSETS:
#  the stub's colour comes from the path, so a new path is a new colour even
#  when the two files hold the same image.  A grader does the same swap with
#  the real textures, and two identical files would show no change — failing
#  an all-or-nothing block with a perfect program.  It nearly happened: a first
#  draft of the Wolfenstein set (2026-10-05) had east.xpm and brick.xpm both
#  red brick.  So the files themselves are compared, pixel by pixel.
#
#  "Different" means at least 20 % of pixels differ visibly (channel sum > 60).
#  Identical files score 0; the shipped set's closest pair scores 64 %.
c3_out=$(c3_xpm distinct 0.20 textures/*.xpm)
if [ $? -eq 0 ]; then
	ok "every pair of shipped textures differs (closest pair: \
$(echo "$c3_out" | awk '{printf "%d%%, %s / %s", $1 * 100, $2, $3}'))"
else
	ko "two shipped textures are (nearly) the same image" \
		"$(echo "$c3_out" | awk '{printf "%d%% different: %s / %s", $1 * 100, $2, $3}') \
— swapping one for the other would show no change"
fi

#  The compass rule needs four DIFFERENT images on the maps the mandatory
#  binary is shown with — four different paths are not enough.
for c3_m in maps/test.cub maps/reordered.cub maps/spaces.cub; do
	c3_n=$(c3_xpm faces "$c3_m")
	if [ "$c3_n" = 4 ]; then
		ok "$c3_m shows four different images on its four faces"
	else
		ko "$c3_m has only $c3_n different face images" \
			"the sheet asks for textures that vary with the compass point"
	fi
done

#  An XPM "None" pixel loads as 0xFF000000 in MiniLibX — black on a wall, and
#  not the colour the bonus door overlay treats as see-through.
c3_none=$(c3_xpm none textures/*.xpm)
c3_rc=$?
if [ "$c3_rc" -ne 0 ]; then
	ko "the texture reader failed" "lib/xpm.py exited $c3_rc — nothing was measured"
elif [ -z "$c3_none" ]; then
	ok "no shipped texture uses an XPM \"None\" pixel"
else
	ko "a texture uses \"None\" (loads as black)" "$c3_none"
fi

section "The DDA terminates on every map it accepts"

#  An unsealed map makes a ray escape and the DDA loop never end. Section 20
#  proves such maps are refused; this proves the accepted ones all terminate,
#  from every spawn direction, within a time limit — a hang here would be the
#  subject's "must not quit unexpectedly" failing in the other direction.
for c3_m in maps/test.cub maps/spaces.cub maps/reordered.cub; do
	[ -f "$c3_m" ] || continue
	if timeout 20 env MLX_LOOPS=3 "$CUB" "$c3_m" >/dev/null 2>&1; then
		ok "$(basename "$c3_m") renders 3 frames without hanging"
	else
		ko "$(basename "$c3_m") did not finish" \
			"a ray that escapes an unsealed map never terminates"
	fi
done

section "Walking straight into a wall keeps the wall on screen"

#  Collision has no margin, so a straight walk can stop a hair inside the floor.
#  From a W spawn at x = 4.5, fifty 0.07 steps land at x = 1.0000000000000016:
#  the wall is 1.6e-15 away, WIN_H / 1.6e-15 is far past INT_MAX, and the cast
#  to int is undefined -- on x86 it came out INT_MIN, was clamped to a height of
#  1, and the wall VANISHED, floor showing through (a partner's audit,
#  2026-09-28).  The distance floor is now 1e-6.  The bonus steps 0.105, so its
#  reproduction needs a different spawn: column 53 and 500 steps land 5.2e-13
#  from the wall line (found by simulating the movement, not by guessing).
#  Asserting only that SOME face is drawn is not enough, and the first version
#  of this check did exactly that and stayed green against the broken build:
#  the undefined cast came out INT_MIN, was clamped to a height of 1, and a
#  one-pixel sliver of wall at the horizon still counted as "a face".  A wall
#  this close fills the column, so the strip must span 90% of the frame.
c3_centre_face()
{
	c3_frame faces "$1" "$2" | awk -v c="$((C3_WIN_W / 2))" \
		-v h="$C3_WIN_H" '$1 == c && $2 != "-" && ($4 - $3 + 1) * 10 >= h * 9 \
		{print $2 " rows " $3 "-" $4; next} $1 == c {print "-"}'
}

c3_scene nearw '111111
1000W1
111111
' >/dev/null
c3_k=$(python3 -c "print(','.join(['$C3_W'] * 50))")
c3_snap nw "$T/nearw.cub" "$c3_k"
c3_f=$(c3_centre_face "$T/nw050.ppm" "$T/nearw.cub")
if [ -f "$T/nw050.ppm" ] && [ -n "$c3_f" ] && [ "$c3_f" != "-" ]; then
	ok "fifty steps straight into a wall: the wall still fills the view ($c3_f)"
else
	ko "walking into a wall makes it disappear" \
		"centre column after 50 x W drew: ${c3_f:-no frame}"
fi

c3_nb=$(python3 -c "print('1' * 55 + '\n1' + '0' * 52 + 'W1\n' + '1' * 55)")
c3_scene_bonus nearwb "$c3_nb
" >/dev/null
c3_k=$(python3 -c "print(','.join(['$C3_W'] * 500))")
c3_snap nwb "$T/nearwb.cub" "$c3_k" 1 "$CUBB"
c3_f=$(c3_centre_face "$T/nwb500.ppm" "$T/nearwb.cub")
if [ -f "$T/nwb500.ppm" ] && [ -n "$c3_f" ] && [ "$c3_f" != "-" ]; then
	ok "PARITY: the bonus keeps the wall filling the view (500 steps, $c3_f)"
else
	ko "the bonus loses the wall when walked into" \
		"centre column after 500 x W drew: ${c3_f:-no frame}"
fi
