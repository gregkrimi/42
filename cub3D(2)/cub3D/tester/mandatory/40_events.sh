# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    40_events.sh                                       :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Section 40 — input.
#
#  Two all-or-nothing blocks of the sheet:
#
#    "Click the red cross at the top left of the window.  The window must close
#     and the program must exit cleanly."
#    "Press the ESC key.  The window must close and the program must exit
#     cleanly."
#    "Press the four movement keys ... Each key press must render a visible
#     result on the window, such as a player's movement/rotation."
#    "Press the left arrow then the right arrow.  The player's view must rotate
#     to the left then to the right..."
#    "Press W (or Z) then S.  The player's view must go forward and then
#     backward in a straight line."
#    "Press A (or Q) then D.  The player's view must go to the left and then to
#     the right in a straight line."
#
#  "A visible result on the window" is the phrase that makes this testable
#  without a human: the frame before and the frame after must DIFFER.  The stub
#  snapshots one PPM per frame boundary, so that comparison is a cmp.
#
#  And the round trips — W then S, A then D, left then right — must come back
#  to where they started, which is a stronger claim than "something changed"
#  and catches a movement that is applied in the wrong frame of reference.

section "Every key the subject names produces a visible change"

#  THE PILLAR IS LOAD-BEARING, AND THIS COST FIVE FALSE FAILURES.
#
#  In an empty room facing a flat wall, W and S change the distance to it, so
#  the strips change height and the frame visibly changes.  A and D do not:
#  they slide along a wall that stays exactly as far away, so every strip keeps
#  its height — and because tools/mlx_stub.c fills each texture with a FLAT
#  COLOUR instead of decoding the XPM, the only thing a lateral move would have
#  altered (which texture column is sampled) is invisible by construction.
#
#  The first version of this section used an empty room and reported that A and
#  D "had no visible result", that A-then-D "did not return", and that A and D
#  "strafe the same way" — five red lines against a strafe that is correct.
#  Under a real MiniLibX the texture would slide and a human would see it; the
#  measurement, not the program, was blind.
#
#  A pillar three cells ahead gives the frame structure that survives flat
#  colouring: moving sideways changes WHICH COLUMNS see the pillar and which
#  see the far wall, and that is visible in any renderer.
c3_scene e40 '111111111
100000001
100010001
100000001
100000001
1000N0001
111111111
' >/dev/null

c3_visible()
{
	rm -f "$T/k"*.ppm
	MLX_SNAP="$T/k" MLX_KEYS="$2" MLX_LOOPS=1 "$CUB" "$T/e40.cub" \
		>/dev/null 2>&1
	if [ ! -f "$T/k000.ppm" ] || [ ! -f "$T/k001.ppm" ]; then
		ko "$1" "no before/after frame pair was produced"
	elif cmp -s "$T/k000.ppm" "$T/k001.ppm"; then
		ko "$1" "the frame did not change — the key had no visible result"
	else
		ok "$1"
	fi
}

c3_visible "W moves the view (the frame changes)" "$C3_W"
c3_visible "A moves the view (the frame changes)" "$C3_A"
c3_visible "S moves the view (the frame changes)" "$C3_S"
c3_visible "D moves the view (the frame changes)" "$C3_D"
c3_visible "the left arrow rotates the view" "$C3_LEFT"
c3_visible "the right arrow rotates the view" "$C3_RIGHT"

section "Movements are reversible"

#  W then S must return the view to where it started, and A then D likewise:
#  the same step taken forward and back.  This is the sheet's "forward and then
#  backward in a straight line", stated as something a machine can check.
#
#  It is a real test, not a tautology: a strafe implemented with the wrong
#  perpendicular (swapping the sign of one component) still produces a visible
#  change for both A and D, still looks like sliding sideways, and does NOT
#  come back — A and D would move the same way.
c3_roundtrip()
{
	rm -f "$T/rt"*.ppm
	MLX_SNAP="$T/rt" MLX_KEYS="$2" MLX_LOOPS=1 "$CUB" "$T/e40.cub" \
		>/dev/null 2>&1
	if [ ! -f "$T/rt002.ppm" ]; then
		ko "$1" "the two-key replay did not produce three frames"
	elif cmp -s "$T/rt000.ppm" "$T/rt001.ppm"; then
		ko "$1" "the first key had no effect at all"
	elif cmp -s "$T/rt000.ppm" "$T/rt002.ppm"; then
		ok "$1"
	else
		ko "$1" "the view did not return to where it started"
	fi
}

c3_roundtrip "W then S returns to the starting view" "$C3_W,$C3_S"
c3_roundtrip "S then W returns to the starting view" "$C3_S,$C3_W"
c3_roundtrip "A then D returns to the starting view" "$C3_A,$C3_D"
c3_roundtrip "D then A returns to the starting view" "$C3_D,$C3_A"
c3_roundtrip "left then right returns to the starting view" \
	"$C3_LEFT,$C3_RIGHT"
c3_roundtrip "right then left returns to the starting view" \
	"$C3_RIGHT,$C3_LEFT"

#  A and D must be OPPOSITE, not merely both effective. Strafing left and
#  strafing right from the same spot must reach two different views.
rm -f "$T/sa"*.ppm "$T/sd"*.ppm
MLX_SNAP="$T/sa" MLX_KEYS="$C3_A" MLX_LOOPS=1 "$CUB" "$T/e40.cub" \
	>/dev/null 2>&1
MLX_SNAP="$T/sd" MLX_KEYS="$C3_D" MLX_LOOPS=1 "$CUB" "$T/e40.cub" \
	>/dev/null 2>&1
c3_differ "$T/sa001.ppm" "$T/sd001.ppm"
case $? in
	0) ok "A and D strafe in opposite directions" ;;
	1) ko "A and D strafe the same way" \
		"the perpendicular used for strafing has the wrong sign on one side" ;;
	*) ko "A and D strafe in opposite directions" \
		"a frame is missing — nothing was measured" ;;
esac

rm -f "$T/rl"*.ppm "$T/rr"*.ppm
MLX_SNAP="$T/rl" MLX_KEYS="$C3_LEFT" MLX_LOOPS=1 "$CUB" "$T/e40.cub" \
	>/dev/null 2>&1
MLX_SNAP="$T/rr" MLX_KEYS="$C3_RIGHT" MLX_LOOPS=1 "$CUB" "$T/e40.cub" \
	>/dev/null 2>&1
c3_differ "$T/rl001.ppm" "$T/rr001.ppm"
case $? in
	0) ok "the left and right arrows rotate in opposite directions" ;;
	1) ko "the two arrows rotate the same way" \
		"one of the two signs is wrong" ;;
	*) ko "the left and right arrows rotate in opposite directions" \
		"a frame is missing — nothing was measured" ;;
esac

section "Walls stop the player"

#  The subject's mandatory part does not require collision — that is a bonus —
#  but the player must not leave the map, because is_wall is also what makes
#  the DDA terminate.  A player outside the grid casts rays that never hit
#  anything, and the program hangs.
#
#  Fifty steps forward from one cell away is far more than the distance to the
#  wall, so if the wall does not stop the player this run does not come back.
c3_scene wall40 '11111
1N001
11111
' >/dev/null
c3_many=$(c3_repeat "$C3_W" 50)
if timeout 20 env MLX_KEYS="$c3_many" MLX_LOOPS=1 "$CUB" \
	"$T/wall40.cub" >/dev/null 2>&1; then
	ok "50 steps into a wall neither escape the map nor hang"
else
	ko "walking into a wall hung or crashed" \
		"a player outside the grid casts rays that never terminate"
fi

#  ...and in every direction, since only one axis is tested above and the
#  collision check is written per axis.
for c3_k in "$C3_W" "$C3_A" "$C3_S" "$C3_D"; do
	c3_many=$(c3_repeat "$c3_k" 50)
	if timeout 20 env MLX_KEYS="$c3_many" MLX_LOOPS=1 "$CUB" \
		"$T/e40.cub" >/dev/null 2>&1; then
		ok "50 presses of key $c3_k stay inside the map"
	else
		ko "key $c3_k walked out of the map" "exit $?"
	fi
done

section "ESC and the window's close button exit cleanly"

#  "The window must close and the program must exit cleanly."  Cleanly means
#  status 0 — not a signal, not a nonzero code — and it means the teardown ran,
#  which the stub's resource report is the witness for.
c3_esc_rc=$(MLX_KEYS="$C3_ESC" "$CUB" "$T/e40.cub" >/dev/null 2>&1; echo $?)
if [ "$c3_esc_rc" -eq 0 ]; then
	ok "ESC exits with status 0"
else
	ko "ESC exited with status $c3_esc_rc" "the subject requires a clean exit"
fi

#  The stub fires the destroy hook at the end of every replay, which is the
#  red cross. A run with no keys at all therefore exercises exactly that path.
c3_x_rc=$("$CUB" "$T/e40.cub" >/dev/null 2>&1; echo $?)
if [ "$c3_x_rc" -eq 0 ]; then
	ok "the window's close button exits with status 0"
else
	ko "the close button exited with status $c3_x_rc" \
		"the destroy hook must end the program cleanly"
fi

#  ESC must not merely stop drawing: it must END the program. If it returned
#  without exiting, the replay would continue and the later keys would still
#  produce frames.
rm -f "$T/esc"*.ppm
MLX_SNAP="$T/esc" MLX_KEYS="$C3_ESC,$C3_W,$C3_W,$C3_W" MLX_LOOPS=1 \
	"$CUB" "$T/e40.cub" >/dev/null 2>&1
#  EXACTLY one frame: the one drawn at start-up, before ESC.  This accepted
#  "at most one", so a run that drew nothing at all — a crash at start-up —
#  passed as a clean ESC (2026-10-06).
c3_after_esc=$(ls "$T/esc"*.ppm 2>/dev/null | wc -l)
if [ "${c3_after_esc:-0}" -eq 1 ]; then
	ok "no frame is drawn after ESC (it exits rather than just stopping)"
elif [ "${c3_after_esc:-0}" -eq 0 ]; then
	ko "no frame was drawn at all" \
		"the start-up frame is missing — nothing was measured"
else
	ko "$c3_after_esc frames were drawn although ESC came first" \
		"ESC did not end the program"
fi

section "Unknown keys are ignored, not obeyed"

#  "Roll either your arm or your face on the keyboard.  The program must not
#   show any strange behaviors and it must stay functional."
#
#  Every keycode from 1 to 400 plus the whole X11 special range, in one run,
#  MINUS the nine keys the program handles (Z and Q are ZQSD aliases).  A key the program does not know
#  must change nothing and must not crash.
#
#  The handled keys used to be IN the mash — W A S D are 119 97 115 100, the
#  arrows 65361 and 65363 — and "no unknown key changed the view" compared
#  only the last frame with the first.  It passed because the pairs cancel:
#  A then D, S then W, left then right.  So an unknown key that moved the
#  player, and a later one that moved it back, would have passed too.  Now
#  only unknown keys are sent, and EVERY frame must equal the first.
c3_mash=$( (seq 1 400; seq 65360 65480) | grep -vxE \
	"$C3_ESC|$C3_W|$C3_A|$C3_S|$C3_D|$C3_Z|$C3_Q|$C3_LEFT|$C3_RIGHT" | tr '\n' ',')
c3_mash="${c3_mash%,}"
c3_nmash=$(printf '%s' "$c3_mash" | tr ',' '\n' | grep -c .)

rm -f "$T/mash"*.ppm
if timeout 60 env MLX_SNAP="$T/mash" MLX_KEYS="$c3_mash" MLX_LOOPS=1 \
	"$CUB" "$T/e40.cub" >/dev/null 2>&1; then
	ok "$c3_nmash unknown keycodes leave the program running and exiting \
cleanly"
else
	ko "the program did not survive a keyboard mash" "exit $?"
fi

#  ...and none of them may have moved anything, at any point.  The stub
#  snapshots after every key, so there is one frame per key plus the first;
#  fewer means the keys were not all delivered and nothing was measured.
c3_nframes=$(ls "$T/mash"*.ppm 2>/dev/null | wc -l)
c3_moved=0
for c3_f in "$T/mash"*.ppm; do
	[ -f "$c3_f" ] || continue
	cmp -s "$T/mash000.ppm" "$c3_f" || c3_moved=$((c3_moved + 1))
done
if [ "$c3_nframes" -ne $((c3_nmash + 1)) ]; then
	ko "no unknown keycode changed the view" \
		"$c3_nframes frames for $c3_nmash keys — the replay did not deliver \
them all, so nothing was measured"
elif [ "$c3_moved" -eq 0 ]; then
	ok "no unknown keycode changed the view (all $c3_nframes frames are the \
first one)"
else
	ko "an unknown keycode changed the view" \
		"$c3_moved of $c3_nframes frames differ — only ESC, WASD/ZQSD and \
the arrows may do anything"
fi
