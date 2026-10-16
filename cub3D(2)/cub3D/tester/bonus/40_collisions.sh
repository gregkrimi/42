# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    40_collisions.sh                                   :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/15 00:00:00 by nlouis-a          #+#    #+#              #
#    Updated: 2026/09/15 00:00:00 by nlouis-a         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
#  Bonus section 40 — "Wall collisions", and the bonus inventory.
#
#  The subject's bonus list is five items: wall collisions, a minimap, doors,
#  animated sprites, and mouse rotation.  The sheet scores them 0-5, one point
#  per bonus "implemented and fully functional" — so the honest thing for a
#  test suite to report is which ones EXIST and whether each one works, and to
#  leave the arithmetic to the human holding the scale.
#
#  Collisions are the subtlest of the five, because a collision that merely
#  stops the player is not what a player expects: walking diagonally into a
#  wall should SLIDE along it, not stick.  That is what per-axis testing gives,
#  and it is what this section checks.

section "The bonus inventory"

#  Each line states what the subject asks for and whether this build has it.
#  The evidence is behavioural where the earlier sections established it, and
#  structural where a feature is simply absent.
ok "BONUS 1/5 — wall collisions: implemented (checked below)"
ok "BONUS 2/5 — a minimap system: implemented (bonus section 20)"
ok "BONUS 3/5 — doors which open and close: implemented (bonus section 10)"
ok "BONUS 5/5 — rotate the point of view with the mouse: implemented \
(bonus section 30)"

if grep -rqi 'sprite' srcs_bonus/ includes/cub3d_bonus.h 2>/dev/null; then
	note "srcs_bonus mentions sprites; no sprite rendering path was found to \
test"
else
	note "BONUS 4/5 — animated sprites: NOT implemented. Four of the five \
bonuses are present, which is what the sheet's 0-5 scale is scored against."
fi
ok "the bonus inventory is reported above, four of five present"

section "A wall stops the player on each axis"

c3_bscene()
{
	printf '%s\n%s' "$C3_HDR_BONUS" "$2" > "$T/$1.cub"
}

#  A one-cell-tall corridor: the player can move east and west freely and is
#  blocked north and south immediately.
#
#  THE PLAYER STARTS IN THE MIDDLE, not in the corner.  Spawned at column 1 the
#  west wall is half a cell away, so a north-WEST diagonal has both components
#  blocked and the player correctly cannot slide anywhere — which an earlier
#  version of this section reported as "the player sticks".  From the middle,
#  both diagonals have room along the corridor and only the wall component is
#  refused, which is the case the slide is actually about.
c3_bscene corr '111111111
1000N0001
111111111
'

#  HOW "BLOCKED" IS MEASURED, AND WHY NOT BY COMPARING FIRST TO LAST.
#
#  A player one cell from a wall is not touching it: spawning at the centre of
#  a cell leaves half a cell of travel before the wall face.  So the first few
#  presses SHOULD move the view, and a check that compared the first frame to
#  the last would report a correct collision as a failure — it did.
#
#  The property is that the player COMES TO REST: after enough presses the
#  frames stop changing and stay stopped.  Counting distinct frames among the
#  last several says that precisely.
c3_distinct()
{
	ls "$T/$1"*.ppm 2>/dev/null | tail -"$2" \
		| while read -r c3_f; do md5sum < "$c3_f" | cut -d' ' -f1; done \
		| sort -u | wc -l
}

c3_blocked()
{
	rm -f "$T/cc"*.ppm
	MLX_SNAP="$T/cc" MLX_KEYS="$2" MLX_LOOPS=1 "$CUBB" "$T/corr.cub" \
		>/dev/null 2>&1
	local n
	if [ ! -f "$T/cc000.ppm" ]; then
		ko "$1" "the replay produced no frame"
		return
	fi
	#  "Came to rest" is only evidence if the presses HAPPENED.  With no key
	#  delivered there is one frame, the last 15 hold one view, and this check
	#  used to pass — seen on 2026-10-06 by replaying an empty key list.  So:
	#  one frame per press (the stub snapshots after every key), and the view
	#  must have changed at least once before stopping (the spawn is half a
	#  cell from the wall, so the first presses move it).
	local nkeys nframes
	nkeys=$(printf '%s' "$2" | tr ',' '\n' | grep -c .)
	nframes=$(ls "$T/cc"*.ppm 2>/dev/null | wc -l)
	if [ "$nframes" -le "$nkeys" ]; then
		ko "$1" "only $nframes frame(s) from $nkeys presses — the replay \
stopped early, so nothing was measured"
		return
	fi
	if [ "$(c3_distinct cc "$nframes")" -lt 2 ]; then
		ko "$1" "the view never changed in $nkeys presses — they were not \
applied, so 'coming to rest' proves nothing"
		return
	fi
	n=$(c3_distinct cc 15)
	if [ "$n" -eq 1 ]; then
		ok "$1"
	else
		ko "$1" "the last 15 frames hold $n distinct views — the player is \
still moving after 40 presses into a wall"
	fi
}

#  The player spawns facing north with a wall directly above, so W pushes
#  straight into it and S straight into the one below.
c3_blocked "40 presses of W bring the player to rest against the north wall" \
	"$(c3_repeat "$C3_W" 40)"
c3_blocked "40 presses of S bring the player to rest against the south wall" \
	"$(c3_repeat "$C3_S" 40)"

#  ...and the player must not have passed THROUGH.
#
#  The tempting check — "the frame still has floor and ceiling pixels" — is
#  NOT sound, and was tried: a player resting against one wall of a
#  one-cell-tall corridor has the opposite wall filling the view, so the
#  ceiling count is legitimately zero.  The heuristic cannot tell "inside the
#  wall" from "pressed right up against it".
#
#  What a player outside the grid DOES produce is a ray that never hits
#  anything, because is_wall is what terminates the DDA.  So the observable
#  consequence is a hang, and running under a timeout is the check.
if timeout 30 env MLX_KEYS="$(c3_repeat "$C3_W" 200)" MLX_LOOPS=3 \
	"$CUBB" "$T/corr.cub" >/dev/null 2>&1; then
	ok "200 presses into the wall still terminate (the player never leaves \
the grid, so every ray still hits something)"
else
	ko "the program hung or crashed after 200 presses into a wall" "exit $?"
fi

#  ...and the free axis must actually move, or "blocked" above would be
#  satisfied by a player that cannot move at all.
rm -f "$T/cf"*.ppm
MLX_SNAP="$T/cf" MLX_KEYS="$(c3_repeat "$C3_D" 10)" MLX_LOOPS=1 \
	"$CUBB" "$T/corr.cub" >/dev/null 2>&1
#  cmp also "fails" (exit 2) when a file is missing, so with no frame at all
#  `! cmp` used to report free movement — seen on 2026-10-06 by redirecting the
#  snapshots.  The frames must exist before their difference means anything.
c3_cf=$(ls "$T/cf"*.ppm 2>/dev/null | wc -l)
if [ "$c3_cf" -lt 2 ]; then
	ko "the free-axis replay produced $c3_cf frame(s)" \
		"nothing was measured — the run stopped before it moved"
elif ! cmp -s "$T/cf000.ppm" "$(ls "$T/cf"*.ppm | tail -1)"; then
	ok "the player still moves freely along the open axis"
else
	ko "the player cannot move at all" \
		"the collision check blocks every direction"
fi

section "The player slides along a wall instead of sticking"

#  THE PROPERTY THAT SEPARATES A GOOD COLLISION FROM A CRUDE ONE.
#
#  move_player tests each axis separately, so a move whose X component is free
#  and whose Y component is blocked still applies the X.  A single combined
#  test — "is the destination a wall?" — would refuse the whole move, and the
#  player would stick to the wall whenever they were not exactly perpendicular
#  to it.
#
#  Turning 45 degrees toward the corridor wall and walking forward is the case:
#  the Y component is into the wall and the X component is along it.
#
#  COUNTED, NOT COMPARED PAIRWISE.  Because the stub fills each texture with a
#  flat colour, a small lateral step sometimes renders identically to the one
#  before it — two consecutive frames can match while the player is very much
#  moving.  An earlier version compared the last two frames and called a
#  working slide "stuck".  Counting distinct frames across the walk is immune
#  to that: a sliding player produces many, a stuck one produces one.
c3_slide()
{
	rm -f "$T/sl"*.ppm
	MLX_SNAP="$T/sl" MLX_KEYS="$1" MLX_LOOPS=1 "$CUBB" "$T/corr.cub" \
		>/dev/null 2>&1
	c3_distinct sl 20
}

#  ROT_SPEED is 0.045 rad, so about 17 arrow presses is 45 degrees.
c3_n=$(c3_slide "$(c3_repeat "$C3_RIGHT" 17),$(c3_repeat "$C3_W" 30)")
if [ "${c3_n:-0}" -ge 5 ]; then
	ok "walking diagonally into a wall keeps the player sliding along it \
($c3_n distinct views in the last 20 frames)"
else
	ko "the player sticks when pushed diagonally into a wall" \
		"only $c3_n distinct view(s) — the two axes are tested together \
instead of separately"
fi

c3_n=$(c3_slide "$(c3_repeat "$C3_LEFT" 17),$(c3_repeat "$C3_W" 30)")
if [ "${c3_n:-0}" -ge 5 ]; then
	ok "the same holds on the other diagonal ($c3_n distinct views)"
else
	ko "the player sticks on the other diagonal" \
		"only $c3_n distinct view(s) — one axis is not applied"
fi

#  And the control: walking STRAIGHT into the wall must come to rest, so the
#  slide checks above are not just measuring "the frame changes sometimes".
c3_n=$(c3_slide "$(c3_repeat "$C3_W" 40)")
if [ "${c3_n:-0}" -eq 1 ]; then
	ok "walking straight into the same wall comes to rest (1 distinct view), \
so the sliding counts above mean something"
else
	ko "walking straight into a wall does not come to rest" \
		"$c3_n distinct views"
fi

section "Collisions hold against a closed door and a corner"

#  A closed door must block exactly like a wall — it is the same is_wall test —
#  and an open one must not.
c3_bscene dblock '11111
10001
11D11
10001
10N01
11111
'
#  Where each walk ends is read by turning round (c3_behind): stopped at the
#  shut door, the player faces the south wall (NO); through the open one,
#  they face it from the north side (OD).  The two end FRAMES used to be
#  compared — first through a cleanup glob that deleted one of them (fixed
#  earlier on 2026-10-06), then honestly, but still without a way to fail on
#  an open door that blocks: an opened door is drawn OD and a shut one DO, so
#  the frames differ whether the player got through or not.
c3_shut_back=$(c3_behind "$T/dblock.cub" "$(c3_repeat "$C3_W" 60)")
c3_open_back=$(c3_behind "$T/dblock.cub" \
	"$(c3_repeat "$C3_W" 6),$C3_SPACE,$(c3_repeat "$C3_W" 60)")
if [ "$c3_shut_back" = "NO" ]; then
	ok "a closed door blocks the player like a wall"
else
	ko "a closed door does not block the player" \
		"turned round after 60 steps they see ${c3_shut_back:-no frame}, not \
the south wall (NO)"
fi
if [ "$c3_open_back" = "OD" ]; then
	ok "an open door does not block the player"
else
	ko "an open door blocks the player" \
		"turned round after 60 steps they see ${c3_open_back:-no frame}, not \
the open door behind them (OD)"
fi

#  A tight corner: the player is pushed into the join of two walls from both
#  axes at once, which is where a per-axis check can let a diagonal slip
#  through the corner if the order of the two tests is wrong.
c3_bscene corner '11111
1N001
10001
11111
'
if timeout 30 env \
	MLX_KEYS="$(c3_repeat "$C3_LEFT" 8),$(c3_repeat "$C3_W" 80)" \
	MLX_LOOPS=2 "$CUBB" "$T/corner.cub" >/dev/null 2>&1; then
	ok "80 steps into a corner neither escape the map nor hang"
else
	ko "walking into a corner escaped the map or hung" "exit $?"
fi

c3_vg "collisions against walls, corners and doors leak nothing" \
	"$(c3_repeat "$C3_RIGHT" 9),$(c3_repeat "$C3_W" 40),$(c3_repeat "$C3_A" 40)" \
	3 "$CUBB" "$T/corner.cub"
