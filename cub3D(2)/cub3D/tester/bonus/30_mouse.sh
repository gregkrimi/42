# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    30_mouse.sh                                        :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Bonus section 30 — "Rotate the point of view with the mouse."
#
#  This is the bonus that could not be tested at all before this audit:
#  tools/mlx_stub.c had no mlx_mouse_move, no mlx_mouse_hide, and no way to
#  replay an X11 MotionNotify.  The project would not even LINK against it, so
#  the bonus binary was outside the harness entirely.  The stub now provides
#  all three, and MLX_EVENTS gained an "m<x>:<y>" item.
#
#  FPS mouse-look has a specific shape, and each part of it is a check below:
#    * the cursor is hidden, so there is no arrow floating over the maze;
#    * rotation follows the TRAVELLED distance since the last event, not the
#      absolute position, because an absolute mapping stalls at the window edge;
#    * the cursor is warped back to the centre after every motion, which is what
#      keeps the travel unbounded;
#    * the warp itself arrives as another motion event, and must not feed back.

section "The pointer is set up for mouse-look"

c3_bscene()
{
	printf '%s\n%s' "$C3_HDR_BONUS" "$2" > "$T/$1.cub"
}

c3_bscene ms '111111111
100000001
100010001
100000001
100000001
1000N0001
111111111
'

c3_mrep=$(MLX_REPORT=1 MLX_LOOPS=1 "$CUBB" "$T/ms.cub" 2>&1 >/dev/null \
	| grep '^MLXSTUB mouse')
if printf '%s' "$c3_mrep" | grep -q 'mouse_hidden=1'; then
	ok "the cursor is hidden at start-up"
else
	ko "the cursor is never hidden" \
		"an arrow floating over the maze is what mlx_mouse_hide prevents: \
$c3_mrep"
fi

if printf '%s' "$c3_mrep" | grep -qE 'mouse_warps=[1-9]'; then
	ok "the cursor is warped to a known position at start-up \
($(printf '%s' "$c3_mrep" | grep -oE 'mouse_warps=[0-9]+'))"
else
	ko "the cursor is never positioned" \
		"the first motion event would then measure travel from nowhere"
fi

section "Moving the mouse rotates the view"

c3_motion()
{
	rm -f "$T/mo"*.ppm
	MLX_SNAP="$T/mo" MLX_EVENTS="$1" MLX_LOOPS=1 "$CUBB" "$T/ms.cub" \
		>/dev/null 2>&1
	ls "$T/mo"*.ppm 2>/dev/null | tail -1
}

#  The cursor starts warped to the window centre, so a motion to centre+120 is
#  120 pixels of travel. MOUSE_SENS is 0.000375 rad/px, so that is about 0.045
#  radians — the same as one arrow-key step, which is enough to change the
#  frame in a room with a pillar in it.
c3_cx=$((C3_WIN_W / 2))
c3_cy=$((C3_WIN_H / 2))

#  Compared as saved copies, because every c3_motion run overwrites the same
#  prefix — a comparison between two live paths would compare a file with
#  itself.
c3_keep()
{
	cp "$(c3_motion "$1")" "$T/keep_$2.ppm"
}
c3_keep "m$c3_cx:$c3_cy" still
c3_keep "m$((c3_cx + 120)):$c3_cy" right
c3_keep "m$((c3_cx - 120)):$c3_cy" left

c3_differ "$T/keep_still.ppm" "$T/keep_right.ppm"
case $? in
	0) ok "moving the mouse right changes the view" ;;
	1) ko "moving the mouse right changes nothing" \
		"mouse-look does not rotate" ;;
	*) ko "moving the mouse right changes the view" \
		"a frame is missing — nothing was measured" ;;
esac
c3_differ "$T/keep_still.ppm" "$T/keep_left.ppm"
case $? in
	0) ok "moving the mouse left changes the view" ;;
	1) ko "moving the mouse left changes nothing" \
		"mouse-look does not rotate" ;;
	*) ko "moving the mouse left changes the view" \
		"a frame is missing — nothing was measured" ;;
esac
c3_differ "$T/keep_left.ppm" "$T/keep_right.ppm"
case $? in
	0) ok "left and right mouse motion rotate in opposite directions" ;;
	1) ko "left and right mouse motion give the same view" \
		"the sign of the rotation does not follow the travel" ;;
	*) ko "left and right mouse motion rotate in opposite directions" \
		"a frame is missing — nothing was measured" ;;
esac

#  A motion event that does not move — the cursor is already where the event
#  says — must do nothing at all. This is the case the recentring warp itself
#  produces, and a handler that rotated on it would spin forever.
if cmp -s "$T/mo000.ppm" "$T/keep_still.ppm"; then
	ok "a zero-travel motion event rotates nothing (the warp does not feed \
back on itself)"
else
	ko "a zero-travel motion event still rotates" \
		"the recentring warp would drive an endless spin"
fi

section "Mouse-look agrees with the arrow keys"

#  THE STRONGEST CHECK HERE.  MOUSE_SENS and ROT_SPEED are both in the header,
#  so a mouse travel of ROT_SPEED / MOUSE_SENS pixels must rotate by exactly
#  one arrow-key step — and the resulting frame must be IDENTICAL to the one a
#  right-arrow press produces.  Two different input paths, the same rotation
#  function, the same pixels.
C3_SENS=$(grep -oE '^# define MOUSE_SENS 0\.[0-9]+' includes/cub3d_bonus.h \
	| grep -oE '0\.[0-9]+')
C3_ROT=$(grep -oE '^# define ROT_SPEED 0\.[0-9]+' includes/cub3d_bonus.h \
	| grep -oE '0\.[0-9]+')
c3_px=$(python3 -c "print(int(round($C3_ROT / $C3_SENS)))")

if [ -z "$c3_px" ] || [ "$c3_px" -le 0 ]; then
	skip "mouse/arrow equivalence" "could not read MOUSE_SENS or ROT_SPEED"
elif [ "$c3_px" -gt "$((C3_WIN_W / 4))" ]; then
	#  on_mouse_move discards a travel larger than a quarter of the window as
	#  a stale-event artifact, so an equivalence test would be measuring the
	#  discard rather than the rotation.
	skip "mouse/arrow equivalence" \
		"one arrow step is ${c3_px}px of travel, past the quarter-window \
guard — the two cannot be compared directly"
else
	cp "$(c3_motion "m$((c3_cx + c3_px)):$c3_cy")" "$T/by_mouse.ppm"
	rm -f "$T/ar"*.ppm
	MLX_SNAP="$T/ar" MLX_KEYS="$C3_RIGHT" MLX_LOOPS=1 "$CUBB" "$T/ms.cub" \
		>/dev/null 2>&1
	rm -f "$T/al"*.ppm
	MLX_SNAP="$T/al" MLX_KEYS="$C3_LEFT" MLX_LOOPS=1 "$CUBB" "$T/ms.cub" \
		>/dev/null 2>&1
	#  Pixels that differ from the right-arrow frame and from the left-arrow
	#  one. A mismatch used to be a note followed by ok, so a mouse that
	#  turned the WRONG way passed (2026-10-12).
	c3_cmp=$(python3 - "$T/by_mouse.ppm" "$T/ar001.ppm" "$T/al001.ppm" <<'PY'
import sys
def px(p):
    d = open(p, 'rb').read()
    return d[d.index(b'255\n') + 4:]
m, r, l = (px(p) for p in sys.argv[1:4])
print(sum(a != b for a, b in zip(m, r)), sum(a != b for a, b in zip(m, l)))
PY
)
	c3_to_r=${c3_cmp% *}
	c3_to_l=${c3_cmp#* }
	c3_exact=$(python3 -c "print(int(abs($C3_ROT / $C3_SENS - $c3_px) < 1e-9))")
	if cmp -s "$T/by_mouse.ppm" "$T/ar001.ppm"; then
		ok "${c3_px}px of mouse travel renders exactly the same frame as one \
right-arrow press (MOUSE_SENS and ROT_SPEED agree)"
	elif [ "$c3_exact" = 0 ] && [ "$c3_to_r" -lt "$c3_to_l" ]; then
		ok "${c3_px}px of mouse travel turns right, like the right arrow \
(ROT_SPEED / MOUSE_SENS is not a whole number of pixels, so not pixel-exact)"
	elif [ "$c3_to_r" -ge "$c3_to_l" ]; then
		ko "mouse travel to the right turns the view LEFT" \
			"$c3_to_r bytes differ from the right-arrow frame, $c3_to_l from \
the left-arrow one"
	else
		ko "${c3_px}px of mouse travel is not one right-arrow step" \
			"ROT_SPEED / MOUSE_SENS is exactly $c3_px px, yet $c3_to_r bytes differ"
	fi
fi

section "The mouse cannot break the view"

#  A travel larger than a quarter of the window is discarded as a stale event,
#  which is what stops the occasional jump when the pointer crosses the window
#  edge. The check is that such an event does nothing.
cp "$(c3_motion "m$((C3_WIN_W - 1)):$c3_cy")" "$T/far.ppm"
if cmp -s "$T/mo000.ppm" "$T/far.ppm"; then
	ok "a motion event larger than a quarter-window is ignored"
else
	ko "a motion event larger than a quarter-window is acted on" \
		"on_mouse_move must discard it as a stale event"
fi

#  Coordinates outside the window entirely — negative, and past the far edge —
#  must not index anything or produce a NaN rotation.
c3_wild="m-5000:-5000,m99999:99999,m0:0,m$C3_WIN_W:$C3_WIN_H,m-1:-1"
if timeout 30 env MLX_EVENTS="$c3_wild" MLX_LOOPS=2 "$CUBB" "$T/ms.cub" \
	>/dev/null 2>&1; then
	ok "motion events far outside the window are survivable"
else
	ko "an out-of-window motion event crashed or hung" "exit $?"
fi

#  A long stream of motion events must not make the view drift: turned a
#  long way right and then the same way back, the player must face exactly
#  where they started.  If the rotation applied a stale component, or rounded
#  differently in the two directions, the frames would not match.
#
#  This used to turn "a full 360 degrees" and compare floor/ceiling bands, and
#  could not fail: an unmatched split only added a note.  It could not have
#  matched either — 166 events of 100 px at MOUSE_SENS rad/px are 6.225 rad,
#  not 2*pi: the integer step count leaves the turn 3.3 degrees short.  The
#  out-and-back below needs no such arithmetic, and it is pixel-exact: the
#  mid-turn frame must differ (the turn happened), the last must be the first,
#  and every event must have produced its frame.
c3_turn=$(python3 -c "
import math
step = 100
total = int(round(2 * math.pi / $C3_SENS))
n = total // step
print(','.join('m%d:%d' % ($c3_cx + step, $c3_cy) for _ in range(n)))
")
c3_nturn=$(printf '%s' "$c3_turn" | tr ',' '\n' | grep -c .)
c3_back=$(printf '%s' "$c3_turn" | sed "s/m$((c3_cx + 100)):/m$((c3_cx - 100)):/g")
rm -f "$T/mt"*.ppm
MLX_SNAP="$T/mt" MLX_EVENTS="$c3_turn,$c3_back" MLX_LOOPS=1 "$CUBB" \
	"$T/ms.cub" >/dev/null 2>&1
c3_nmt=$(ls "$T/mt"*.ppm 2>/dev/null | wc -l)
c3_mid=$(printf '%s/mt%03d.ppm' "$T" "$c3_nturn")
c3_lastmt=$(ls "$T/mt"*.ppm 2>/dev/null | tail -1)
if [ "$c3_nturn" -lt 1 ] || [ "$c3_nmt" -ne $((2 * c3_nturn + 1)) ]; then
	ko "turning right then back returns to the starting view" \
		"$c3_nmt frames for $((2 * c3_nturn)) motion events — they were not \
all delivered, so nothing was measured"
elif cmp -s "$T/mt000.ppm" "$c3_mid"; then
	ko "turning right then back returns to the starting view" \
		"the view after $c3_nturn motions right had not changed — the turn \
did not happen"
elif cmp -s "$T/mt000.ppm" "$c3_lastmt"; then
	ok "$c3_nturn mouse motions right and $c3_nturn back return exactly to \
the starting view (no drift)"
else
	ko "turning right then back does not return to the starting view" \
		"the direction drifted over $((2 * c3_nturn)) motion events"
fi

section "Mouse-look leaks nothing"

export MLX_EVENTS="$c3_turn"
vg_clean "a full mouse turn leaks nothing and makes no invalid access" \
	"$CUBB" "$T/ms.cub"
unset MLX_EVENTS

export MLX_EVENTS="$c3_wild"
vg_clean "wild motion coordinates leak nothing and make no invalid access" \
	"$CUBB" "$T/ms.cub"
unset MLX_EVENTS

section "M releases the mouse, and gives it back"

#  Mouse-look pins the cursor to the window centre on every motion with any
#  sideways travel, which is what keeps turning from stalling at an edge — and
#  what trapped the pointer: dragged towards the title bar by a real hand, it
#  was snapped back every event, so a grader could not reach the red cross of
#  cub3D_bonus.  Measured on the real binary under real X on 2026-09-28 (a
#  600 px drag ended at the window centre).  t_game.mouse_on existed for this,
#  documented as "whether mouse-look is active", but nothing ever cleared it.
#  M now toggles it.  Released: the cursor is shown, and motion neither
#  rotates the view nor warps the pointer.  Recaptured: hidden, recentred, and
#  mouse-look turns again.
C3_M=109

c3_mstate()
{
	MLX_REPORT=1 MLX_EVENTS="$1" MLX_LOOPS=1 "$CUBB" "$T/ms.cub" 2>&1 \
		>/dev/null | grep '^MLXSTUB mouse'
}
c3_warps()
{
	printf '%s' "$1" | grep -oE 'mouse_warps=[0-9]+' | cut -d= -f2
}

c3_off=$(c3_mstate "k$C3_M")
if printf '%s' "$c3_off" | grep -q 'mouse_hidden=0'; then
	ok "M shows the cursor again (mouse released)"
else
	ko "M does not show the cursor" "$c3_off"
fi

c3_off_mv=$(c3_mstate "k$C3_M,m$((c3_cx + 120)):$c3_cy")
if [ -n "$(c3_warps "$c3_off")" ] \
	&& [ "$(c3_warps "$c3_off")" = "$(c3_warps "$c3_off_mv")" ]; then
	ok "released, a motion no longer warps the pointer back (it can reach \
the window frame)"
else
	ko "released, a motion still warps the pointer" \
		"$c3_off -> $c3_off_mv"
fi

c3_keep "k$C3_M" off_still
c3_keep "k$C3_M,m$((c3_cx + 120)):$c3_cy" off_move
if cmp -s "$T/keep_off_still.ppm" "$T/keep_off_move.ppm"; then
	ok "released, moving the mouse does not rotate the view"
else
	ko "released, moving the mouse still rotates the view" \
		"M must stop mouse-look, not only show the cursor"
fi

c3_on=$(c3_mstate "k$C3_M,k$C3_M")
if printf '%s' "$c3_on" | grep -q 'mouse_hidden=1' \
	&& [ "$(c3_warps "$c3_on")" -gt "$(c3_warps "$c3_off")" ]; then
	ok "M again hides the cursor and recentres it (mouse recaptured)"
else
	ko "a second M does not recapture the mouse" "$c3_off -> $c3_on"
fi

c3_keep "k$C3_M,k$C3_M" on_still
c3_keep "k$C3_M,k$C3_M,m$((c3_cx + 120)):$c3_cy" on_move
c3_differ "$T/keep_on_still.ppm" "$T/keep_on_move.ppm"
case $? in
	0) ok "after M twice, mouse-look rotates the view again" ;;
	1) ko "after M twice, moving the mouse does not rotate" \
		"recapturing must bring mouse-look back" ;;
	*) ko "after M twice, mouse-look rotates the view again" \
		"a frame is missing — nothing was measured" ;;
esac

export MLX_EVENTS="k$C3_M,m$((c3_cx + 120)):$c3_cy,k$C3_M,m$((c3_cx - 90)):$c3_cy"
vg_clean "toggling the mouse leaks nothing and makes no invalid access" \
	"$CUBB" "$T/ms.cub"
unset MLX_EVENTS
